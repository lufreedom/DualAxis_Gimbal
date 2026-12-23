#include "fun_test.h"

 /**
  * @brief  CAN测试函数
  * 测试方法 下面函数测试发送CAN消息帧，接收通过can.c的接收函数进行打印
  * @param  无
  * @retval 无
  */ 
void CAN_test(void)
{
	 uint8_t tx_buf[4] = {0x11,0x22,0x33,0x44};
	 while(1)
	 {
		HAL_Delay(500);
		  // 发送标准帧 ID=0x100，数据4字节
		CAN_SendStdFrame(0x100, tx_buf, 4);	
	 }
}


 /**
  * @brief  DAC输出测试函数
  * 测试方法 下面函数输出正弦波形，可通过示波器进行测试
  * @param  无
  * @retval 无
  */ 
void DAC_test(void)
{
	DAC_OUT_CH1_Data();
	DAC_OUT_CH2_Data();	
}

 /**
  * @brief  温湿度测试函数
  * 测试方法 通过串口打印温湿度值
  * @param  无
  * @retval 无
  */ 
void GXHT30_test(void)
{
	float temp_val, humi_val;
	while(1)
	{
		if(GXHT30_ReadData(&temp_val, &humi_val) == HAL_OK)
		{
			// 串口打印温湿度
			printf("Temp:%.2f ℃  Humi:%.2f %%RH\r\n", temp_val, humi_val);
		}
		HAL_Delay(1000);
	}
}



 /**
  * @brief  FLASH读写测试
  * 测试方法 写入256字节数据并读取，通过串口打印
  * @param  无
  * @retval 无
  */ 
void FLASH_test(void)
{
	uint8_t w_buf[256];
    uint8_t r_buf[256];
    uint32_t id = FLASH_ReadID();

    // 1.擦除0号扇区(4K)
    FLASH_SectorErase(0);
	  printf("w_buf:");
    for(uint16_t i=0; i<256; i++)
    {
        w_buf[i] = i;
			printf("%x ",w_buf[i] );
    }

    // 2. 写入256字节
    FLASH_BufWrite(0, w_buf, 256);
	  printf("r_buf:");
    // 3. 读取字节数
    FLASH_BufRead(0, r_buf, 256);
    for(uint16_t i=0; i<256; i++)
    {
        r_buf[i] = i;
		printf("%x ",r_buf[i] );
    }
}

 /**
  * @brief  ADC测试
  * 测试方法 读取两个ADC引脚的电压
  * @param  无
  * @retval 无
  */ 
void ADC_test(void)
{
	float vol0, vol1;
	while(1)
	{
		vol0 = ADC_ReadVoltage(ADC_CHANNEL_0);
		vol1 = ADC_ReadVoltage(ADC_CHANNEL_1);
		printf("PA0:%.2f V | PA1:%.2f V\r\n", vol0, vol1);
		HAL_Delay(1000);
	}
}
