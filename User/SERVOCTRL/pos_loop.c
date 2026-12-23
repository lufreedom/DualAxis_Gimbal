#include "pos_loop.h"

/**
 * @brief      位置环PI初始化函数
 * @param[in]  hpid      PID控制器句柄指针
 * @param[in]  Kp        比例系数
 * @param[in]  Ki        积分系数，关闭I宏时传入值无效
 * @param[in]  Ts        控制周期，单位s，50Hz位置环传入0.04f
 * @param[in]  int_max   积分输出限幅幅值(°/s)，开启积分宏有效
 * @param[in]  out_min   PI输出下限（速度指令最小值 °/s）
 * @param[in]  out_max   PI输出上限（速度指令最大值 °/s）
 * @retval     无
 * @note       调用后自动执行PI内部状态清零
 */
void PID_Pos_Init(PID_PosHandle_t *hpid, float Kp, float Ki, float Ts,
                  float int_max, float out_min, float out_max)
{
    hpid->Kp = Kp;
#if PID_ENABLE_I
    hpid->Ki = Ki;
    hpid->Ts = Ts;
    hpid->integral_max = int_max;
#endif

    hpid->output_min = out_min;
    hpid->output_max = out_max;

    PID_Pos_Reset(hpid);
}

/*
 * 函数名：PID_Pos_Calc
 * 描述  ：位置环PI运算，输入角度(°)，输出速度指令(°/s)
 * 输入  ：hpid        PI控制器句柄指针
 *         ref         目标角度(°)
 *         fb          反馈角度(°)
 *         enable_wrap true=方位轴开启角度最短路径环绕；false=俯仰轴关闭环绕
 * 输出  ：PI输出速度指令，单位 °/s
 */
float PID_Pos_Calc(PID_PosHandle_t *hpid, float ref, float fb, bool enable_wrap)
{
    float p_term = 0.0f;
    float i_term = 0.0f;
    float output = 0.0f;

    //误差计算
    if(enable_wrap)
    {
        hpid->err = Angle_Wrap_Deg_180(ref - fb);
    }
    else
    {
        hpid->err = ref - fb;
    }

    p_term = hpid->Kp * hpid->err;

#if PID_ENABLE_I
    //先预计算I项
    i_term = hpid->Ki * hpid->integral;
    float temp_total = p_term + i_term;

    // P+I总和未饱和，才允许积分累加，抗积分饱和
    if((temp_total < hpid->output_max) && (temp_total > hpid->output_min))
    {
        hpid->integral += hpid->err * hpid->Ts;
    }

    //积分项限幅
    float i_temp = hpid->Ki * hpid->integral;
    if(i_temp >  hpid->integral_max) i_temp =  hpid->integral_max;
    if(i_temp < -hpid->integral_max) i_temp = -hpid->integral_max;
    i_term = i_temp;
#endif

    output = p_term + i_term;

    //总输出限幅
    if(output > hpid->output_max)
        output = hpid->output_max;
    if(output < hpid->output_min)
        output = hpid->output_min;

    return output;
}


void PID_Pos_Reset(PID_PosHandle_t *hpid)
{
    hpid->err = 0.0f;
#if PID_ENABLE_I
    hpid->integral = 0.0f;
#endif
}



