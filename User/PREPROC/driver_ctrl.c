#include "driver_ctrl.h"
#include "check_data.h"
#include "byte_order.h"
#include "usart2_rs422_pitch_drive.h"
#include "usart3_rs422_azimuth_drive.h"

/*****************************电机控制指令************************************/
/*
 * 函数名：Send_AZ_PL_Driver_Info
 * 描述  ：发送位置环指令给方位驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_AZ_PL_Driver_Info(float pos)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(pos*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x30;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart3,sendbuf,8,10);	
}

/*
 * 函数名：Send_AZ_VL_Driver_Info
 * 描述  ：发送速度环指令给方位驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_AZ_VL_Driver_Info(float rpm)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(rpm*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x20;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart3,sendbuf,8,10);		
}

/*
 * 函数名：Send_AZ_CL_Driver_Info
 * 描述  ：发送扭矩指令给方位驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_AZ_CL_Driver_Info(float torque)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(torque*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x10;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart3,sendbuf,8,10);	
}


/*
 * 函数名：Send_EL_PL_Driver_Info
 * 描述  ：发送位置环指令给俯仰驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_EL_PL_Driver_Info(float pos)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(pos*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x30;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart2,sendbuf,8,10);	
}

/*
 * 函数名：Send_EL_VL_Driver_Info
 * 描述  ：发送速度环指令给俯仰驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_EL_VL_Driver_Info(float rpm)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(rpm*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x20;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart2,sendbuf,8,10);		
}

/*
 * 函数名：Send_EL_CL_Driver_Info
 * 描述  ：发送扭矩指令给俯仰驱动器
 * 输入  ：无
 * 输出  ：无
 */
void Send_EL_CL_Driver_Info(float torque)
{
	uint8_t sendbuf[8] = {0};
	int32_to_u8s_be((int32_t)(torque*100),&sendbuf[3]);
	sendbuf[0] = 0xFD;
	sendbuf[1] = 0x26;
	sendbuf[2] = 0x10;
	sendbuf[7] = Calc_Sum8(sendbuf,7);
	HAL_UART_Transmit(&huart2,sendbuf,8,10);	
}



