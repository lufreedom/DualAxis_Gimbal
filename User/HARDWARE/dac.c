    #include "dac.h"

// 12正弦波表 0~4095
const uint16_t Sine12bit[32] = {
	2048, 2460, 2856, 3218, 3532, 3786, 3969, 4072,
	4093, 4031, 3887, 3668, 3382, 3042, 2661, 2255,
	1841, 1435, 1054, 714, 428, 209, 65, 3,
	24, 127, 310, 564, 878, 1240, 1636, 2048
};

DAC_HandleTypeDef hdac;
DMA_HandleTypeDef hdma_dac1;  // DAC1_CH1 PA4
DMA_HandleTypeDef hdma_dac2;  // DAC1_CH2 PA5
TIM_HandleTypeDef htim2;

/**
 * @brief 双DAC通道DMA+TIM2触发统一配置
 */
void DAC_Dual_DMA_Config(void)
{
	// 时钟是使能
	__HAL_RCC_DMA1_CLK_ENABLE();
	__HAL_RCC_DAC_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_TIM2_CLK_ENABLE();

	DAC_ChannelConfTypeDef sConfig = {0};

	// 1. 初始化TIM2 作为DAC触发源 TRGO_UPDATE
	TIM_Base_InitTypeDef timbasecfg = {0};
	htim2.Instance = TIM2;
	htim2.Init.Prescaler = 83;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 999;
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
	{
		while(1);
	}
	TIM_MasterConfigTypeDef sMasterConfig = {0};
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_ENABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
	{
		while(1);
	}

	// 2. DAC外设初始化
	hdac.Instance = DAC;
	if (HAL_DAC_Init(&hdac) != HAL_OK)
	{
		while(1);
	}

	// 配置通道1 PA4
	sConfig.DAC_Trigger = DAC_TRIGGER_T2_TRGO;
	sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
	if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
	{
		while(1);
	}

	// 配置通道2 PA5
	if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_2) != HAL_OK)
	{
		while(1);
	}

	// DMA中断配置
	HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
	HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);
}

/**
 * @brief 启动DAC通道1 PA4 DMA正弦输出
 */
void DAC_OUT_CH1_Data(void)
{
	// 开启定时器触发
	if (HAL_TIM_Base_Start(&htim2) != HAL_OK)
	{
		while(1);
	}
	// 启动CH1 DMA循环输出正弦表
	if (HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t *)Sine12bit, 32, DAC_ALIGN_12B_R) != HAL_OK)
	{
		while(1);
	}
}

/**
 * @brief 启动DAC通道2 PA5 DMA正弦输出
 */
void DAC_OUT_CH2_Data(void)
{
	if (HAL_TIM_Base_Start(&htim2) != HAL_OK)
	{
		while(1);
	}
	// 启动CH2 DMA循环输出正弦表
	if (HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_2, (uint32_t *)Sine12bit, 32, DAC_ALIGN_12B_R) != HAL_OK)
	{
		while(1);
	}
}

void DAC_Stop_CH1(void)
{
	HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);
}

void DAC_Stop_CH2(void)
{
	HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_2);
}

/**
 * @brief DAC底层Msp初始化:PA4 PA5 + 两路DMA
 */
void HAL_DAC_MspInit(DAC_HandleTypeDef* hdac)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	if(hdac->Instance == DAC)
	{
		// PA4 CH1 PA5 CH5 模拟输出
		GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

		// DMA1 Stream5 CH7 -- DAC1 CH1
		hdma_dac1.Instance = DMA1_Stream5;
		hdma_dac1.Init.Channel = DMA_CHANNEL_7;
		hdma_dac1.Init.Direction = DMA_MEMORY_TO_PERIPH;
		hdma_dac1.Init.PeriphInc = DMA_PINC_DISABLE;
		hdma_dac1.Init.MemInc = DMA_MINC_ENABLE;
		hdma_dac1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
		hdma_dac1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
		hdma_dac1.Init.Mode = DMA_CIRCULAR;
		hdma_dac1.Init.Priority = DMA_PRIORITY_HIGH;
		hdma_dac1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
		if (HAL_DMA_Init(&hdma_dac1) != HAL_OK)
		{
			while(1);
		}
		__HAL_LINKDMA(hdac, DMA_Handle1, hdma_dac1);

		// DMA1 Stream6 CH7 -- DAC1 CH2
		hdma_dac2.Instance = DMA1_Stream6;
		hdma_dac2.Init.Channel = DMA_CHANNEL_7;
		hdma_dac2.Init.Direction = DMA_MEMORY_TO_PERIPH;
		hdma_dac2.Init.PeriphInc = DMA_PINC_DISABLE;
		hdma_dac2.Init.MemInc = DMA_MINC_ENABLE;
		hdma_dac2.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
		hdma_dac2.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
		hdma_dac2.Init.Mode = DMA_CIRCULAR;
		hdma_dac2.Init.Priority = DMA_PRIORITY_HIGH;
		hdma_dac2.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
		if (HAL_DMA_Init(&hdma_dac2) != HAL_OK)
		{
			while(1);
		}
		__HAL_LINKDMA(hdac, DMA_Handle2, hdma_dac2);
	}
}

/**
 * @brief DAC底层资源释放
 */
void HAL_DAC_MspDeInit(DAC_HandleTypeDef* hdac)
{
	if(hdac->Instance == DAC)
	{
		__HAL_RCC_DAC_CLK_DISABLE();
		HAL_GPIO_DeInit(GPIOA, GPIO_PIN_4 | GPIO_PIN_5);
		HAL_DMA_DeInit(hdac->DMA_Handle1);
		HAL_DMA_DeInit(hdac->DMA_Handle2);
		HAL_NVIC_DisableIRQ(DMA1_Stream5_IRQn);
		HAL_NVIC_DisableIRQ(DMA1_Stream6_IRQn);
	}
}

/**
 * @brief TIM2底层初始化
 */
//void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim_base)
//{
//	if(htim_base->Instance == TIM2)
//	{
//		__HAL_RCC_TIM2_CLK_ENABLE();
//	}
//}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* htim_base)
{
	if(htim_base->Instance == TIM2)
	{
		__HAL_RCC_TIM2_CLK_DISABLE();
	}
}
