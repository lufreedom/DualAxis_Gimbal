#ifndef __CAN_H
#define __CAN_H

#include "stm32f4xx_hal.h"

extern CAN_HandleTypeDef hcan1;

void MX_CAN1_Init(void);
/**
 * @brief 发送标准ID CAN数据帧
 * @param std_id 标准11位ID
 * @param data 发送数据缓冲区
 * @param len 数据长度 0~8
 * @retval HAL状态
 */
HAL_StatusTypeDef CAN_SendStdFrame(uint32_t std_id, uint8_t *data, uint8_t len);

#endif
