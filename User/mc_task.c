/**
  ******************************************************************************
  * @file    mc_task.c
  * @author  wulu
  * @version V1.0
  * @date    2026-06-15
  * @brief   主任务文件
  ******************************************************************************
  */
#include "mc_task.h"
#include "uart5_rs422_image_ctrl.h"
#include "driver_ctrl.h"
#include "led.h"
#include "recvinfo_ctrl_board.h"
#include "sendinfo_ctrl_board.h"

//定时器相关
extern int sclk_flag;
extern 	TIM_CLK  T_CLK;


// PID实例定义
PID_PosHandle_t Az_Pos_Pid;    // 编码器方位位置环
PID_PosHandle_t El_Pos_Pid;    // 编码器俯仰位置环

PID_PosHandle_t Az_Track_Pid;    // 跟踪脱靶量方位位置环
PID_PosHandle_t El_Track_Pid;    // 跟踪脱靶量俯仰位置环

GyroSpeedLoop_t  Gyro_Az_Pid;    //陀螺方位速度环
GyroSpeedLoop_t  Gyro_El_Pid;    //陀螺俯仰速度环


extern GyroscopeAngularVelocity_t  GyroRawData;
extern DriveReportData_t pitch_data;
extern DriveReportData_t azimuth_data;

//陀螺结构体
GyroPlatform_t gyro_platform;


extern System_Mode_e ctrl_word;
extern CmdPacket_t cmdpacket_info;
extern Cmd_Ord_t In_Ord_t;
extern System_Workmode_e  workmode;
extern uint8_t work_track_flag;


//主任务  
void mc_tast(void)
{
	tic_tim_refresh(&sclk_flag,&T_CLK);//时钟更新
	Get_Debug_Data(); 	
    Get_Image_Data();	

	if(T_CLK.tim_500us)  //速度环控制频率2KHZ
	{   
		Get_Gyro_Data(); //陀螺原始数据  
	    ProcessGyroData(&gyro_platform, GyroRawData, 1); //处理后的陀螺数据
		if(workmode != WORKMODE_TORQUE)
		{
			In_Ord_t.tar_az_torque = GyroSpeedLoop_Calc(&Gyro_Az_Pid, -In_Ord_t.tar_az_v, gyro_platform.z_rate_feedback);
			In_Ord_t.tar_el_torque = GyroSpeedLoop_Calc(&Gyro_El_Pid,  In_Ord_t.tar_el_v, gyro_platform.y_rate_feedback);
		}
		Send_AZ_CL_Driver_Info(-In_Ord_t.tar_az_torque);
		Send_EL_CL_Driver_Info(In_Ord_t.tar_el_torque);				
	}	
	if(T_CLK.tim_1ms)  
	{
		Get_Azimuth_Data(); //驱动器数据 
	    Get_Pitch_Data(); //驱动器数据 
	}
	if(T_CLK.tim_20ms)   //位置环控制频率50HZ
	{
		if(workmode == WORKMODE_POS)
		{
			In_Ord_t.tar_az_v = PID_Pos_Calc(&Az_Pos_Pid, In_Ord_t.tar_az_pos, azimuth_data.pos, true);
			In_Ord_t.tar_el_v = PID_Pos_Calc(&El_Pos_Pid, In_Ord_t.tar_el_pos, pitch_data.pos, false);
		}
	}
    if((workmode==WORKMODE_TRACK) && (work_track_flag==1)) //跟踪模式逻辑且接收到脱靶量数据,一般情况相机给的也是固定周期
	{
		work_track_flag = 0;
		track_process();
		In_Ord_t.tar_az_v = PID_Pos_Calc(&Az_Track_Pid, In_Ord_t.tar_az_pos, azimuth_data.pos, true);
		In_Ord_t.tar_el_v = PID_Pos_Calc(&El_Track_Pid, In_Ord_t.tar_el_pos, pitch_data.pos, false);		
	}
	
	if(T_CLK.tim_500ms)
	{
		LED1_TOGGLE();
		//send_debug_info();
	}			
	tic_tim_reset(&T_CLK);//时钟复位
}


 /**
  * @brief  硬件外设初始化
  * @param  无
  * @retval 无
  */ 
void hardware_init(void)
{
	RS232_Debug_Config();
	RS422_Pitch_Drive_Config();
	RS422_Azimuth_Drive_Config();
	RS422_Image_Ctrl_Config();
	RS422_Gyro_Config();

//	DAC_Dual_DMA_Config();
	LED_GPIO_Config();
	MX_I2C2_Init();
//	MX_CAN1_Init();
	FLASH_SPI_Init();
//	MX_ADC1_Init();
	MX_TIM6_Init();
}



