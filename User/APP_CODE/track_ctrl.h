#ifndef __TRACK_CTRL_H
#define __TRACK_CTRL_H
#include "stdint.h"

#define INTEGRAL_LIMIT          1.0f        // 积分限幅 (rad/s)
#define MAX_VELOCITY            1.0f        // 最大速度 1 rad/s ≈ 57°/s
// 主控制循环 (典型频率: 500Hz ~ 1kHz)
typedef struct {
    // 传感器输入
    float target_error_x;       // 脱靶量X (来自光电传感器，单位：像素或弧度)
    float target_error_y;       // 脱靶量Y
    float gyro_omega_az;        // 陀螺仪 - 方位角速度 (rad/s)
    float gyro_omega_el;        // 陀螺仪 - 俯仰角速度 (rad/s)
    
    // 控制输出 (给驱动器)
    float cmd_velocity_az;      // 方位轴速度指令 (rad/s 或 rpm)
    float cmd_velocity_el;      // 俯仰轴速度指令
    
    // 控制参数
    float kp_pos_az;            // 位置环比例系数 - 方位
    float kp_pos_el;            // 位置环比例系数 - 俯仰
    float ki_pos_az;            // 位置环积分系数 - 方位
    float ki_pos_el;            // 位置环积分系数 - 俯仰
    
    // 前馈参数
    float ff_gyro_gain;         // 陀螺前馈增益 (用于扰动隔离)
    
} TrackingControl;

// 状态变量
typedef struct {
    float integral_error_az;    // 方位积分累加
    float integral_error_el;    // 俯仰积分累加
    float last_error_az;
    float last_error_el;
} TrackingState;


// ==================== 状态结构体 ====================
typedef struct {
    float integral;             // 积分累加值
    float last_error;           // 上次误差 (用于微分)
    float last_velocity_cmd;    // 上次速度指令 (用于加速度前馈)
    uint8_t initialized;
} TrackingState_Axis;
#endif
