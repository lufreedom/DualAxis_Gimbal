/**
 * @file gyro_speed_loop.c
 */
#include "gyro_speed_loop.h"
#include <math.h>

/**
 * @brief 陀螺速度环PI初始化
 */
void GyroSpeedLoop_Init(GyroSpeedLoop_t *p_loop, float Kp, float Ki, float dt,
                        float int_out_max, float out_max)
{
    p_loop->Kp = Kp;
    p_loop->Ki = Ki;
    p_loop->dt = dt;
    p_loop->integral_out_max = int_out_max;
    p_loop->out_max = out_max;

    GyroSpeedLoop_Reset(p_loop);
}

/**
 * @brief 陀螺PI速度内环计算
 * @param p_loop: 轴实例指针
 * @param w_cmd : 期望惯性角速度，°/s
 * @param gyro_fb: 陀螺反馈角速度（已减掉bias零偏），°/s
 * @retval 输出驱动器扭矩百分比 [-100.0f , 100.0f]
 */
float GyroSpeedLoop_Calc(GyroSpeedLoop_t *p_loop, float w_cmd, float gyro_fb)
{
    float err;
    float p_out, i_out;
    float out_unlimit;

    // 速度误差 = 指令角速度 - 陀螺惯性反馈角速度
    err = w_cmd - gyro_fb;

    // P项输出：单位 %
    p_out = p_loop->Kp * err;

    // ---------------- 抗积分饱和：预估执行积分后的总输出，饱和则冻结积分 ----------------
    float integral_temp = p_loop->integral + err * p_loop->dt;
    float i_out_temp = p_loop->Ki * integral_temp;
    out_unlimit = p_out + i_out_temp;

    // 未饱和才更新积分；饱和冻结积分，避免积分堆积
    if ((out_unlimit < p_loop->out_max) && (out_unlimit > -p_loop->out_max))
    {
        p_loop->integral = integral_temp;
    }

    // 积分输出，单独限幅积分输出项，抑制积分爆炸
    i_out = p_loop->Ki * p_loop->integral;
    i_out = fminf(fmaxf(i_out, -p_loop->integral_out_max), p_loop->integral_out_max);

    // PI求和
    p_loop->out = p_out + i_out;

    // 最终输出严格钳位扭矩百分比
    p_loop->out = fminf(fmaxf(p_loop->out, -p_loop->out_max), p_loop->out_max);

    return p_loop->out;
}

/**
 * @brief 重置速度环积分与输出
 * @note 切模式、丢靶、待机时调用，清除积分饱和
 */
void GyroSpeedLoop_Reset(GyroSpeedLoop_t *p_loop)
{
    p_loop->integral = 0.0f;
    p_loop->out = 0.0f;
}
