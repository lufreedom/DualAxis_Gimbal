/**
 * @file gyro_speed_loop.h
 * @brief 陀螺速度内环PI控制器，输出驱动器扭矩百分比 -100~100%
 */
#ifndef __GYRO_SPEED_LOOP_H
#define __GYRO_SPEED_LOOP_H

typedef struct
{
    float Kp;               // P增益，单位 %/(°/s)
    float Ki;               // I增益，单位 %/°
    float dt;               // 控制周期，单位 s

    float integral;         // 积分状态，单位 °
    float integral_out_max; // 积分输出单独限幅(%)，建议小于out_max，例80.0f
    float out_max;          // PI总输出限幅(%)，驱动器扭矩范围，设置100.0f

    float out;              // PI输出结果，扭矩百分比 [-out_max , out_max]
} GyroSpeedLoop_t;

/**
 * @brief 陀螺速度环PI初始化
 * @param p_loop    控制器实例指针
 * @param Kp        P增益
 * @param Ki        I增益
 * @param dt        控制周期(s)
 * @param int_out_max 积分输出限幅(%)
 * @param out_max   总输出限幅(%)，驱动器扭矩最大100.0f
 */
void GyroSpeedLoop_Init(GyroSpeedLoop_t *p_loop, float Kp, float Ki, float dt,
                        float int_out_max, float out_max);

/**
 * @brief 陀螺PI速度内环计算
 * @param p_loop: 轴实例指针
 * @param w_cmd : 期望惯性角速度，°/s
 * @param gyro_fb: 陀螺反馈角速度（已减掉bias零偏），°/s
 * @retval 输出驱动器扭矩百分比 [-out_max , out_max]
 */
float GyroSpeedLoop_Calc(GyroSpeedLoop_t *p_loop, float w_cmd, float gyro_fb);

/**
 * @brief 重置速度环积分与输出
 * @note 切模式、丢靶、待机、使能断开时调用，清除积分饱和
 */
void GyroSpeedLoop_Reset(GyroSpeedLoop_t *p_loop);

#endif
