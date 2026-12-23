#include "system_monitor.h"
#include "stm32f4xx_hal.h"
//下面参数需要flash存储

//1.对于俯仰方位的稳定环路、位置环路、电视跟踪环路、热像跟踪环路的控制器配置和参数设定

//1.产品的编号格式
//2.瞄准线零位参数
//3.陀螺漂移
//4.俯仰上下限位
//5.陀螺与光轴正交性
//6.上位机通信超时设定


	 // 版本信息（后续根据实际情况修改）
	uint32_t Product_Version;
	 // 1. 瞄准线零位参数
	uint32_t    los_zero_encoder_az;    // 方位编码器零位值（原始码值）
	uint32_t    los_zero_encoder_el;    // 俯仰编码器零位值（原始码值）
   // 2. 陀螺漂移（Gyro Drift）
    float       gyro_drift_x;           // X轴陀螺漂移（°/h）
    float       gyro_drift_y;           // Y轴陀螺漂移（°/h）
    float       gyro_drift_z;           // Z轴陀螺漂移（°/h）
    float       gyro_temp_comp_x;       // X轴温度补偿系数
    float       gyro_temp_comp_y;       // Y轴温度补偿系数
    float       gyro_temp_comp_z;       // Z轴温度补偿系数
    
    // 3. 俯仰上下限位（Pitch Limit）
    float       pitch_limit_up;         // 俯仰上限位角度（度，例如 +45°）
    float       pitch_limit_down;       // 俯仰下限位角度（度，例如 -45°）

    // 4. 陀螺与光轴正交性（Gyro-Optical Axis Orthogonality）
    float       ortho_gyro_to_los_az;   // 陀螺X轴与光轴方位夹角（度）
    float       ortho_gyro_to_los_el;   // 陀螺Y轴与光轴俯仰夹角（度）
    float       ortho_misalignment_xy;  // 陀螺XY轴不正交误差（度）
    float       ortho_temp_comp;        // 正交性温度补偿系数
    
    // 5. 上位机通信超时设定（Host Communication Timeout）
//    uint32_t    host_timeout_ms;        // 通信超时时间（毫秒）
//    uint16_t    host_heartbeat_interval;// 心跳包间隔（毫秒）
//    uint8_t     host_retry_count;       // 超时重试次数
//    uint8_t     host_timeout_action;    // 超时动作：0=保持, 1=归零, 2=锁定, 3=报警
    
    // 6. 预留空间（便于后续扩展）
    uint8_t     reserved[32];           // 保留32字节




/**
 * @brief 将编码器值转换为真实物理角度（需要注意编码器和电机的方向）
 * 
 * @param encoder 实际编码器读数
 * @param zero_encoder 编码器零位值(方位和俯仰不一致)
 *
 * @return 转换后的真实物理角度（单位：度，范围：-180.0 ~ 180.0）
 */
 
float Encoder_To_Angle(uint32_t encoder, uint32_t zero_encoder) 
{
	float current_angle;
    
    return current_angle;
}





/**
 * @brief 将参数写入到flash
 * 
 * @param 
 * @param 
 *
 * @return  无
 */

void Write_Param_To_Flash()
{
	
}


/**
 * @brief 读取flash的参数值
 * 
 * @param 
 * @param 
 *
 * @return  无
 */

void Read_Param_From_Flash()
{
	
}



