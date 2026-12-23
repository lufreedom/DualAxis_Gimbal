#include "uart_parse.h"
#include "check_data.h"
#include "byte_order.h"
#include "mc_task.h"
#include "gyro.h"
#include "usart1_rs232_debug.h"
#include "uart4_rs422_gyro.h"
#include "uart5_rs422_image_ctrl.h"
#include "usart2_rs422_pitch_drive.h"
#include "usart3_rs422_azimuth_drive.h"
#include "recvinfo_ctrl_board.h"
#include "param_flash.h"



//接收完成标志
extern uint8_t pitch_rec_flag;
extern uint8_t azimuth_rec_flag;
extern uint8_t gyro_rec_flag;
extern uint8_t debug_rec_flag;
extern uint8_t img_rec_flag;

//接收数据buf
extern uint8_t gyro_data[15];
extern uint8_t azimuth_drive_data[12];
extern uint8_t pitch_drive_data[12];
extern uint8_t debug_uart_rx_data[9];
extern uint8_t img_data[21];
//接收原始陀螺数据
GyroscopeAngularVelocity_t  GyroRawData;
DriveReportData_t pitch_data;
DriveReportData_t azimuth_data;

float az_encoder = 0;
float el_encoder = 0;
extern Flash_prarm_t flash_param;
/*
 * 函数名：Get_Azimuth_Data
 * 描述  ：解析方位轴的信息
 * 输入  ：无
 * 输出  ：无
 */
void Get_Azimuth_Data(void)
{
	if(azimuth_rec_flag == 1)
	{
		azimuth_rec_flag = 0;
		azimuth_data.amp_a = (float)azimuth_drive_data[9] * 0.1f;
		az_encoder = (float)((int32_t)((azimuth_drive_data[3] << 24) | (azimuth_drive_data[4] << 16) 
										| (azimuth_drive_data[5] << 8) | azimuth_drive_data[6]))*360.0/8388608.0;
		azimuth_data.pos = Encoder_GetRelativeAngle(az_encoder,flash_param.az_encoder_zero);
		azimuth_data.spd_rpm = (float)( (int16_t)( ((uint16_t)pitch_drive_data[7] << 8) | pitch_drive_data[8] ) ) * 0.01f;
		azimuth_data.err_code = azimuth_drive_data[10];
		azimuth_data.sts.raw =  azimuth_drive_data[2];
		//printf("azimuth: amp = %f pos = %d rpm = %f err_code = %x\r\n",azimuth_data.amp_a,azimuth_data.pos_cnt,azimuth_data.spd_rpm,azimuth_data.err_code);
	}		
}

/*
 * 函数名：Get_Pitch_Data
 * 描述  ：解析俯仰轴的信息
 * 输入  ：无
 * 输出  ：无
 */
void Get_Pitch_Data(void)
{
	if(pitch_rec_flag == 1)
	{
		pitch_rec_flag = 0;
		pitch_data.amp_a = (float)pitch_drive_data[9] * 0.1f;
		el_encoder = (float)((int32_t)((pitch_drive_data[3] << 24) | (pitch_drive_data[4] << 16)
                                   | (pitch_drive_data[5] << 8) | pitch_drive_data[6]))*360.0/8388608.0;
		pitch_data.pos = Encoder_GetRelativeAngle(el_encoder,flash_param.el_encoder_zero);        
		pitch_data.spd_rpm = (float)( (int16_t)(((uint16_t)pitch_drive_data[7] << 8) | pitch_drive_data[8] ) ) * 0.01f;
		pitch_data.err_code = pitch_drive_data[10];
		pitch_data.sts.raw =  pitch_drive_data[2];
		//printf("pitch: amp = %f pos = %d rpm = %f err_code = %x\r\n",pitch_data.amp_a,pitch_data.pos_cnt,pitch_data.spd_rpm,pitch_data.err_code);
	}			
}


void Get_Gyro_Data(void)
{
	if(gyro_rec_flag == 1)
	{
		gyro_rec_flag = 0;
		GyroRawData.x_axis_dps = (float)((int32_t)((gyro_data[2] << 24) | (gyro_data[3] << 16) | (gyro_data[4] << 8)) >> 8) * GYRO_SCALE_FACTOR;   // X轴角速度 (度/秒)
		GyroRawData.y_axis_dps = (float)((int32_t)((gyro_data[5] << 24) | (gyro_data[6] << 16) | (gyro_data[7] << 8)) >> 8) * GYRO_SCALE_FACTOR;   // Y轴角速度 (度/秒)
		GyroRawData.z_axis_dps = (float)((int32_t)((gyro_data[8] << 24) | (gyro_data[9] << 16) | (gyro_data[10] << 8)) >> 8) * GYRO_SCALE_FACTOR;   // Z轴角速度 (度/秒)
		GyroRawData.temp = TEMP_OFFSET + (float)((int16_t)((gyro_data[11] << 8) | gyro_data[12])) * TEMP_SCALE_FACTOR;        // 内部温度
		GyroRawData.frame_cnt = gyro_data[13];// 帧计数，丢帧检测
		//printf("%f %f %f %f %d\r\n",GyroRawData.x_axis_dps,GyroRawData.y_axis_dps,GyroRawData.z_axis_dps,GyroRawData.temp,GyroRawData.frame_cnt);		
	}
}

void Get_Debug_Data(void)
{
	float az=0;
	float el=0;
	uint8_t mode=0;
	if(debug_rec_flag == 1)
	{
		
		debug_rec_flag = 0;
		mode = debug_uart_rx_data[3];
		az = (float)((int16_t)(debug_uart_rx_data[4] | (debug_uart_rx_data[5]<<8))*0.01);
	    el = (float)((int16_t)(debug_uart_rx_data[6] | (debug_uart_rx_data[7]<<8))*0.01); 
		if(mode == 0x01) //使用驱动器位置环
		{
			printf("az =%f  el = %f\r\n",az,el);
			//发送方位驱动器指令
//			Send_AZ_PL_Driver_Info(az);
//			//发送俯仰驱动器指令
//			Send_EL_PL_Driver_Info(el);		
		}
		else if(mode == 0x02) //伺服板位置环+驱动器速度环
		{
//			target_az = az;
//			target_el = el;
//			work_mode = MODE_POINT_LOCK;
		}
		else if(mode == 0x03)
		{
//			work_mode = MODE_GYRO_STAB;
			//锁存当前机械角作为自稳期望角度
//			target_az = azimuth_data.pos;
//			target_el = pitch_data.pos;

		}
		else{}
	}          
}

void Get_Image_Data(void)
{
	if(img_rec_flag == 1)
	{
		img_rec_flag = 0;
		parse_mode_packet(img_data,19);
	}
	else if(img_rec_flag == 2)
	{
		img_rec_flag = 0;
		parse_sensor_packet(img_data,13);
	}
	else if(img_rec_flag ==3)
	{
		img_rec_flag = 0;
		parse_servo_debug_packet(img_data,10);
	}
	else{}
}


void send_debug_info()
{
//	driver_data[0] = 0x55;
//	driver_data[1] = 0xAA;
//	driver_data[2] = 0x12;
//	driver_data[17] = Calc_Sum8(driver_data,17);
//	HAL_UART_Transmit(&huart1,driver_data,18,10);		
	//跟踪回路
}
