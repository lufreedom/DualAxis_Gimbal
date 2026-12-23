#ifndef __PARAM_FLASH_H
#define __PARAM_FLASH_H
#include "stm32f4xx_hal.h"


#define AZ_ZERO_ADDR 0x0
#define EL_ZERO_ADDR 0x04


typedef struct
{
	float az_encoder_zero;
	float el_encoder_zero;
	
} Flash_prarm_t;


void Read_Flash_Param(void);
void Write_Flash_Float(uint32_t addr, float value);
float Read_Flash_Float(uint32_t addr);


#endif

