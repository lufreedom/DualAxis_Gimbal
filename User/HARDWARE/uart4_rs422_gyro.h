#ifndef __RS422_GYRO_UART4_H
#define __RS422_GYRO_UART4_H
#include "stm32f4xx_hal.h"


// 帧参数，根据驱动器实际帧长自行修改
#define DMA_BUF_LEN       60 // 60字节大容量缓冲，防溢出

// 分度值（手册给出）
#define GYRO_SCALE_FACTOR  0.0004768f   // 角速度系数 °/LSB
#define TEMP_SCALE_FACTOR  0.001953125f // 温度系数 ℃/LSB
#define TEMP_OFFSET         23.0f        // 温度偏移


void RS422_Gyro_Config(void);
void DMA_USART4_Init(void);
void USART4_NVIC_Config(void);

#endif
