#include "gyro_stab_loop.h"
#include <math.h>


//==================== 用户可配置 ====================
/**
 * @brief 积分死区 °
 * 编码器微小噪声、浮点残差小于该阈值时，不进行积分累加
 */
#define DRIFT_PI_INTEGRAL_DEAD_ZONE     0.02f
//====================================================

void DriftPI_Init(DriftPI_t *p_pi, float Kp, float Ki, float dt,
                  float int_out_max, float out_max)
{
    p_pi->Kp        = Kp;
    p_pi->Ki        = Ki;
    p_pi->dt        = dt;
    p_pi->int_out_max = int_out_max;
    p_pi->out_max   = out_max;
    DriftPI_Reset(p_pi);
}

float DriftPI_Calc(DriftPI_t *p_pi, float drift_err)
{
    float p_out = 0.0f;
#if DRIFT_PI_USE_P
    p_out = p_pi->Kp * drift_err;
#endif

    float integral_temp = p_pi->integral;

    /* 积分死区：误差大于阈值才累积积分 */
    if(fabsf(drift_err) > DRIFT_PI_INTEGRAL_DEAD_ZONE)
    {
        /* Ki接近0保护，防止除零 */
        if(fabsf(p_pi->Ki) > 1e-6f)
        {
            integral_temp = p_pi->integral + drift_err * p_pi->dt;
        }
    }

    /* 积分项限幅 */
    if(fabsf(p_pi->Ki) > 1e-6f)
    {
        float integral_max = p_pi->int_out_max / p_pi->Ki;
        integral_temp = fminf(fmaxf(integral_temp, -integral_max), integral_max);
    }

    float i_out_temp = p_pi->Ki * integral_temp;
    float out_unlimit = p_out + i_out_temp;

    /* 抗积分饱和：输出未饱和才更新积分存储 */
    if (fabsf(out_unlimit) < p_pi->out_max)
    {
        p_pi->integral = integral_temp;
    }

    float i_out = p_pi->Ki * p_pi->integral;
    p_pi->out = p_out + i_out;

    /* PI总输出限幅 */
    p_pi->out = fminf(fmaxf(p_pi->out, -p_pi->out_max), p_pi->out_max);
    return p_pi->out;
}

void DriftPI_Reset(DriftPI_t *p_pi)
{
    p_pi->integral = 0.0f;
    p_pi->out      = 0.0f;
}
