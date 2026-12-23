#include "angle_math.h"
#include "math.h"

/*
 * 函数名：Angle_Wrap_Deg_180
 * 描述  ：角度环绕运算，将角度约束到[-180.0f, 180.0f]，方位轴最短路径转动
 * 输入  ：angle      原始角度(°)
 * 输出  ：处理后环绕角度(°)
 */
float Angle_Wrap_Deg_180(float angle)
{
    if(angle > 180.0f)
        angle -= 360.0f;
    if(angle < -180.0f)
        angle += 360.0f;
    return angle;
}

/**
 * @brief 设置编码器零位
 * @param raw_val 当前编码器读数(0~360),把这个位置设置成0
 * @return encoder_zero 编码器对应零位值
 */
float Encoder_SetZero(float raw_val)
{
	float encoder_zero = 0;
    // 限制到0~360
    if(raw_val < 0.0f)      raw_val += 360.0f;
    if(raw_val >= 360.0f)   raw_val -= 360.0f;
    encoder_zero = raw_val;
	return encoder_zero;
}

/**
 * @brief 获取相对于0的角度 [-180, 180]
 * @param raw_val 编码器原始角度 0~360
 * @param encoder_zero 编码器零位
 * @return 相对角度 [-180, 180]
 */
float Encoder_GetRelativeAngle(float raw_val, float encoder_zero)
{
    float delta;

    if(raw_val < 0.0f)      raw_val += 360.0f;
    if(raw_val >= 360.0f)   raw_val -= 360.0f;

    delta = raw_val - encoder_zero;

	if(delta > 180.0f)
	{
		delta -= 360.0f;
	}
    else if(delta < -180.0f)
    {
        delta += 360.0f;
    }
    return delta;
}


