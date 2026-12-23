#ifndef __BUYE_ORDER_H
#define __BUYE_ORDER_H
#include "stdint.h"

void u8s_to_u32_le(const uint8_t* bytes, uint32_t* result);
void u32_to_u8s_le(uint32_t value, uint8_t* bytes);
void u8s_to_int16_le(const uint8_t* bytes, int16_t* result);
void int16_to_u8s_le(int16_t value, uint8_t* bytes);
void u8s_to_float_le(const uint8_t* bytes, float* result);
void float_to_u8s_le(float value, uint8_t* bytes);
void u8s_to_u16_le(const uint8_t* bytes, uint16_t* result);
void u16_to_u8s_le(uint16_t value, uint8_t* bytes);

void u8s_to_u32_be(const uint8_t* bytes, uint32_t* result);
void u32_to_u8s_be(uint32_t value, uint8_t* bytes);
void u8s_to_int16_be(const uint8_t* bytes, int16_t* result);
void int16_to_u8s_be(int16_t value, uint8_t* bytes);
void int32_to_u8s_be(int32_t value, uint8_t* bytes);
void u8s_to_float_be(const uint8_t* bytes, float* result);
void float_to_u8s_be(float value, uint8_t* bytes);
void u8s_to_u16_be(const uint8_t* bytes, uint16_t* result);
void u16_to_u8s_be(uint16_t value, uint8_t* bytes);

#endif
