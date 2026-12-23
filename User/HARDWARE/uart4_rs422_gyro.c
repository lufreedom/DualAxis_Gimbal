#include "uart4_rs422_gyro.h"
#include "stm32f4xx_hal.h"
#include "check_data.h"
#include "usart.h"
#include "string.h"
#include "mc_task.h"
#include "gyro.h"
uint8_t gyro_rec_flag = 0;

uint8_t gyro_dma_rx_buf[60];
uint8_t gyro_data[15];

/* 记录上一次处理到的缓冲区位置（在中断中更新） */
static uint16_t last_processed_pos = 0;

UART_HandleTypeDef huart4;
DMA_HandleTypeDef  hdma_uart4_rx;

/**
 * @brief USART4 + PC10(TX) PC11(RX) + DMA + NVIC 完整初始化
 */
void RS422_Gyro_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	huart4.Instance = UART4;
	huart4.Init.BaudRate = 460800;  // 修改为你的陀螺波特率
	huart4.Init.WordLength = UART_WORDLENGTH_8B;
	huart4.Init.StopBits = UART_STOPBITS_1;
	huart4.Init.Parity = UART_PARITY_NONE;
	huart4.Init.Mode = UART_MODE_TX_RX;
	huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart4.Init.OverSampling = UART_OVERSAMPLING_16;
		
    __HAL_RCC_UART4_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	
	// PC10 TX PC11 RX 复用AF8
	GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;  // RS422外部带上拉则NOPULL；浮空不稳改成GPIO_PULLUP
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART4;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	HAL_UART_Init(&huart4);

	// DMA初始化
	DMA_USART4_Init();
	// NVIC中断配置
	USART4_NVIC_Config();
}

/**
 * @brief DMA2 Stream2 Channel2 对应USART4 RX F4标准映射
 * USART4_RX DMA固定：DMA2 Stream2 CH2
 */
void DMA_USART4_Init(void)
{
	 // 使能DMA1时钟
	__HAL_RCC_DMA1_CLK_ENABLE();

	// UART4_RX DMA Stream2 Channel2
	hdma_uart4_rx.Instance = DMA1_Stream2;
	hdma_uart4_rx.Init.Channel = DMA_CHANNEL_4;
	hdma_uart4_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
	hdma_uart4_rx.Init.PeriphInc = DMA_PINC_DISABLE;
	hdma_uart4_rx.Init.MemInc = DMA_MINC_ENABLE;
	hdma_uart4_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
	hdma_uart4_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
	hdma_uart4_rx.Init.Mode = DMA_CIRCULAR;  // 普通模式，TC中断核心
	hdma_uart4_rx.Init.Priority = DMA_PRIORITY_HIGH;
	hdma_uart4_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
	HAL_DMA_Init(&hdma_uart4_rx);

	// 关联DMA到UART4
	__HAL_LINKDMA(&huart4,hdmarx,hdma_uart4_rx);
}

/**
 * @brief NVIC优先级与中断使能
 * DMA2 Stream2 IRQn 、USART4_IRQn
 */
void USART4_NVIC_Config(void)
{
	// DMA1 Stream2 对应UART4_RX
    HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);
	
    HAL_NVIC_SetPriority(UART4_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(UART4_IRQn);

	// 开启IDLE空闲中断
	__HAL_UART_ENABLE_IT(&huart4, UART_IT_IDLE);
	// 启动循环DMA接收
	if(HAL_UART_Receive_DMA(&huart4, (uint8_t*)gyro_dma_rx_buf, DMA_BUF_LEN) != HAL_OK)
	{
		printf("UART4 DMA Start RX Fail\r\n");
	}	
}

// ---------------------- 中断服务函数 ----------------------
// DMA2 Stream2中断入口（USART4 RX对应DMA）
void DMA1_Stream2_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_uart4_rx);
}

// USART4全局中断服务函数，内置IDLE判断逻辑
void UART4_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart4);
	/* 处理空闲中断 */
    if (__HAL_UART_GET_FLAG(&huart4, UART_FLAG_IDLE) != RESET)
	{
		__HAL_UART_CLEAR_IDLEFLAG(&huart4);
        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_uart4_rx);
	  /* 计算当前DMA写指针位置（下次写入的位置） */
        uint16_t current_pos = DMA_BUF_LEN - dma_remain;
      /* 计算从上次处理位置到当前位置的接收长度（考虑缓冲区回绕） */
	    uint16_t len;
        if (current_pos >= last_processed_pos)
        {
            len = current_pos - last_processed_pos;
        }	
		else
        {
            len = current_pos + DMA_BUF_LEN - last_processed_pos;
        }
		if (len > 0)
        {
            /* 保存本次数据的起始位置 */
            uint16_t start = last_processed_pos;
            /* 更新 last_processed_pos 为当前写指针，表示这些数据已被处理/跳过 */
            last_processed_pos = current_pos;
		    /* 仅当长度为15字节时才进行拷贝和处理 */
            if (len == 15)
            {
                if (start + len <= DMA_BUF_LEN)
                {
                    memcpy(gyro_data, &gyro_dma_rx_buf[start], len);
                }
                else
                {
                    uint16_t first_part = DMA_BUF_LEN - start;
                    memcpy(gyro_data, &gyro_dma_rx_buf[start], first_part);
                    memcpy(gyro_data + first_part, gyro_dma_rx_buf, len - first_part);
                }
				if((gyro_data[0] == 0xAA)&&(gyro_data[1] == 0x55)&&(Calc_XOR_Checksum(&gyro_data[2],12) == gyro_data[14]))
				{
					gyro_rec_flag = 1;
				}
			}
		}
	}
}
