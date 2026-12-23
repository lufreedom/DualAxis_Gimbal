#include "usart1_rs232_debug.h"
#include "string.h"

uint8_t debug_rec_flag = 0;
uint8_t debug_uart_rx_data[9];

// DMA环形接收缓冲区，和USART2保持一致长度60
uint8_t debug_dma_rx_buf[60];
/* 记录上一次处理到的缓冲区位置（IDLE中断内更新） */
static uint16_t debug_last_processed_pos = 0;

UART_HandleTypeDef huart1;  //RS232 调试串口
DMA_HandleTypeDef  hdma_usart1_rx;

 /**
  * @brief  USART1配置,工作模式配置。115200 8-N-1
  *         DEBUG PA9(TX) PA10(RX)
  * @param  无
  * @retval 无
  */
void RS232_Debug_Config(void)
{
    GPIO_InitTypeDef  GPIO_InitStruct;

    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = 115200;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;

    __USART1_CLK_ENABLE();
    __GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_UART_Init(&huart1);
    // DMA接收初始化
    DMA_USART1_Init();
    // NVIC中断优先级配置
    USART1_NVIC_Config();
}

/********************************USART1 RX DMA初始化*****************************************/
/**
 * @brief USART1_RX DMA硬件映射 STM32F4
 * USART1 RX：DMA1 Stream2 Channel4
 */
void DMA_USART1_Init(void)
{
    // 使能DMA1时钟
    __HAL_RCC_DMA2_CLK_ENABLE();

    hdma_usart1_rx.Instance = DMA2_Stream2;
    hdma_usart1_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_CIRCULAR;  // 循环DMA模式
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_HIGH;
    hdma_usart1_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    HAL_DMA_Init(&hdma_usart1_rx);

    // DMA句柄关联USART1
    __HAL_LINKDMA(&huart1,hdmarx,hdma_usart1_rx);
}

/********************************NVIC中断配置*****************************************/
/**
 * @brief USART1 + DMA2 Stream2 NVIC中断使能与优先级
 */
void USART1_NVIC_Config(void)
{
    // DMA1 Stream2 对应USART1 RX中断
    HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

    // USART1全局中断（IDLE空闲中断依赖）
    HAL_NVIC_SetPriority(USART1_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);

    // 开启串口IDLE空闲检测中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

    // 启动循环DMA接收
    if(HAL_UART_Receive_DMA(&huart1, (uint8_t*)debug_dma_rx_buf, 60) != HAL_OK)
    {
        printf("USART1 DMA Start RX Fail\r\n");
    }
}

// ---------------------- 中断服务函数 ----------------------
/**
 * @brief DMA1 Stream2中断入口（USART1 RX对应DMA）
 */
void DMA2_Stream2_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_usart1_rx);
}

/**
 * @brief USART1全局中断服务函数，IDLE空闲中断环形缓冲区解析
 * 和USART2俯仰驱动器代码逻辑完全一致
 */
void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart1);

    /* 处理空闲中断 */
    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_IDLE) != RESET)
    {
			
        __HAL_UART_CLEAR_IDLEFLAG(&huart1);
        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_usart1_rx);
        /* 计算当前DMA写指针位置（下次写入的位置） */
        uint16_t current_pos = 60 - dma_remain;
        /* 计算从上次处理位置到当前位置的接收长度（考虑缓冲区回绕） */
        uint16_t len;
        if (current_pos >= debug_last_processed_pos)
        {
            len = current_pos - debug_last_processed_pos;
        }
        else
        {
            len = current_pos + 60 - debug_last_processed_pos;
        }
        if (len > 0)
        {
            /* 保存本次数据的起始位置 */
            uint16_t start = debug_last_processed_pos;
            /* 更新处理标记到当前指针 */
            debug_last_processed_pos = current_pos;

            // ========== 调试串口通信协议解析区（和上位机Qt通信12字节帧） ==========
            if (len == 9)
            {
                // 环形缓冲区拷贝12字节完整帧
                if (start + 9 <= 60)
                {
                    memcpy(debug_uart_rx_data, &debug_dma_rx_buf[start], 9);
                }
                else
                {
                    uint16_t first_part = 60 - start;
                    memcpy(debug_uart_rx_data, &debug_dma_rx_buf[start], first_part);
                    memcpy(debug_uart_rx_data + first_part, debug_dma_rx_buf, 9 - first_part);
                }

                if((debug_uart_rx_data[0] == 0x55)&&(debug_uart_rx_data[1] == 0xAA))
                {
                    extern uint8_t Calc_Sum8(uint8_t *buf,uint16_t len);
                    if(Calc_Sum8(debug_uart_rx_data,8) == debug_uart_rx_data[8])
                    {
                        debug_rec_flag = 1;
                        // 在此解析Qt下发AZ/EL角度指令
                    }
                }
            }
            // ======================================================================
        }
    }
}


///重定向c库函数printf到串口DEBUG_USART，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
	/* 发送一个字节数据到串口DEBUG_USART */
	HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 1000);	
	return (ch);
}

///重定向c库函数scanf到串口DEBUG_USART，重写向后可使用scanf、getchar等函数
int fgetc(FILE *f)
{
	int ch;
	HAL_UART_Receive(&huart1, (uint8_t *)&ch, 1, 1000);	
	return (ch);
}



