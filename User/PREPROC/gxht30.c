#include "gxht30.h" 

/**
 * @brief CRC8校验 多项式0x31 init=0xFF XORout=0
 */
uint8_t GXHT30_CRC8(uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;
    uint8_t i, j;
    for(i = 0; i < len; i++)
    {
        crc ^= data[i];
        for(j = 0; j < 8; j++)
        {
            if(crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc = crc << 1;
        }
    }
    return crc;
}

/**
 * @brief 发送软复位命令
 */
HAL_StatusTypeDef GXHT30_SoftReset(void)
{
    uint8_t cmd[2] = {(GXHT30_SOFT_RESET >> 8) & 0xFF, GXHT30_SOFT_RESET & 0xFF};
    return HAL_I2C_Master_Transmit(&TH_I2C_HANDLE, GXHT30_WR_ADDR, cmd, 2, 100);
}

/**
 * @brief 单次测量并读取温湿度
 * @param temp 输出温度℃
 * @param humi 输出相对湿度%RH
 * @retval HAL_OK 校验通过；HAL_ERROR CRC/通信失败
 */
HAL_StatusTypeDef GXHT30_ReadData(float *temp, float *humi)
{
    HAL_StatusTypeDef ret;
    uint8_t cmd[2] = {(GXHT30_SINGLE_HIGH >> 8) & 0xFF, GXHT30_SINGLE_HIGH & 0xFF};
    uint8_t buf[6]; // T_MSB T_LSB T_CRC H_MSB H_LSB H_CRC
    uint16_t raw_temp, raw_humi;
    uint8_t crc_t, crc_h;

    // 1. 发送测量命令
    ret = HAL_I2C_Master_Transmit(&TH_I2C_HANDLE, GXHT30_WR_ADDR, cmd, 2, 50);
    if(ret != HAL_OK)
        return ret;
    // 高重复率转换最长15.5ms，延时16ms保证转换完成
    HAL_Delay(16);

    // 2. 读取6字节数据
    ret = HAL_I2C_Master_Receive(&TH_I2C_HANDLE, GXHT30_RD_ADDR, buf, 6, 100);
    if(ret != HAL_OK)
        return ret;

    // 3. CRC校验
    crc_t = GXHT30_CRC8(&buf[0], 2);
    crc_h = GXHT30_CRC8(&buf[3], 2);
    if((crc_t != buf[2]) || (crc_h != buf[5]))
        return HAL_ERROR;

    // 4. 拼接16位原始值
    raw_temp = (buf[0] << 8) | buf[1];
    raw_humi = (buf[3] << 8) | buf[4];

    // 5. 按手册公式转换
    *temp = -45.0f + 175.0f * (float)raw_temp / 65535.0f;
    *humi = 100.0f * (float)raw_humi / 65535.0f;

    return HAL_OK;
}

