#ifndef __ADC_H
#define __ADC_H

#include "stm32f4xx_hal.h"

extern ADC_HandleTypeDef hadc1;

void MX_ADC1_Init(void);
// 读取原始ADC采样值
uint16_t ADC_ReadRaw(uint32_t channel);
// 读取实际电压（默认3.3V参考）
float ADC_ReadVoltage(uint32_t channel);

#endif