void software_init(void)
{
	uint8_t gyro_cali_flag = 0;
	GyroBiasCalib_Init(&gyro_platform.gyro_calib);
	// 初始化，上电调用一次
	PID_Pos_Reset(&Az_Pos_Pid);
	PID_Pos_Reset(&El_Pos_Pid);
	PID_Pos_Reset(&Az_Track_Pid);
	PID_Pos_Reset(&El_Track_Pid);
	GyroSpeedLoop_Reset(&Gyro_Az_Pid);
	GyroSpeedLoop_Reset(&Gyro_El_Pid);

	//编码器位置环参数初始化，50Hz dt=0.04
	// Kp Ki 周期 积分限幅 最小速度指令 最大速度指令
	PID_Pos_Init(&Az_Pos_Pid, 5.0f, 0.1f, 0.02f, 0.0f, -RPM_TO_DPS(13.34), RPM_TO_DPS(13.34)); 
	PID_Pos_Init(&El_Pos_Pid, 5.0f, 0.1f, 0.02f, 0.0f, -RPM_TO_DPS(10), RPM_TO_DPS(10));
	
	//脱靶量位置环参数初始化，50Hz dt=0.04
	// Kp Ki 周期 积分限幅 最小速度指令 最大速度指令
	PID_Pos_Init(&Az_Track_Pid, 2.0f, 0.0f, 0.02f, 0.0f, -RPM_TO_DPS(5), RPM_TO_DPS(5)); 
	PID_Pos_Init(&El_Track_Pid, 2.0f, 0.0f, 0.02f, 0.0f, -RPM_TO_DPS(5), RPM_TO_DPS(5));
	
	//速度环参数初始化，2kHz dt=0.0005 
	//Kp Ki 周期 积分输出限幅  PI总输出限幅
    GyroSpeedLoop_Init(&Gyro_Az_Pid, 3.0f, 0.2f, 0.0005f, 40.0f, 60.0f);
	GyroSpeedLoop_Init(&Gyro_El_Pid, 3.0f, 0.2f, 0.0005f, 40.0f, 60.0f);
	
	//初始状态为0力矩
	In_Ord_t.tar_az_torque = 0;
	In_Ord_t.tar_el_torque = 0;
	
	while(1)
	{
		Get_Gyro_Data(); //陀螺原始数据  
		if(ProcessGyroData(&gyro_platform, GyroRawData, 1) == 1)
		{
			return;
		}			
	}
	
}



void tic_tim_refresh(int *base_time, TIM_CLK *TIM_CLK)
{
    static int cnt=0;
    if((*base_time)==1)
    {
        (*base_time)=0;
        cnt++;
        if(cnt>=10000) cnt=0;
		TIM_CLK->tim_100us=1;
		if(cnt%5  ==0)	TIM_CLK->tim_500us   = 1;
        if(cnt%10  ==0)	TIM_CLK->tim_1ms   = 1;
        if(cnt%20  ==0)	TIM_CLK->tim_2ms   = 1;
	    if(cnt%80  ==0)	TIM_CLK->tim_8ms   = 1;
        if(cnt%100 ==0)	TIM_CLK->tim_10ms  = 1;
        if(cnt%200 ==0)	TIM_CLK->tim_20ms  = 1;
        if(cnt%310 ==0)	TIM_CLK->tim_31ms  = 1;
        if(cnt%500 ==0)	TIM_CLK->tim_50ms  = 1;
        if(cnt%1000==0)	TIM_CLK->tim_100ms = 1;
		if(cnt%5000==0)	TIM_CLK->tim_500ms = 1;
        if(cnt%10000==0)	TIM_CLK->tim_1s = 1;		
    }
}

void tic_tim_reset(TIM_CLK *TIM_CLK)
{
	TIM_CLK->tim_500us=0;
    TIM_CLK->tim_100ms=0;
    TIM_CLK->tim_100us=0;
    TIM_CLK->tim_10ms=0;
    TIM_CLK->tim_1ms=0;
    TIM_CLK->tim_2ms=0;
	TIM_CLK->tim_8ms=0;
    TIM_CLK->tim_20ms=0;
    TIM_CLK->tim_31ms=0;
    TIM_CLK->tim_50ms=0;
	TIM_CLK->tim_500ms=0;
	TIM_CLK->tim_1s = 0;
}



// 一阶低通滤波，平滑脱靶量，避免转台高频抖动
float Delta_LowPass_Filter(float raw)
{
    static float last_out = 0.0f;
    float alpha = 0.75f; // 滤波系数 0~1，越大越平滑
    float out = alpha * raw + (1 - alpha) * last_out;
    last_out = out;
    return out;
}


