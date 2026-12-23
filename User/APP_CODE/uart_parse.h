#ifndef __UART_PARSE_H
#define __UART_PARSE_H

#include "stm32f4xx_hal.h"
typedef union
{
    uint8_t raw; // 原始单字节状态字
    // 位域定义，严格匹配协议BIT0~BIT3
    struct
    {
        uint8_t ERROR     : 1; // BIT0：故障标志 1故障，0正常
        uint8_t SRV_ON    : 1; // BIT1：伺服使能 1开启
        uint8_t MODE_L    : 1; // BIT2：模式低位
        uint8_t MODE_H    : 1; // BIT3：模式高位
        uint8_t RESERVED  : 4; // BIT4~BIT7 预留
    } bit;
} DriveStsUnion_t;

// 驱动器上报帧解析结构体（带俯仰轴标志）
typedef struct
{
    DriveStsUnion_t sts;
    float pos;            // 电机位置°
    float spd_rpm;               // 真实转速 RPM = raw * 0.01
    float amp_a;                  // 真实电流 A = raw * 0.1
    uint8_t err_code;            // 故障码
} DriveReportData_t;


/*******************串口数据解析*********************/
void Get_Azimuth_Data(void);
void Get_Pitch_Data(void);
void Get_Gyro_Data(void);
void Get_Debug_Data(void);
void Get_Image_Data(void);
#endif
