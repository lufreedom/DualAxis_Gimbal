#include "adc.h"

ADC_HandleTypeDef hadc1;

/**
 * @brief ADC1初始化 PA0=IN0 PA1=IN1
 * 单通道单次转换模式，软件触发
 */
void MX_ADC1_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    // 时钟使能
    __HAL_RCC_ADC1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // PA0 PA1 模拟输入，无上下拉
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // ADC1基础配置
    hadc1.Instance = ADC1;
    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4; // APB2=84M /4 =21M ADC时钟
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;            // 12位 0~4095
    hadc1.Init.ScanConvMode = DISABLE;                     // 单通道关闭扫描
    hadc1.Init.ContinuousConvMode = DISABLE;               // 单次转换
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;     // 软件触发
    hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;         // 单次转换完成标志
    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
       // Error_Handler();
    }

    // 通道配置函数内部动态切换IN0/IN1，这里无需固定配置通道
}

/**
 * @brief 读取指定通道原始ADC值
 * @param channel ADC_CHANNEL_0(PA0) / ADC_CHANNEL_1(PA1)
 * @retval 12bit原始值 0~4095
 */
uint16_t ADC_ReadRaw(uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    // 配置当前要采集的通道
    sConfig.Channel = channel;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES; // 长采样时间，提高精度
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        return 0;
    }

    // 开启ADC
    HAL_ADC_Start(&hadc1);
    // 等待转换完成
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    // 获取采样值
    uint16_t raw_val = HAL_ADC_GetValue(&hadc1);
    // 关闭ADC
    HAL_ADC_Stop(&hadc1);

    return raw_val;
}

/**
 * @brief 读取通道电压 V = raw * 3.3 / 4095
 * @param channel ADC_CHANNEL_0 / ADC_CHANNEL_1
 * @retval 电压值 float
 */
float ADC_ReadVoltage(uint32_t channel)
{
    uint16_t raw = ADC_ReadRaw(channel);
    return (float)raw * 3.3f / 4095.0f;
}
