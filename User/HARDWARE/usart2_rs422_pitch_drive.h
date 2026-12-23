#ifndef __USART2_RS422_PITCH_DRIVE_H
#define __USART2_RS422_PITCH_DRIVE_H

#include "stm32f4xx_hal.h"
#include <stdio.h>

// 全局句柄与缓冲区外部声明
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart2_rx;

// 对外函数声明
void RS422_Pitch_Drive_Config(void);
void DMA_USART2_Init(void);
void USART2_NVIC_Config(void);

#endif
