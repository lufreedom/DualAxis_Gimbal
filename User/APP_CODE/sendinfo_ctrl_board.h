#ifndef __SENDINFO_CTRL_BOARD_H
#define __SENDINFO_CTRL_BOARD_H

#include "stdint.h"

//伺服状态信息包
typedef struct {
    uint8_t  self_check1;       // 自检1
    uint8_t  status_self_check; // 状态自检
    uint8_t  servo_mode;        // 伺服模式
    float    azimuth_angle;     // 方位瞄准线角度 (小端)
    float    pitch_angle;       // 俯仰瞄准线角度 (小端)
    float    azimuth_speed;     // 方位速度 (小端)
    float    pitch_speed;       // 俯仰速度 (小端)
    int16_t  azimuth_offset;    // 方位脱靶量 (小端)
    int16_t  pitch_offset;      // 俯仰脱靶量 (小端)
    float    cabin_temperature; // 舱内温度 (小端)
    float    cabin_humidity;    // 舱内湿度 (小端)
} ServoStatusPacket_t;

//传感器信息包
typedef struct {
    uint8_t  sensor_type;       // 0x00-可见光, 0x01-热像
    uint16_t horizontal_fov;    // 水平视场值*100 (小端)
    uint16_t vertical_fov;      // 垂直视场值*100 (小端)
    int16_t  x_offset;          // X偏差量 -960~960 (小端)
    int16_t  y_offset;          // Y偏差量 -540~540 (小端)
    uint8_t  track_status;      // 跟踪状态
} SensorInfoPacket_t;

//伺服调试包
typedef struct {
    int16_t azimuth_drift;   // 方位轴漂移信息
    int16_t pitch_drift;     // 俯仰轴漂移信息
    int16_t azimuth_offset;  // 方位轴瞄准线偏移角
    int16_t pitch_offset;    // 俯仰轴瞄准线偏移角
    int16_t azimuth_param1;  // 方位轴正交参数1
    int16_t azimuth_param2;  // 方位轴正交参数2
    int16_t pitch_param1;    // 俯仰轴正交参数1
    int16_t pitch_param2;    // 俯仰轴正交参数2
} ServoDebugInfo_t;



#endif
