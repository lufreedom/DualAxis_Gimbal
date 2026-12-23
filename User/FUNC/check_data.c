#include "check_data.h"

/**
 * @brief 计算累加和校验（8位）
 * @param data 数据起始指针
 * @param len 数据长度（字节数）
 * @return 累加和校验值（取低8位）
 */
uint8_t Calc_Sum8(uint8_t* data, uint8_t len)
{
    uint16_t sum = 0;
    for (uint8_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return (uint8_t)(sum & 0xFF);
}

/**
 * @brief 计算异或校验和
 * @param data 数据起始指针
 * @param len 数据长度（字节数）
 * @return 异或校验值
 */
uint8_t Calc_XOR_Checksum(uint8_t* data, uint8_t len)
{
    uint8_t checksum = 0;
    for (uint8_t i = 0; i < len; i++) {
        checksum ^= data[i];  // 逐个字节异或
    }
    return checksum;
}
