#ifndef __DAC_H
#define __DAC_H

#include "stm32f4xx_hal.h"

extern DAC_HandleTypeDef hdac;
extern DMA_HandleTypeDef hdma_dac1;
extern DMA_HandleTypeDef hdma_dac2;
extern TIM_HandleTypeDef htim2;

void DAC_Dual_DMA_Config(void);
void DAC_OUT_CH1_Data(void);
void DAC_OUT_CH2_Data(void);
void DAC_Stop_CH1(void);
void DAC_Stop_CH2(void);
#endif

