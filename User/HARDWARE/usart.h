#ifndef __USART_H
#define __USART_H

#include "stm32f4xx_hal.h"
#include <stdio.h>

void RS232_Debug_Config(void);
//void RS422_Pitch_Drive_Config(void);
void RS422_Azimuth_Drive_Config(void);
void RS422_Image_Ctrl_Config(void);
void RS422_UART7_Config(void);
void RS422_RS485_UART8_Init(void);

#endif
