#include "usart3_rs422_azimuth_drive.h"
#include "stm32f4xx_hal.h"
#include "check_data.h"
#include "usart.h"
#include "string.h"
#include <stdio.h>

uint8_t azimuth_rec_flag = 0; 
uint8_t azimuth_drive_data[12];


uint8_t azimuth_drive_dma_rx_buf[60];
static uint16_t azimuth_last_processed_pos = 0;

UART_HandleTypeDef huart3;  //RS422 方位驱动器
DMA_HandleTypeDef  hdma_usart3_rx;

/********************************USART3基础配置*****************************************/
 /**
  * @brief  USART3配置,460800 8-N-1
  *         方位驱动器 PD8(TX) PD9(RX)
  * @param  无
  * @retval 无
  */
void RS422_Azimuth_Drive_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct = {0};

    huart3.Instance          = USART3;
    huart3.Init.BaudRate     = 460800;
    huart3.Init.WordLength   = UART_WORDLENGTH_8B;
    huart3.Init.StopBits     = UART_STOPBITS_1;
    huart3.Init.Parity       = UART_PARITY_NONE;
    huart3.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart3.Init.Mode         = UART_MODE_TX_RX;
    huart3.Init.OverSampling = UART_OVERSAMPLING_16;

    // 标准HAL时钟使能
    __HAL_RCC_USART3_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    // USART3_TX PD8  RX PD9 合并初始化
    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    HAL_UART_Init(&huart3);

	// DMA接收初始化
	DMA_USART3_Init();
	// NVIC中断优先级配置
	USART3_NVIC_Config();
}

/********************************USART3 RX DMA初始化*****************************************/
/**
 * @brief USART3_RX DMA硬件映射 F4标准
 * USART3 RX：DMA1 Stream1 Channel4
 */
void DMA_USART3_Init(void)
{
	// 使能DMA1时钟
	__HAL_RCC_DMA1_CLK_ENABLE();

	hdma_usart3_rx.Instance = DMA1_Stream1;
	hdma_usart3_rx.Init.Channel = DMA_CHANNEL_4;
	hdma_usart3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
	hdma_usart3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
	hdma_usart3_rx.Init.MemInc = DMA_MINC_ENABLE;
	hdma_usart3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
	hdma_usart3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
	hdma_usart3_rx.Init.Mode = DMA_CIRCULAR;  // 循环DMA模式
	hdma_usart3_rx.Init.Priority = DMA_PRIORITY_HIGH;
	hdma_usart3_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
	HAL_DMA_Init(&hdma_usart3_rx);

	// DMA句柄关联USART3
	__HAL_LINKDMA(&huart3,hdmarx,hdma_usart3_rx);
}

/********************************NVIC中断配置*****************************************/
/**
 * @brief USART3 + DMA1 Stream1 NVIC中断使能与优先级
 */
void USART3_NVIC_Config(void)
{
	// DMA1 Stream1 对应USART3 RX中断
    HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);

	// USART3全局中断（IDLE空闲中断依赖）
    HAL_NVIC_SetPriority(USART3_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART3_IRQn);

	// 开启串口IDLE空闲检测中断
	__HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE);

	// 启动循环DMA接收
	if(HAL_UART_Receive_DMA(&huart3, (uint8_t*)azimuth_drive_dma_rx_buf, 60) != HAL_OK)
	{
		printf("USART3 DMA Start RX Fail\r\n");
	}
}

// ---------------------- 中断服务函数 ----------------------
/**
 * @brief DMA1 Stream1中断入口（USART3 RX对应DMA）
 */
void DMA1_Stream1_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_usart3_rx);
}

/**
 * @brief USART3全局中断服务函数，IDLE空闲中断环形缓冲区解析
 * 协议：12字节帧，帧头0xFE 0x26，前11字节异或校验
 */
void USART3_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart3);

	/* 处理空闲中断 */
    if (__HAL_UART_GET_FLAG(&huart3, UART_FLAG_IDLE) != RESET)
	{
		__HAL_UART_CLEAR_IDLEFLAG(&huart3);
        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_usart3_rx);
	  /* 计算当前DMA写指针位置（下次写入的位置） */
        uint16_t current_pos = 60 - dma_remain;
      /* 计算从上次处理位置到当前位置的接收长度（考虑缓冲区回绕） */
	    uint16_t len;
        if (current_pos >= azimuth_last_processed_pos)
        {
            len = current_pos - azimuth_last_processed_pos;
        }
		else
        {
            len = current_pos + 60 - azimuth_last_processed_pos;
        }
		if (len > 0)
        {
            /* 保存本次数据的起始位置 */
            uint16_t start = azimuth_last_processed_pos;
            /* 更新处理标记到当前指针 */
            azimuth_last_processed_pos = current_pos;

		    // 方位驱动器协议：固定12字节一帧
            if (len == 12)
            {
                // 环形缓冲区拷贝12字节完整帧
                if (start + 12 <= 60)
                {
                    memcpy(azimuth_drive_data, &azimuth_drive_dma_rx_buf[start], 12);
                }
                else
                {
                    uint16_t first_part = 60 - start;
                    memcpy(azimuth_drive_data, &azimuth_drive_dma_rx_buf[start], first_part);
                    memcpy(azimuth_drive_data + first_part, azimuth_drive_dma_rx_buf, 12 - first_part);
                }

				// 帧头+异或校验判断
				if((azimuth_drive_data[0] == 0xFE)&&(azimuth_drive_data[1] == 0x26)
				   &&(Calc_Sum8(azimuth_drive_data,11) == azimuth_drive_data[11]))
				{
					azimuth_rec_flag = 1;
				}
            }
		}
	}
}