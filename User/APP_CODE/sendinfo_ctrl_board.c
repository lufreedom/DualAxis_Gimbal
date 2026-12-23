#include "sendinfo_ctrl_board.h"
#include "byte_order.h"
#include "check_data.h"
#include "uart5_rs422_image_ctrl.h"
extern UART_HandleTypeDef huart5;

ServoStatusPacket_t servostatusinfo;
SensorInfoPacket_t sensorinfo;
ServoDebugInfo_t servoinfo;

/**
 * @brief  发送伺服状态信息包
 * @param  无
 * @return  无
 */
void send_servostatuspacket()
{
    uint8_t send_buf[36] = {0};
	
    send_buf[0] = 0x55;
    send_buf[1] = 0xAA;
    send_buf[2] = 0x21;
    send_buf[3] = 0x00;
	// 自检1
    send_buf[4] = servostatusinfo.self_check1;
	// 状态自检
    send_buf[5] = servostatusinfo.status_self_check;
	// 伺服模式
    send_buf[6] = servostatusinfo.servo_mode; 
    
    // 方位瞄准线角度 (float 小端)
	float_to_u8s_le(servostatusinfo.azimuth_angle, &send_buf[7]);
    // 俯仰瞄准线角度
	float_to_u8s_le(servostatusinfo.pitch_angle, &send_buf[11]);
    // 方位速度
	float_to_u8s_le(servostatusinfo.azimuth_speed, &send_buf[15]);	
    // 俯仰速度
	float_to_u8s_le(servostatusinfo.pitch_speed, &send_buf[19]);	
    // 方位脱靶量
	int16_to_u8s_le(servostatusinfo.azimuth_offset, &send_buf[23]);
    // 俯仰脱靶量
	int16_to_u8s_le(servostatusinfo.pitch_offset, &send_buf[25]);	
    // 舱内温度
	float_to_u8s_le(servostatusinfo.cabin_temperature, &send_buf[27]);	
    // 舱内湿度
	float_to_u8s_le(servostatusinfo.cabin_humidity, &send_buf[31]);	
    
    // 校验和
    send_buf[35] = Calc_XOR_Checksum(send_buf, 35);
	HAL_UART_Transmit(&huart5, send_buf, 36, 1000);	
}


/**
 * @brief  发送传感器信息包
 * @param  无
 * @return  无
 */
void send_sensorpacket()
{
	uint8_t send_buf[15] = {0};
    // 帧头
    send_buf[0] = 0x55;
    send_buf[1] = 0xAA;
    send_buf[2] = 0x0C;      // 信息长度
    send_buf[3] = 0x01;      // 帧ID（传感器信息包）
    send_buf[4] = sensorinfo.sensor_type;  // 当前传感器
    
    // 水平视场值（×100，低位在前）
    uint16_t h_fov_scaled = (uint16_t)(sensorinfo.horizontal_fov * 100);
    u16_to_u8s_le(h_fov_scaled, &send_buf[5]);
    // 垂直视场值（×100，低位在前）
    uint16_t v_fov_scaled = (uint16_t)(sensorinfo.vertical_fov * 100);
	u16_to_u8s_le(v_fov_scaled, &send_buf[7]);
    // X偏差量（低位在前）
    int16_to_u8s_le(sensorinfo.x_offset, &send_buf[9]);
    // Y偏差量（低位在前）
	int16_to_u8s_le(sensorinfo.y_offset, &send_buf[11]);
    // 跟踪状态
    send_buf[13] = sensorinfo.track_status;
    
    // 校验和（前14个字节异或）
    send_buf[14] = Calc_XOR_Checksum(send_buf, 14);
}
/**
 * @brief  发送伺服调试信息包
 * @param  control_word 控制字类型
 * @return  无
 */
void send_servo_debugpacket(uint8_t control_word)
{
	uint8_t send_buf[16] = {0};
	send_buf[0] = 0x55;
	send_buf[1] = 0xAA;
	send_buf[2] = 0x0D;
	send_buf[3] = 0x02;
	send_buf[4] = control_word;
	switch(control_word)
	{
		case 0x15: //漂移信息
			float_to_u8s_le(servoinfo.azimuth_drift, &send_buf[5]);	
			float_to_u8s_le(servoinfo.pitch_drift, &send_buf[9]);	
			break;	
		case 0x25: //瞄准线偏移角信息
			float_to_u8s_le(servoinfo.azimuth_offset, &send_buf[5]);	
			float_to_u8s_le(servoinfo.pitch_offset, &send_buf[9]);
			break;
		case 0x53: //方位轴正交参数
			float_to_u8s_le(servoinfo.azimuth_param1, &send_buf[5]);	
			float_to_u8s_le(servoinfo.azimuth_param2, &send_buf[9]);
			break;
		case 0x54: //俯仰轴正交参数
			float_to_u8s_le(servoinfo.pitch_param1, &send_buf[5]);	
			float_to_u8s_le(servoinfo.pitch_param2, &send_buf[9]);			
			break;
		default:
			break;		
	}
	send_buf[13] = 0;
	send_buf[14] = 0;
	send_buf[15] = Calc_XOR_Checksum(send_buf,15);
}


