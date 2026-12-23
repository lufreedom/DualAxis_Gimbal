#ifndef __UART5_RS422_IMAGE_CTRL_H
#define __UART5_RS422_IMAGE_CTRL_H

#include "stm32f4xx_hal.h"
#include <stdio.h>

#define IMG_DMA_BUF_LEN     80          // 和陀螺DMA缓冲区保持一致大小，可按需修改
extern UART_HandleTypeDef huart5;
extern DMA_HandleTypeDef  hdma_uart5_rx;

extern uint8_t img_rec_flag;
extern uint8_t img_dma_rx_buf[IMG_DMA_BUF_LEN];
extern uint8_t img_data[21];            // 假设图像控制帧同样15字节，可改

void RS422_Image_Ctrl_Config(void);
void DMA_USART5_Init(void);
void USART5_NVIC_Config(void);

#endif
