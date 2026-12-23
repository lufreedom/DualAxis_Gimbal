#ifndef __POS_LOOP_H
#define __POS_LOOP_H
      
#include "stdint.h"
#include "stdbool.h"
#include "math.h"
#include "angle_math.h"

//==================== PID功能宏开关 ====================
#define PID_ENABLE_I       0    // 1开启积分 0关闭积分

// 位置环PI结构体
typedef struct
{
    float Kp;
#if PID_ENABLE_I
    float Ki;
    float Ts;               // 位置环采样周期，单位 s，50Hz填0.04f
    float integral;
    float integral_max;     // 积分输出限幅 °/s
#endif
    float err;
    //float err_last; //未使用直接注释删除
    float output_min;
    float output_max;
} PID_PosHandle_t;

void  PID_Pos_Init(PID_PosHandle_t *hpid, float Kp, float Ki, float Ts, float int_max, float out_min, float out_max);
float PID_Pos_Calc(PID_PosHandle_t *hpid, float ref, float fb, bool enable_wrap);
void  PID_Pos_Reset(PID_PosHandle_t *hpid);

#endif
