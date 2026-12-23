#ifndef __GPIO_H
#define __GPIO_H

#include "stm32f4xx_hal.h"

void RS422_RS485_Shift_GPIO_Config(void);
void RS422_Mode(void);
void RS485_Send_Mode(void);
void RS485_Recv_Mode(void);

#endif

