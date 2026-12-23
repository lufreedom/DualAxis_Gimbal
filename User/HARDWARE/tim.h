#ifndef __TIM_H
#define __TIM_H

#include "stm32f4xx_hal.h"

typedef struct  {
    uint8_t     tim_100us;
	uint8_t     tim_500us;
    uint8_t     tim_1ms;
    uint8_t     tim_2ms;
    uint8_t     tim_8ms;
    uint8_t     tim_10ms;
    uint8_t     tim_20ms;
    uint8_t     tim_31ms;
    uint8_t	   tim_50ms;
    uint8_t     tim_100ms;
	uint8_t    tim_500ms;
    uint8_t     tim_1s;	
    int    cnt;
} TIM_CLK;

void MX_TIM6_Init(void);

#endif

