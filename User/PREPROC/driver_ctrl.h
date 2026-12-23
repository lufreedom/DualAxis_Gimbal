#ifndef __DRIVER_CTRL_H
#define __DRIVER_CTRL_H

#include "stm32f4xx_hal.h"

/*******************电机控制指令*********************/
void Send_AZ_PL_Driver_Info(float pos);
void Send_AZ_VL_Driver_Info(float rpm);
void Send_AZ_CL_Driver_Info(float torque);
void Send_EL_PL_Driver_Info(float pos);
void Send_EL_VL_Driver_Info(float rpm);
void Send_EL_CL_Driver_Info(float torque);

#endif
