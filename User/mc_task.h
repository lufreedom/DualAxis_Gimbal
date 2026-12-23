#ifndef __MC_TASK_H
#define __MC_TASK_H

#include "stm32f4xx_hal.h"
#include "gyro.h"
#include "uart4_rs422_gyro.h"
#include "usart2_rs422_pitch_drive.h"
#include "usart3_rs422_azimuth_drive.h"
#include "usart1_rs232_debug.h"
#include "uart_parse.h"
#include "pos_loop.h"
#include "tim.h"
#include "gyro_speed_loop.h"


#define  EL_ANGLE_MAX  90
#define  EL_ANGLE_MIN  -10

void hardware_init(void);
void software_init(void);
void tic_tim_refresh(int *base_time, TIM_CLK *TIM_CLK);
void tic_tim_reset(TIM_CLK *TIM_CLK);
void mc_tast(void);

#endif
