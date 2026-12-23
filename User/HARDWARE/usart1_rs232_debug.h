#ifndef __USART1_RS232_DEBUG_H
#define __USART1_RS232_DEBUG_H

#include "stm32f4xx_hal.h"
#include <stdio.h>

extern uint8_t debug_rec_flag;
extern uint8_t debug_uart_rx_data[9];
extern uint8_t debug_dma_rx_buf[60];

extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx;

void RS232_Debug_Config(void);
void DMA_USART1_Init(void);
void USART1_NVIC_Config(void);

#endif
