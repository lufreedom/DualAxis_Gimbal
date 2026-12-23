#include "can.h"

CAN_HandleTypeDef hcan1;

void MX_CAN1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	CAN_FilterTypeDef sFilterConfig = {0};

	// 外设时钟使能
	__HAL_RCC_CAN1_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();

	// PD0 CAN1_RX, PD1 CAN1_TX AF9复用
	GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
	
	// CAN基础配置 修正为APB1=45MHz 标准500Kbps
	hcan1.Instance = CAN1;
	hcan1.Init.Prescaler = 6;
	hcan1.Init.Mode = CAN_MODE_NORMAL;
	hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
	hcan1.Init.TimeSeg1 = CAN_BS1_12TQ;
	hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;
	hcan1.Init.TimeTriggeredMode = DISABLE;
	hcan1.Init.AutoBusOff = ENABLE;
	hcan1.Init.AutoWakeUp = DISABLE;
	hcan1.Init.AutoRetransmission = ENABLE;
	hcan1.Init.ReceiveFifoLocked = DISABLE;
	hcan1.Init.TransmitFifoPriority = DISABLE;
	if (HAL_CAN_Init(&hcan1) != HAL_OK)
	{
	//  Error_Handler();
	}
	HAL_CAN_Start (&hcan1); 
	// 滤波器配置：全部ID放行，FIFO0接收
	sFilterConfig.FilterBank = 0;
	sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
	sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
	sFilterConfig.FilterIdHigh = 0x0000;
	sFilterConfig.FilterIdLow = 0x0000;
	sFilterConfig.FilterMaskIdHigh = 0x0000;
	sFilterConfig.FilterMaskIdLow = 0x0000;
	sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
	sFilterConfig.FilterActivation = ENABLE;
	sFilterConfig.SlaveStartFilterBank = 0; // CAN1占用0~13，CAN2从14开始
	if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig) != HAL_OK)
	{
	// Error_Handler();
	}

	// 开启FIFO0收到报文中断（持续接收，收完自动等待下一帧）
	if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
	{
	//  Error_Handler();
	}

	// 中断优先级配置
	HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 1, 0);
	HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
}

HAL_StatusTypeDef CAN_SendStdFrame(uint32_t std_id, uint8_t *data, uint8_t len)
{
  CAN_TxHeaderTypeDef tx_header;
  uint32_t tx_mailbox; // 存储发送使用的邮箱编号

  // 填充发送帧头
  tx_header.StdId = std_id;
  tx_header.IDE = CAN_ID_STD;
  tx_header.RTR = CAN_RTR_DATA;
  tx_header.DLC = (len > 8) ? 8 : len;
  tx_header.TransmitGlobalTime = DISABLE;

  // 将报文放入发送邮箱
  return HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &tx_mailbox);
}

// 中断服务函数 stm32f4xx_it.c 中添加
void CAN1_RX0_IRQHandler(void)
{
  HAL_CAN_IRQHandler(&hcan1);
}

// FIFO0报文接收完成回调（新版无需重复开启接收）
//void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
//{
//  if (hcan->Instance == CAN1)
//  {
//    CAN_RxHeaderTypeDef rx_header;
//    uint8_t rx_data[8];
//    // 读取FIFO0内报文
//    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);

//    // 测试逻辑：收到ID 0x100，自动回复ID 0x200
//    if (rx_header.StdId == 0x100)
//    {
//      uint8_t send_buf[] = {0x01, 0x02, 0x03};
//      CAN_SendStdFrame(0x200, send_buf, sizeof(send_buf));
//    }
//  }
//}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  if (hcan->Instance == CAN1)
  {
    CAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8];
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);

    // 串口打印接收数据
    printf("Recv ID:%03X DLC:%d Data:", rx_header.StdId, rx_header.DLC);
    for(uint8_t i=0; i<rx_header.DLC; i++)
    {
      printf("%02X ", rx_data[i]);
    }
    printf("\r\n");

    // 收到0x100自动回复
    if (rx_header.StdId == 0x100)
    {
      uint8_t send_buf[] = {0x01, 0x02, 0x03};
      CAN_SendStdFrame(0x200, send_buf, sizeof(send_buf));
      printf("Auto Send ID:0x200\r\n");
    }
  }
}

// CAN总线错误回调
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
  // 可添加总线错误处理（总线关闭、ACK缺失、仲裁丢失等）
}
