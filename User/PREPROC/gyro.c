/**
  ******************************************************************************
  * @file    gyro.c
  * @author  wulu
  * @brief   对陀螺的原始数据进行零偏校准和低通滤波  
  ******************************************************************************
  */
  
#include "gyro.h"
#include "math.h"
#include "usart1_rs232_debug.h"
// ==================== 陀螺仪零偏校准函数 ====================
/**
  * @brief  初始化陀螺仪零偏校准模块，上电校准
  * @param  陀螺校准结构体
  * @retval 无
  */
void GyroBiasCalib_Init(GyroBiasCalib_t* calib) 
{
    calib->bias.x_axis_dps = 0.0f;
    calib->bias.y_axis_dps = 0.0f;
    calib->bias.z_axis_dps = 0.0f;
    calib->is_calibrated = 0;
    calib->sample_count = 0;
    calib->sum.x_axis_dps = 0.0f;
    calib->sum.y_axis_dps = 0.0f;
    calib->sum.z_axis_dps = 0.0f;
}

/**
  * @brief  开始重新校准（清零状态）
  * @param  陀螺校准结构体
  * @retval 无
  */
void GyroBiasCalib_Start(GyroBiasCalib_t* calib) 
{
    calib->is_calibrated = 0;
    calib->sample_count = 0;
    calib->sum.x_axis_dps = 0.0f;
    calib->sum.y_axis_dps = 0.0f;
    calib->sum.z_axis_dps = 0.0f;
}

/**
  * @brief  添加一个陀螺仪采样值用于校准（需要在静止状态下多次调用）
  * @param  陀螺校准结构体
  * @param  陀螺原始值 dps
  * @retval 0:继续采样  1:校准完成  2:采样期间检测到运动，校准失败作废
  */
uint8_t GyroBiasCalib_AddSample(GyroBiasCalib_t* calib, GyroscopeAngularVelocity_t sample)
{
    if (calib->is_calibrated) {
        return 1;  // 已校准，无需再添加
    }

    // 【新增】采样过程中如果任意轴角速度过大，判定有运动，本次校准作废
    if(fabsf(sample.x_axis_dps) > GYRO_SAMPLE_MAX_DPS ||
       fabsf(sample.y_axis_dps) > GYRO_SAMPLE_MAX_DPS ||
       fabsf(sample.z_axis_dps) > GYRO_SAMPLE_MAX_DPS )
    {
        GyroBiasCalib_Start(calib);
        return 2;
    }

    // 累加各轴采样值
    calib->sum.x_axis_dps += sample.x_axis_dps;
    calib->sum.y_axis_dps += sample.y_axis_dps;
    calib->sum.z_axis_dps += sample.z_axis_dps;
    calib->sample_count++;

    // 采样足够数量后计算零偏值
    if (calib->sample_count >= GYRO_CALIB_SAMPLE_NUM) {
        calib->bias.x_axis_dps = calib->sum.x_axis_dps / calib->sample_count;
        calib->bias.y_axis_dps = calib->sum.y_axis_dps / calib->sample_count;
        calib->bias.z_axis_dps = calib->sum.z_axis_dps / calib->sample_count;
        calib->is_calibrated = 1;
        return 1;
    }
    return 0;
}


/**
  * @brief  获取真实角速度,扣除零偏
  * @param  陀螺校准结构体
  * @param  陀螺原始值
  * @retval 校准后的陀螺值
  */
GyroscopeAngularVelocity_t GyroBiasCalib_GetDebiased(GyroBiasCalib_t* calib, GyroscopeAngularVelocity_t raw) 
{
    GyroscopeAngularVelocity_t result;
    
    if (calib->is_calibrated) {
        result.x_axis_dps = raw.x_axis_dps - calib->bias.x_axis_dps;
        result.y_axis_dps = raw.y_axis_dps - calib->bias.y_axis_dps;
        result.z_axis_dps = raw.z_axis_dps - calib->bias.z_axis_dps;
    } else {
        // 未校准时直接返回原始值
        result.x_axis_dps = raw.x_axis_dps;
        result.y_axis_dps = raw.y_axis_dps;
        result.z_axis_dps = raw.z_axis_dps;
    }
    return result;
}



// ==================== 带低通滤波的零偏扣除 ====================

/**
  * @brief  初始化滤波器
  * @param  
  * @param  
  * @retval 无
  */

void GyroFilter_Init(GyroFilter_t* filter, float alpha) 
{
	// 限制 alpha 范围在 (0, 1]
    if (alpha <= 0.0f) {
		alpha = 0.1f;
	}
    if (alpha > 1.0f) {
		alpha = 1.0f;
	}
    filter->alpha = alpha;
    filter->filtered.x_axis_dps = 0.0f;
    filter->filtered.y_axis_dps = 0.0f;
    filter->filtered.z_axis_dps = 0.0f;
}

/**
  * @brief  一阶低通滤波
  * @param  
  * @param  
  * @retval 无
  */
GyroscopeAngularVelocity_t GyroFilter_Update(GyroFilter_t* filter, GyroscopeAngularVelocity_t input) 
{
    GyroscopeAngularVelocity_t output;
    
    output.x_axis_dps = filter->alpha * input.x_axis_dps + (1.0f - filter->alpha) * filter->filtered.x_axis_dps;
    output.y_axis_dps = filter->alpha * input.y_axis_dps + (1.0f - filter->alpha) * filter->filtered.y_axis_dps;
    output.z_axis_dps = filter->alpha * input.z_axis_dps + (1.0f - filter->alpha) * filter->filtered.z_axis_dps;
    
    filter->filtered = output;
    return output;
}


/**
  * @brief  对陀螺数据进行处理
  * @param  platform:陀螺平台句柄
  * @param  raw_gyro:原始角速度 dps
  * @param  is_platform_static: 1转台静止；0转台运动
  * @retval 无
  */
int ProcessGyroData(GyroPlatform_t* platform,GyroscopeAngularVelocity_t raw_gyro,uint8_t is_platform_static)
{
	// ========== 第一步：零偏校准（仅当转台静止时）==========
	if (is_platform_static && !platform->gyro_calib.is_calibrated) //满足转台静止状态和没有校准标志
	{
        uint8_t ret = GyroBiasCalib_AddSample(&platform->gyro_calib, raw_gyro);
        if(ret == 1)
        {
            // 校准完成，此时再初始化滤波器，只做一次！
            GyroFilter_Init(&platform->gyro_filter,LPF_ALPHA);
            printf("陀螺零偏校准完成！bias X:%.3f Y:%.3f Z:%.3f\r\n",
                    platform->gyro_calib.bias.x_axis_dps,
                    platform->gyro_calib.bias.y_axis_dps,
                    platform->gyro_calib.bias.z_axis_dps);
			return 1;
        }
        else if(ret == 2)
        {
            printf("陀螺校准采样期间检测运动，校准作废，等待重新静止\r\n");
        }
        // 校准未完成，不更新速度反馈
		return 0;
	}

    // ========== 第二步：扣除零偏 ==========
    GyroscopeAngularVelocity_t debiased = GyroBiasCalib_GetDebiased(&platform->gyro_calib, raw_gyro);

     // ========== 第三步：低通滤波（滤除高频噪声）==========
    GyroscopeAngularVelocity_t filtered = GyroFilter_Update(&platform->gyro_filter, debiased);

	// ========== 第四步：更新反馈值 ==========
	platform->x_rate_feedback = filtered.x_axis_dps;
	platform->y_rate_feedback = filtered.y_axis_dps;
	platform->z_rate_feedback = filtered.z_axis_dps;
}


