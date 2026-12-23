#include "usart.h"

UART_HandleTypeDef huart1;  //RS232 调试串口
//UART_HandleTypeDef huart2;  //RS422 俯仰驱动器
UART_HandleTypeDef huart3;  //RS422 方位驱动器
UART_HandleTypeDef huart5;  //RS422 与图像板
UART_HandleTypeDef huart7;  //RS422 预留
UART_HandleTypeDef huart8;  //RS422/RS485 预留


/********************************USART1配置*****************************************/
 /**
  * @brief  USART1配置,工作模式配置。115200 8-N-1
  *         DEBUG PA9 PA10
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
    
    __USART1_CLK_ENABLE();
    __GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct); 
	
    HAL_UART_Init(&huart1);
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
	huart2.Init.BaudRate = 115200;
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
}

/********************************USART3配置*****************************************/
 /**
  * @brief  USART3配置,工作模式配置。115200 8-N-1
  *         方位驱动器 PD8 PD9
  * @param  无
  * @retval 无
  */
void RS422_Azimuth_Drive_Config(void)
{
    GPIO_InitTypeDef  GPIO_InitStruct;

    huart3.Instance          = USART3;
    huart3.Init.BaudRate     = 115200;
    huart3.Init.WordLength   = UART_WORDLENGTH_8B;
    huart3.Init.StopBits     = UART_STOPBITS_1;
    huart3.Init.Parity       = UART_PARITY_NONE;
    huart3.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart3.Init.Mode         = UART_MODE_TX_RX;

    __USART3_CLK_ENABLE();
    __GPIOD_CLK_ENABLE();

    // USART3_TX PD8
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    // USART3_RX PD9 完整赋值结构体，避免参数残留
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    HAL_UART_Init(&huart3);
}

/*********************************UART5配置******************************************/
 /**
  * @brief  UART5配置,工作模式配置。115200 8-N-1
  *         UART5_TX PC12  UART5_RX PD2
  *         图像板通信
  * @param  无
  * @retval 无
  */
void RS422_Image_Ctrl_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;

    huart5.Instance          = UART5;
    huart5.Init.BaudRate     = 115200;
    huart5.Init.WordLength   = UART_WORDLENGTH_8B;
    huart5.Init.StopBits     = UART_STOPBITS_1;
    huart5.Init.Parity       = UART_PARITY_NONE;
    huart5.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart5.Init.Mode         = UART_MODE_TX_RX;

    __UART5_CLK_ENABLE();
    __GPIOC_CLK_ENABLE();
    __GPIOD_CLK_ENABLE();

    // UART5_TX PC12
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // UART5_RX PD2 完整重新赋值，不复用前面结构体残留
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    HAL_UART_Init(&huart5);
}

/********************************UART7配置*****************************************/
 /**
  * @brief  UART7配置,工作模式配置。115200 8-N-1
  *         UART7_TX PE8  UART7_RX PE7
  *         预留
  * @param  无  
  * @retval 无
  */
void RS422_UART7_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	huart7.Instance = UART7;
	huart7.Init.BaudRate = 115200;
	huart7.Init.WordLength = UART_WORDLENGTH_8B;
	huart7.Init.StopBits = UART_STOPBITS_1;
	huart7.Init.Parity = UART_PARITY_NONE;
	huart7.Init.Mode = UART_MODE_TX_RX;
	huart7.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart7.Init.OverSampling = UART_OVERSAMPLING_16;

	__UART7_CLK_ENABLE();
	__GPIOE_CLK_ENABLE();

	// PE7 RX PE8 TX AF8_UART7
	GPIO_InitStruct.Pin = GPIO_PIN_7 | GPIO_PIN_8;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART7;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
	
	HAL_UART_Init(&huart7);
}

/********************************UART8配置*****************************************/
 /**
  * @brief  UART8配置,工作模式配置。115200 8-N-1
  *         预留	// PE0 RX, PE1 TX
  * @param  无  
  * @retval 无
  */
