#ifndef __USART3_RS422_AZIMUTH_DRIVE_H
#define __USART3_RS422_AZIMUTH_DRIVE_H

#include "stm32f4xx_hal.h"
#include <stdio.h>

// 全局句柄外部声明
extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_rx;

// 对外接口函数
void RS422_Azimuth_Drive_Config(void);
void DMA_USART3_Init(void);
void USART3_NVIC_Config(void);

#endif
