#include "gpio.h"

 /**
  * @brief  RS422_RS485切换初始化控制IO
  * @param  无
  * @retval 无
  */
// PD3:485_UART_RE_N  芯片3脚 
// PD4:485_UART_DE    芯片4脚 
void RS422_RS485_Shift_GPIO_Config(void)
{		
    GPIO_InitTypeDef  GPIO_InitStruct = {0};
    // 标准时钟使能
    __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;  // 推挽输出无上下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;    
	
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4;	
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);	
	
    // 默认RS422全双工标准电平：收发同时打开
	RS422_Mode();
}

void RS422_Mode(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET); // RE_N=0 开启接收
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);   // DE=1   开启发送
}


// 切换为发送状态
void RS485_Send_Mode(void)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);  // RE_N高，关闭接收
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);  // DE高，打开发送
}

// 切换为接收状态（默认上电状态）
void RS485_Recv_Mode(void)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);// RE_N低，开启接收
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);// DE低，关闭发送
}