void RS422_RS485_UART8_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	// 1. 开启外设时钟
	__HAL_RCC_UART8_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();

	// PE0 RX, PE1 TX 复用AF8 UART8
	GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART8;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	// 2. UART8参数配置（可自行修改波特率）
	huart8.Instance = UART8;
	huart8.Init.BaudRate = 115200;
	huart8.Init.WordLength = UART_WORDLENGTH_8B;
	huart8.Init.StopBits = UART_STOPBITS_1;
	huart8.Init.Parity = UART_PARITY_NONE;
	huart8.Init.Mode = UART_MODE_TX_RX;
	huart8.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart8.Init.OverSampling = UART_OVERSAMPLING_16;
	HAL_UART_Init(&huart8);
}




//#include "rs422_gyro_uart4.h"
//#include "usart.h"

//uint8_t gyro_dma_rx_buf[DMA_BUF_LEN];
//UART_HandleTypeDef huart2;
//DMA_HandleTypeDef hdma_usart2_rx;

///**
// * @brief USART2 + GPIO + DMA + NVIC 完整初始化
// */
//void RS422_Gyro_Drive_Config(void)
//{
//	GPIO_InitTypeDef  GPIO_InitStruct = {0};
//	
//	huart2.Instance = USART2;
//	huart2.Init.BaudRate = 460800;
//	huart2.Init.WordLength = UART_WORDLENGTH_8B;
//	huart2.Init.StopBits = UART_STOPBITS_1;
//	huart2.Init.Parity = UART_PARITY_NONE;
//	huart2.Init.Mode = UART_MODE_TX_RX;
//	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
//	huart2.Init.OverSampling = UART_OVERSAMPLING_16;

//	__HAL_RCC_USART2_CLK_ENABLE();
//    __HAL_RCC_GPIOA_CLK_ENABLE();

//    // PA2 TX, PA3 RX AF7
//    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
//    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
//    GPIO_InitStruct.Pull = GPIO_PULLUP; // RX上拉防浮空噪声
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
//    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
//    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
//	
//	HAL_UART_Init(&huart2);

//	// DMA初始化
//	DMA_USART2_Init();
//	// NVIC中断配置
//	USART2_NVIC_Config();
//}

///**
// * @brief DMA1 Stream5 Channel4 对应USART2 RX F4标准映射
// */
//void DMA_USART2_Init(void)
//{
//	__HAL_RCC_DMA1_CLK_ENABLE();

//	hdma_usart2_rx.Instance = DMA1_Stream5;
//	hdma_usart2_rx.Init.Channel = DMA_CHANNEL_4;
//	hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
//	hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
//	hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
//	hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
//	hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
//	hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;  // 循环DMA持续接收
//	hdma_usart2_rx.Init.Priority = DMA_PRIORITY_HIGH;
//	hdma_usart2_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

//	if(HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
//	{
//		printf("USART2 DMA RX Init Err\r\n");
//	}
//	// 绑定串口DMA句柄
//	__HAL_LINKDMA(&huart2, hdmarx, hdma_usart2_rx);
//}

///**
// * @brief NVIC优先级与中断使能
// */
//void USART2_NVIC_Config(void)
//{
//	// DMA1 Stream5 中断
//	HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 1, 1);
//	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
//	// USART2全局中断
//	HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);
//	HAL_NVIC_EnableIRQ(USART2_IRQn);
//	//IDLE中断
//	__HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);
//	if(HAL_UART_Receive_DMA(&huart2, (uint8_t*)gyro_dma_rx_buf, DMA_BUF_LEN) != HAL_OK)
//	{
//		printf("USART2 DMA Start RX Fail\r\n");
//	}	
//}

//// 中断服务函数 必须存在，否则中断无法进入HAL库处理
//void DMA1_Stream5_IRQHandler(void)
//{
//	HAL_DMA_IRQHandler(&hdma_usart2_rx);
//}
//void USART2_IRQHandler(void)
//{
//	HAL_UART_IRQHandler(&huart2);
//	 /* 处理空闲中断 */
//    if (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_IDLE) != RESET)
//	{
//		__HAL_UART_CLEAR_IDLEFLAG(&huart2);
//        uint16_t dma_remain = __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
//	  /* 计算当前DMA写指针位置（下次写入的位置） */
//        uint16_t current_pos = DMA_BUF_LEN - dma_remain;
//        // 中断内不建议printf调试，测试临时用
//        printf("%d\r\n",current_pos);
//	}
//}

