#ifndef __GXHT30_H
#define __GXHT30_H

#include "stm32f4xx_hal.h"
#include "i2c.h"

/* 硬件I2C句柄 */
#define TH_I2C_HANDLE    hi2c2
/* GXHT30 7bit地址，ADDR接地0x44，接VDD 0x45 */
#define GXHT30_ADDR_7BIT 0x44
#define GXHT30_WR_ADDR   (GXHT30_ADDR_7BIT << 1)
#define GXHT30_RD_ADDR   ((GXHT30_ADDR_7BIT << 1) | 0x01)

/* 单次测量命令：高重复率+Clock Stretching开启 */
#define GXHT30_SINGLE_HIGH  0x2C06
/* 软复位命令 */
#define GXHT30_SOFT_RESET   0x30A2

/* 函数声明 */
HAL_StatusTypeDef GXHT30_SoftReset(void);
uint8_t GXHT30_CRC8(uint8_t *data, uint8_t len);
HAL_StatusTypeDef GXHT30_ReadData(float *temp, float *humi);

#endif
