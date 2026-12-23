#include "usart2_rs422_pitch_drive.h"

uint8_t pitch_rec_flag = 0;
uint8_t pitch_drive_data[12];

// DMA环形接收缓冲区，和UART4保持一致长度60
uint8_t pitch_drive_dma_rx_buf[60];
/* 记录上一次处理到的缓冲区位置（IDLE中断内更新） */
static uint16_t pitch_last_processed_pos = 0;

UART_HandleTypeDef huart2;  //RS422 俯仰驱动器
DMA_HandleTypeDef  hdma_usart2_rx;

/********************************USART2配置*****************************************/
 /**
  * @brief  俯仰驱动器  PA2 PA3   115200 8-N-1  
  * @param  无
  * @retval 无
  */  
void RS422_Pitch_Drive_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 460800;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;

	__USART2_CLK_ENABLE();
    __GPIOA_CLK_ENABLE();

    // PA2 TX, PA3 RX
    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	HAL_UART_Init(&huart2);
	// DMA接收初始化
	DMA_USART2_Init();
	// NVIC中断优先级配置
	USART2_NVIC_Config();
}

/********************************USART2 RX DMA初始化*****************************************/
/**
 * @brief USART2_RX DMA硬件映射 F4标准
 * USART2 RX：DMA1 Stream5 Channel4
 */
void DMA_USART2_Init(void)
{
	// 使能DMA1时钟
	__HAL_RCC_DMA1_CLK_ENABLE();

	hdma_usart2_rx.Instance = DMA1_Stream5;
	hdma_usart2_rx.Init.Channel = DMA_CHANNEL_4;
	hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
	hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
	hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
	hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
	hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
	hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;  // 循环DMA模式
	hdma_usart2_rx.Init.Priority = DMA_PRIORITY_HIGH;
	hdma_usart2_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
	HAL_DMA_Init(&hdma_usart2_rx);

	// DMA句柄关联USART2
	__HAL_LINKDMA(&huart2,hdmarx,hdma_usart2_rx);
}

/********************************NVIC中断配置*****************************************/
/**
 * @brief USART2 + DMA1 Stream5 NVIC中断使能与优先级
 */
void USART2_NVIC_Config(void)
{
	// DMA1 Stream5 对应USART2 RX中断
    HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

	// USART2全局中断（IDLE空闲中断依赖）
    HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);

	// 开启串口IDLE空闲检测中断
	__HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);

	// 启动循环DMA接收
	if(HAL_UART_Receive_DMA(&huart2, (uint8_t*)pitch_drive_dma_rx_buf, 60) != HAL_OK)
	{
		printf("USART2 DMA Start RX Fail\r\n");
	}
}

// ---------------------- 中断服务函数 ----------------------
/**
 * @brief DMA1 Stream5中断入口（USART2 RX对应DMA）
 */
void DMA1_Stream5_IRQHandler(void)
{
	HAL_DMA_IRQHandler(&hdma_usart2_rx);
}

/**
 * @brief USART2全局中断服务函数，IDLE空闲中断环形缓冲区解析
 * 逻辑完全和UART4陀螺保持一致，可根据驱动器协议修改帧头、帧长度、校验逻辑
 */
void USART2_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart2);

	/* 处理空闲中断 */
    if (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_IDLE) != RESET)
	{
		//printf("------***-------\r\n");
		__HAL_UART_CLEAR_IDLEFLAG(&huart2);
        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
	  /* 计算当前DMA写指针位置（下次写入的位置） */
        uint16_t current_pos = 60 - dma_remain;
      /* 计算从上次处理位置到当前位置的接收长度（考虑缓冲区回绕） */
	    uint16_t len;
        if (current_pos >= pitch_last_processed_pos)
        {
            len = current_pos - pitch_last_processed_pos;
        }
		else
        {
            len = current_pos + 60 - pitch_last_processed_pos;
        }
		if (len > 0)
        {
			
            /* 保存本次数据的起始位置 */
            uint16_t start = pitch_last_processed_pos;
            /* 更新处理标记到当前指针 */
            pitch_last_processed_pos = current_pos;

		    // ========== 此处修改为你的俯仰驱动器协议 ==========
		    // 示例：若驱动器一帧固定15字节，帧头0xAA 0x55，XOR校验，和陀螺一致
            if (len == 12)
            {
                // 环形缓冲区拷贝15字节完整帧
                if (start + 12 <= 60)
                {
                    memcpy(pitch_drive_data, &pitch_drive_dma_rx_buf[start], 12);
                }
                else
                {
                    uint16_t first_part = 60 - start;
                    memcpy(pitch_drive_data, &pitch_drive_dma_rx_buf[start], first_part);
                    memcpy(pitch_drive_data + first_part, pitch_drive_dma_rx_buf, 12 - first_part);
                }

				// 校验逻辑，根据驱动器实际协议修改
				if((pitch_drive_data[0] == 0xFE)&&(pitch_drive_data[1] == 0x26)
				   &&(Calc_Sum8(pitch_drive_data,11) == pitch_drive_data[11]))
				{

					pitch_rec_flag = 1;
					// ===================== 驱动器数据解析 =====================
					// 此处填充俯仰驱动器数据解析代码
					// 例：PitchDriveData.angle = ......;
				}
            }
			// ======================================================
		}
	}
}
