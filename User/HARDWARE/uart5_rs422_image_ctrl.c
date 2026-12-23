#include "uart5_rs422_image_ctrl.h"
#include "stm32f4xx_hal.h"
#include "check_data.h"
#include "string.h"
#include "usart1_rs232_debug.h"
uint8_t img_rec_flag = 0;
uint8_t img_dma_rx_buf[IMG_DMA_BUF_LEN];
uint8_t img_data[21];
/* 记录上一次处理到的缓冲区位置（在中断中更新） */
static uint16_t last_processed_pos = 0;

UART_HandleTypeDef huart5;
DMA_HandleTypeDef  hdma_uart5_rx;

/**
 * @brief UART5 + PC12(TX) PD2(RX) + DMA + NVIC 完整初始化
 * @note 图像控制RS422，115200 8N1
 */
void RS422_Image_Ctrl_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	huart5.Instance = UART5;
	huart5.Init.BaudRate = 460800;
	huart5.Init.WordLength = UART_WORDLENGTH_8B;
	huart5.Init.StopBits = UART_STOPBITS_1;
	huart5.Init.Parity = UART_PARITY_NONE;
	huart5.Init.Mode = UART_MODE_TX_RX;
	huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart5.Init.OverSampling = UART_OVERSAMPLING_16;
		
    __HAL_RCC_UART5_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	
	// PC12 TX UART5 AF8
	GPIO_InitStruct.Pin = GPIO_PIN_12;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	// PD2 RX UART5 AF8
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	HAL_UART_Init(&huart5);
	// DMA初始化
	DMA_USART5_Init();
	// NVIC中断配置
	USART5_NVIC_Config();
}

/**
 * @brief DMA初始化 UART5 RX
 * @note STM32F4 UART5_RX -> DMA1 Stream0 Channel4
 */
void DMA_USART5_Init(void)
{
	__HAL_RCC_DMA1_CLK_ENABLE();
	hdma_uart5_rx.Instance = DMA1_Stream0;
	hdma_uart5_rx.Init.Channel = DMA_CHANNEL_4;
	hdma_uart5_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
	hdma_uart5_rx.Init.PeriphInc = DMA_PINC_DISABLE;
	hdma_uart5_rx.Init.MemInc = DMA_MINC_ENABLE;
	hdma_uart5_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
	hdma_uart5_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
	hdma_uart5_rx.Init.Mode = DMA_CIRCULAR;
	hdma_uart5_rx.Init.Priority = DMA_PRIORITY_HIGH;
	hdma_uart5_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
	HAL_DMA_Init(&hdma_uart5_rx);
	// 关联DMA到UART5
	__HAL_LINKDMA(&huart5,hdmarx,hdma_uart5_rx);
}

/**
 * @brief NVIC优先级与中断使能
 * DMA1 Stream0 IRQn 、UART5_IRQn
 */
void USART5_NVIC_Config(void)
{
	// DMA1 Stream2 对应UART5_RX
    HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 1);
    HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
	
    HAL_NVIC_SetPriority(UART5_IRQn, 0, 1);
    HAL_NVIC_EnableIRQ(UART5_IRQn);
	// 开启IDLE空闲中断
	__HAL_UART_ENABLE_IT(&huart5, UART_IT_IDLE);
	// 启动循环DMA接收
	if(HAL_UART_Receive_DMA(&huart5, (uint8_t*)img_dma_rx_buf, IMG_DMA_BUF_LEN) != HAL_OK)
	{
		// 这里替换成你的打印接口
		// printf("UART5 DMA Start RX Fail\r\n");
	}	
}

// ---------------------- 中断服务函数 ----------------------
// DMA1 Stream0中断入口（UART5 RX对应DMA）
void DMA1_Stream0_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_uart5_rx);
}

// UART5全局中断服务函数，内置IDLE判断逻辑
void UART5_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart5);
	/* 处理空闲中断 */
    if (__HAL_UART_GET_FLAG(&huart5, UART_FLAG_IDLE) != RESET)
	{
		__HAL_UART_CLEAR_IDLEFLAG(&huart5);
        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_uart5_rx);
	  /* 计算当前DMA写指针位置（下次写入的位置） */
        uint16_t current_pos = IMG_DMA_BUF_LEN - dma_remain;
      /* 计算从上次处理位置到当前位置的接收长度（考虑缓冲区回绕） */
	    uint16_t len;
        if (current_pos >= last_processed_pos)
        {
            len = current_pos - last_processed_pos;
        }	
		else
        {
            len = current_pos + IMG_DMA_BUF_LEN - last_processed_pos;
        }
		if (len > 0)
        {
            /* 保存本次数据的起始位置 */
            uint16_t start = last_processed_pos;
            /* 更新 last_processed_pos 为当前写指针，表示这些数据已被处理/跳过 */
            last_processed_pos = current_pos;
			if (start + len <= IMG_DMA_BUF_LEN)
			{
				memcpy(img_data, &img_dma_rx_buf[start], len);
			}
			else
			{
				uint16_t first_part = IMG_DMA_BUF_LEN - start;
				memcpy(img_data, &img_dma_rx_buf[start], first_part);
				memcpy(img_data + first_part, img_dma_rx_buf, len - first_part);
			}
			
		    /* 控制模式指令包*/
            if (len == 19)
            {
 				if((img_data[0] == 0x55) && (img_data[1] == 0xAA) && (Calc_XOR_Checksum(img_data,18) == img_data[18]))
				{
					img_rec_flag = 1;
				}
			}
		    /* 传感器信息指令包 */
            if (len == 13)
            {
				if((img_data[0] == 0x55)&&(img_data[1] == 0xAA)&&(Calc_XOR_Checksum(img_data,12) == img_data[12]))
				{
					img_rec_flag = 2;
				}
			}			
		    /* 伺服调试指令包 */
            if (len == 10)
            {
				if((img_data[0] == 0x55)&&(img_data[1] == 0xAA)&&(Calc_XOR_Checksum(img_data,9) == img_data[9]))
				{
					img_rec_flag = 3;
				}
			}			
		}
	}
}




////重定向c库函数printf到串口DEBUG_USART，重定向后可使用printf函数
//int fputc(int ch, FILE *f)
//{
//	/* 发送一个字节数据到串口DEBUG_USART */
//	HAL_UART_Transmit(&huart5, (uint8_t *)&ch, 1, 1000);	
//	return (ch);
//}

/////重定向c库函数scanf到串口DEBUG_USART，重写向后可使用scanf、getchar等函数
//int fgetc(FILE *f)
//{
//	int ch;
//	HAL_UART_Receive(&huart5, (uint8_t *)&ch, 1, 1000);	
//	return (ch);
//}


