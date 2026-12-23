#ifndef __CHECK_DATA_H
#define __CHECK_DATA_H

#include "stdint.h"

uint8_t Calc_Sum8(uint8_t* data, uint8_t len);
uint8_t Calc_XOR_Checksum(uint8_t* data, uint8_t len);

#endif


