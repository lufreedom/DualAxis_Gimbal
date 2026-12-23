#include "byte_order.h"


/*************************************小端模式*******************************************/
/**
 * @brief  4个u8转换为1个u32 (小端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_u32_le(const uint8_t* bytes, uint32_t* result)
{
    *result = (uint32_t)(bytes[0]) | ((uint32_t)(bytes[1]) << 8) | 
              ((uint32_t)(bytes[2]) << 16) | ((uint32_t)(bytes[3]) << 24);
}

/**
 * @brief  1个u32转换为4个u8 (小端模式)
 * @param[in]  value 输入32位整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u32_to_u8s_le(uint32_t value, uint8_t* bytes)
{
    bytes[0] = value & 0xFF;
    bytes[1] = (value >> 8) & 0xFF;
    bytes[2] = (value >> 16) & 0xFF;
    bytes[3] = (value >> 24) & 0xFF;
}

/**
 * @brief  2个u8转换为1个int16 (小端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_int16_le(const uint8_t* bytes, int16_t* result)
{
    *result = (int16_t)((bytes[1] << 8) | bytes[0]);
}

/**
 * @brief  1个int16转换为2个u8 (小端模式)
 * @param[in]  value 输入16位整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void int16_to_u8s_le(int16_t value, uint8_t* bytes)
{
    bytes[0] = value & 0xFF;
    bytes[1] = (value >> 8) & 0xFF;
}

/**
 * @brief  4个u8转换为1个float (小端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_float_le(const uint8_t* bytes, float* result)
{
    uint32_t temp;
    u8s_to_u32_le(bytes, &temp);
    *result = *(float*)&temp;
}
/**
 * @brief  1个float转换为4个u8 (小端模式)
 * @param[in]  value 输入浮点数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void float_to_u8s_le(float value, uint8_t* bytes)
{
    u32_to_u8s_le(*(uint32_t*)&value, bytes);
}

/**
 * @brief  2个u8转换为1个u16 (小端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_u16_le(const uint8_t* bytes, uint16_t* result)
{
    *result = (uint16_t)(bytes[0]) | ((uint16_t)(bytes[1]) << 8);
}

/**
 * @brief  1个u16转换为2个u8 (小端模式)
 * @param[in]  value 输入16位无符号整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u16_to_u8s_le(uint16_t value, uint8_t* bytes)
{
    bytes[0] = value & 0xFF;
    bytes[1] = (value >> 8) & 0xFF;
}

/*************************************大端模式*******************************************/


/**
 * @brief  4个u8转换为1个u32 (大端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_u32_be(const uint8_t* bytes, uint32_t* result)
{
    *result = ((uint32_t)(bytes[0]) << 24) | ((uint32_t)(bytes[1]) << 16) | 
              ((uint32_t)(bytes[2]) << 8) | (uint32_t)(bytes[3]);
}

/**
 * @brief  1个u32转换为4个u8 (大端模式)
 * @param[in]  value 输入32位整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u32_to_u8s_be(uint32_t value, uint8_t* bytes)
{
    bytes[0] = (value >> 24) & 0xFF;
    bytes[1] = (value >> 16) & 0xFF;
    bytes[2] = (value >> 8) & 0xFF;
    bytes[3] = value & 0xFF;
}

/**
 * @brief  2个u8转换为1个int16 (大端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_int16_be(const uint8_t* bytes, int16_t* result)
{
    *result = (int16_t)((bytes[0] << 8) | bytes[1]);
}

/**
 * @brief  1个int16转换为2个u8 (大端模式)
 * @param[in]  value 输入16位整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void int16_to_u8s_be(int16_t value, uint8_t* bytes)
{
    bytes[0] = (value >> 8) & 0xFF;
    bytes[1] = value & 0xFF;
}

/**
 * @brief  1个int32转换为4个u8 (大端模式 Big-Endian)
 * @param[in]  value 输入32位有符号整数
 * @param[out] bytes 输出字节指针，缓冲区长度≥4，必须非空
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void int32_to_u8s_be(int32_t value, uint8_t* bytes)
{
    bytes[0] = (uint8_t)((value >> 24) & 0xFF);
    bytes[1] = (uint8_t)((value >> 16) & 0xFF);
    bytes[2] = (uint8_t)((value >> 8) & 0xFF);
    bytes[3] = (uint8_t)(value & 0xFF);
}

/**
 * @brief  4个u8转换为1个float (大端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_float_be(const uint8_t* bytes, float* result)
{
    uint32_t temp;
    u8s_to_u32_be(bytes, &temp);
    *result = *(float*)&temp;
}

/**
 * @brief  1个float转换为4个u8 (大端模式)
 * @param[in]  value 输入浮点数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void float_to_u8s_be(float value, uint8_t* bytes)
{
    u32_to_u8s_be(*(uint32_t*)&value, bytes);
}


/**
 * @brief  2个u8转换为1个u16 (大端模式)
 * @param[in]  bytes  输入字节指针（必须非空）
 * @param[out] result 输出结果指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u8s_to_u16_be(const uint8_t* bytes, uint16_t* result)
{
    *result = ((uint16_t)(bytes[0]) << 8) | (uint16_t)(bytes[1]);
}

/**
 * @brief  1个u16转换为2个u8 (大端模式)
 * @param[in]  value 输入16位无符号整数
 * @param[out] bytes 输出字节指针（必须非空）
 * @note 函数内部不进行空指针检查，调用者需确保参数有效
 * @return  无
 */
void u16_to_u8s_be(uint16_t value, uint8_t* bytes)
{
    bytes[0] = (value >> 8) & 0xFF;
    bytes[1] = value & 0xFF;
}
