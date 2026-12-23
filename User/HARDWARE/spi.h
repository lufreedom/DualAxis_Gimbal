#ifndef __SPI_H
#define __SPI_H

#include "stm32f4xx_hal.h"

// 硬件引脚定义
#define MCU_FLASH_CS_GPIO_PORT  GPIOA
#define MCU_FLASH_CS_GPIO_PIN   GPIO_PIN_15

#define FLASH_CS_LOW()      HAL_GPIO_WritePin(MCU_FLASH_CS_GPIO_PORT, MCU_FLASH_CS_GPIO_PIN, GPIO_PIN_RESET)
#define FLASH_CS_HIGH()     HAL_GPIO_WritePin(MCU_FLASH_CS_GPIO_PORT, MCU_FLASH_CS_GPIO_PIN, GPIO_PIN_SET)

extern SPI_HandleTypeDef hspi1;

// 初始化
void FLASH_SPI_Init(void);

#endif
