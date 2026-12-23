#ifndef __GYRO_STAB_LOOP_H
#define __GYRO_STAB_LOOP_H
      
#include "math.h"
#include <stdint.h>


/* 0：纯I漂移补偿(推荐)；1：启用P+I */
#define DRIFT_PI_USE_P      1U

typedef struct
{
    float Kp;
    float Ki;
    float dt;
    float int_out_max;      /* 积分输出限幅 °/s */
    float out_max;          /* PI总输出限幅 °/s */

    float integral;
    float out;
} DriftPI_t;

/**
 * @brief 漂移补偿PI初始化（陀螺自稳慢环-速度型）
 * @param p_pi 实例指针
 * @param Kp 比例系数；纯I模式填0
 * @param Ki 积分系数，典型0.005f~0.02f
 * @param dt 控制周期 s
 * @param int_out_max 积分输出限幅 °/s
 * @param out_max PI总输出限幅 °/s
 */
void DriftPI_Init(DriftPI_t *p_pi, float Kp, float Ki, float dt,
                  float int_out_max, float out_max);

/**
 * @brief 漂移补偿PI计算，仅自稳模式调用
 * @param p_pi 实例指针
 * @param drift_err 机械角度偏差：当前编码器角 - 锁存基准角 [°]
 * @retval vel_drift 补偿角速度 [°/s]，叠加给陀螺速度内环期望
 * @note 本环只消除陀螺慢漂移；基座摇摆扰动由陀螺速度内环承担
 */
float DriftPI_Calc(DriftPI_t *p_pi, float drift_err);

/**
 * @brief 重置漂移PI积分输出，模式切换必须调用
 * @note 不修改Kp/Ki等参数
 */
void DriftPI_Reset(DriftPI_t *p_pi);



#endif
