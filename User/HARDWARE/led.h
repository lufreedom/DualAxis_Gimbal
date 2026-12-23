#ifndef __LED_H
#define __LED_H

#include "stm32f4xx_hal.h"

/***************************引脚定义****************************/
#define LED1_PIN                  GPIO_PIN_4             
#define LED1_GPIO_PORT            GPIOC                    
#define LED1_GPIO_CLK_ENABLE()    __GPIOC_CLK_ENABLE()


/********************** 控制LED灯亮灭的宏 **********************/
/****************** LED低电平亮，设置ON=0，OFF=1 ***************/
/********** 若LED高电平亮，把宏设置成ON=1 ，OFF=0 即可 **********/
#define ON  GPIO_PIN_RESET
#define OFF GPIO_PIN_SET

/**************** 带参宏，可以像内联函数一样使用 ****************/
#define LED1(a)	        HAL_GPIO_WritePin(LED1_GPIO_PORT,LED1_PIN,a)
#define LED1_TOGGLE()	HAL_GPIO_TogglePin(LED1_GPIO_PORT,LED1_PIN)


void LED_GPIO_Config(void);
#endif
