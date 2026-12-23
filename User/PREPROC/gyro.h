#ifndef __GYRO_H
#define __GYRO_H
#include "stdint.h"

#define LPF_ALPHA  0.48
// 校准配置宏
#define GYRO_CALIB_SAMPLE_NUM        1000U      // 2kHz →800帧=400ms
#define GYRO_SAMPLE_MAX_DPS          0.2f      // 采样过程中任意轴超过该值，本次校准作废


// 定义陀螺结构体
typedef struct {
    float x_axis_dps;   // X轴角速度 (度/秒)
    float y_axis_dps;   // Y轴角速度 (度/秒)
    float z_axis_dps;   // Z轴角速度 (度/秒)
	float temp;        // 内部温度
	uint8_t frame_cnt;// 帧计数，丢帧检测
} GyroscopeAngularVelocity_t;

//\(\alpha = \frac{2\pi f_c T_s}{1+2\pi f_c T_s}\)
// 陀螺仪零偏校准结构体
typedef struct {
    GyroscopeAngularVelocity_t bias;        // 零偏值
    uint8_t is_calibrated;                  // 校准完成标志
    uint32_t sample_count;                  // 采样数量
    GyroscopeAngularVelocity_t sum;         // 累加和
} GyroBiasCalib_t;

// 陀螺仪滤波器结构体
typedef struct {
    GyroscopeAngularVelocity_t filtered;  // 滤波后的值
    float alpha;                          // 滤波系数 (0~1)
} GyroFilter_t;

// 陀螺仪数据处理状态机
typedef enum {
    GYRO_STATE_IDLE,           // 空闲
    GYRO_STATE_CALIBRATING,    // 校准中（转台静止）
    GYRO_STATE_NORMAL          // 正常工作
} GyroState_t;


// 转台结构体
typedef struct {
    GyroBiasCalib_t gyro_calib;    // 结构体成员
    GyroFilter_t gyro_filter;     // 结构体成员
    float x_rate_feedback;
    float y_rate_feedback;
    float z_rate_feedback;	
} GyroPlatform_t;

void GyroBiasCalib_Init(GyroBiasCalib_t* calib);
void GyroBiasCalib_Start(GyroBiasCalib_t* calib) ;
uint8_t GyroBiasCalib_AddSample(GyroBiasCalib_t* calib, GyroscopeAngularVelocity_t sample);
GyroscopeAngularVelocity_t GyroBiasCalib_GetDebiased(GyroBiasCalib_t* calib, GyroscopeAngularVelocity_t raw);
void GyroFilter_Init(GyroFilter_t* filter, float alpha);
GyroscopeAngularVelocity_t GyroFilter_Update(GyroFilter_t* filter, GyroscopeAngularVelocity_t input);
int ProcessGyroData(GyroPlatform_t* platform,GyroscopeAngularVelocity_t raw_gyro,uint8_t is_platform_static);

#endif
