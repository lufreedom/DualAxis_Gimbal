#include "recvinfo_ctrl_board.h"
#include "usart1_rs232_debug.h"
#include "uart_parse.h"
#include "param_flash.h"



CmdPacket_t    cmdpacket_info;    //控制命令结构体
SensorPacket_t sensorpacket_info; //跟踪字段结构体
uint8_t work_track_flag = 0;      //跟踪数据接收标志


ScanMode_e          scan_mode; //扫描模式
System_Mode_e       ctrl_word; //控制字
System_Workmode_e   workmode;  //工作模式
Cmd_Ord_t           In_Ord_t;  //工作模式参数

extern DriveReportData_t azimuth_data;
extern DriveReportData_t pitch_data;

/**
 * @brief 解析模式控制字段
 * @param  无
 * @return  无
 */
void parse_mode_packet(uint8_t* rec_buf, uint16_t len)
{
	ctrl_word = rec_buf[4];  //控制字
	scan_mode = rec_buf[5];  //扫描方式
	
	cmdpacket_info.param1 = (float)((int16_t)((rec_buf[7] << 8) | rec_buf[6])*0.01);  
	cmdpacket_info.param2 = (float)((int16_t)((rec_buf[9] << 8) | rec_buf[8])*0.01);  
	cmdpacket_info.param3 = (float)((int16_t)((rec_buf[11] << 8) | rec_buf[10])*0.01);      
    cmdpacket_info.param4 = (float)((int16_t)((rec_buf[13] << 8) | rec_buf[12])*0.01);
	//printf("%x  %x   %f   %f  %f\r\n",ctrl_word,scan_mode,cmdpacket_info.param1,cmdpacket_info.param2,cmdpacket_info.param3);
	//接收到图像板的指令处理
	switch(ctrl_word) 
	{
		case SYS_MODE_SERVO_OFF: //关伺服
			workmode = WORKMODE_TORQUE;
			In_Ord_t.tar_az_torque = 0;
		    In_Ord_t.tar_el_torque = 0;
			break;
		case SYS_MODE_SERVO_ON:  // 开伺服
			workmode = WORKMODE_POS;
			In_Ord_t.tar_az_pos = azimuth_data.pos;
			In_Ord_t.tar_el_pos = pitch_data.pos;
			break;	
		case SYS_MODE_MANUAL:   //手动
			workmode = WORKMODE_SPEED;
			In_Ord_t.tar_az_v = cmdpacket_info.param1; //单位：°/s
			In_Ord_t.tar_el_v = cmdpacket_info.param2; //单位：°/s
			break;		
		case SYS_MODE_FOLLOW:  // 随动模式
			workmode = WORKMODE_POS;
			In_Ord_t.tar_az_pos = cmdpacket_info.param1;
			In_Ord_t.tar_el_pos = cmdpacket_info.param2;
			break;	
		case SYS_MODE_CENTER:  // 归中模式 零位值
			workmode = WORKMODE_POS;
			In_Ord_t.tar_az_pos = 0;
		    In_Ord_t.tar_el_pos = 0;
			break;	
		case SYS_MODE_SCAN:  // 扫描模式

			break;	
		case SYS_MODE_TRACK:  // 跟踪模式
			workmode = WORKMODE_TRACK;	
		    break;	
		default:
			// 未知帧ID，错误处理
			break;
	}
}

/**
 * @brief 解析传感器信息指令包
 * @param  无
 * @return  无
 */
void parse_sensor_packet(uint8_t* rec_buf, uint16_t len)
{
	if(workmode == WORKMODE_TRACK)
	{
		work_track_flag = 1;
		sensorpacket_info.sensorType = rec_buf[4];
		sensorpacket_info.horizontal_fov = (int16_t)(((rec_buf[6] << 8) | rec_buf[5])*0.01);  // 水平视场值
		sensorpacket_info.vertical_fov = (int16_t)(((rec_buf[8] << 8) | rec_buf[7])*0.01); // 垂直视场值
		sensorpacket_info.x_offset = (int16_t)(((rec_buf[10] << 8) | rec_buf[9])*0.01);  // X偏差量
		sensorpacket_info.y_offset = (int16_t)(((rec_buf[12] << 8) | rec_buf[11])*0.01); // Y偏差量
		sensorpacket_info.track_status = rec_buf[13]; // 跟踪状态  
	}
}


//视场除2 新定义
void track_process(void)
{
	float K_px2deg_az = 0;
	float K_px2deg_el = 0;
	float az_angle_err = 0;
	float el_angle_err = 0;
	
	if((sensorpacket_info.sensorType==0) || (sensorpacket_info.sensorType == 2))  //0可见光 1热像 2光谱
	{
		K_px2deg_az = sensorpacket_info.horizontal_fov / 2688.0f;
	    K_px2deg_el = sensorpacket_info.vertical_fov / 1520.0f;
	}
	else if(sensorpacket_info.sensorType == 1) //0可见光 1热像 2光谱
	{
		K_px2deg_az = sensorpacket_info.horizontal_fov / 640.0f;
	    K_px2deg_el = sensorpacket_info.vertical_fov / 512.0f;		
	}
	else{}
	az_angle_err = sensorpacket_info.x_offset * K_px2deg_az;
	el_angle_err = sensorpacket_info.y_offset * K_px2deg_el;
	//目标位置 = 当前平台位置 + 脱靶角度偏差
	In_Ord_t.tar_az_pos = azimuth_data.pos + az_angle_err;
	In_Ord_t.tar_el_pos = pitch_data.pos + el_angle_err;
}


/**
 * @brief 解析伺服调试指令包
 * @param  无
 * @return  无
 */
void parse_servo_debug_packet(uint8_t* rec_buf, uint16_t len)
{
	float value;
    switch(rec_buf[4])
	{
		case 0x23:
			memcpy(&value,&rec_buf[5],4);
			Write_Flash_Float(AZ_ZERO_ADDR,value);
		break;
		case 0x24:
			memcpy(&value,&rec_buf[5],4);
			Write_Flash_Float(EL_ZERO_ADDR,value);
		break;
		case 0x25:
			send_servo_debugpacket(0x25);
		break;
		case 0x26:
			
		break;
		default:
			break;
	}
}


