#ifndef __RECVINFO_CTRL_BOARD_H
#define __RECVINFO_CTRL_BOARD_H

#include "stm32f4xx_hal.h"

typedef enum {
    FRAME_ID_MODE_CONTROL = 0x00,   // 模式控制指令包
    FRAME_ID_SENSOR_INFO  = 0x01,   // 传感器信息指令包
    FRAME_ID_SERVO_DEBUG   = 0x02    // 伺服调试指令包
} FrameId_t;


/* ==================== 控制字定义 ==================== */
typedef enum {
    SYS_MODE_SERVO_OFF      = 0x00,     // 关伺服
    SYS_MODE_SERVO_ON       = 0xAA,     // 开伺服
    SYS_MODE_MANUAL         = 0x01,     // 手动模式
    SYS_MODE_PRESET         = 0x02,     // 收藏模式
    SYS_MODE_FOLLOW         = 0x03,     // 随动模式
    SYS_MODE_CENTER         = 0x04,     // 归中模式
    SYS_MODE_SCAN           = 0x05,     // 扫描模式
    SYS_MODE_TRACK          = 0x06,     // 跟踪模式
    SYS_MODE_ATT_CTRL       = 0x07,     // 姿态模式
    SYS_MODE_CTRL_NULL      = 0xFF      // 空指令
} System_Mode_e;



typedef enum {
	WORKMODE_POS        = 0x1,
	WORKMODE_SPEED      = 0x2,
	WORKMODE_TORQUE     = 0x3,
	WORKMODE_TRACK      = 0x4
}System_Workmode_e;


/* ==================== 扫描方式定义 ==================== */
typedef enum {
    // 方位扇扫
    SCAN_AZ_SECTOR_MANUAL_EL      = 0x01,  // 方位扇扫，俯仰手动
    SCAN_AZ_SECTOR_SLAVE_EL       = 0x11,  // 方位扇扫，俯仰随动
    // 方位周扫
    SCAN_AZ_CW_MANUAL_EL          = 0x02,  // 方位正向周扫，俯仰手动
    SCAN_AZ_CW_SLAVE_EL           = 0x12,  // 方位正向周扫，俯仰随动
    SCAN_AZ_CCW_MANUAL_EL         = 0x03,  // 方位反向周扫，俯仰手动
    SCAN_AZ_CCW_SLAVE_EL          = 0x13,  // 方位反向周扫，俯仰随动
    
    // 俯仰扇扫
    SCAN_EL_SECTOR_MANUAL_AZ      = 0x04,  // 俯仰扇扫，方位手动
    SCAN_EL_SECTOR_SLAVE_AZ       = 0x14,  // 俯仰扇扫，方位随动
} ScanMode_e;


typedef struct {
    float     tar_az_pos;       // 位置环方位输入
    float     tar_el_pos;       // 位置环俯仰输入
    float     tar_az_v;         // 速度环方位输入
    float     tar_el_v;         // 速度环俯仰输入
	float     tar_az_torque;    // 电流环方位输入 
    float     tar_el_torque;    // 电流环俯仰输入
} Cmd_Ord_t;


/* ==================== 指令包结构体 ==================== */
typedef struct {
    float     param1;           // 参数1  
    float     param2;           // 参数2   
    float     param3;           // 参数3  
    float     param4;           // 参数4 
	float     param5;           // 参数5  
    float     param6;           // 参数6
} CmdPacket_t;

typedef struct {
    uint8_t  frame_id;
	uint8_t  sensorType;      // 0可见光 1热像 2光谱
    uint16_t horizontal_fov;  // 水平视场 °
    uint16_t vertical_fov;    // 垂直视场 °
    int16_t  x_offset;        // X偏差量 -960~960 (小端)
    int16_t  y_offset;        // Y偏差量 -540~540 (小端)
    uint8_t  track_status;    // 0正常,1记忆,2丢失
} SensorPacket_t;

void parse_mode_packet(uint8_t* rec_buf, uint16_t len);
void parse_sensor_packet(uint8_t* rec_buf, uint16_t len);
void track_process(void);
void parse_servo_debug_packet(uint8_t* rec_buf, uint16_t len);
#endif
