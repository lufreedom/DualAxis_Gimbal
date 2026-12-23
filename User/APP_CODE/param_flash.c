#include "param_flash.h"
#include "gd25q64esig.h"
#include "string.h"
#include "uart_parse.h"

Flash_prarm_t flash_param;

void Read_Flash_Param(void)
{
	flash_param.az_encoder_zero = Read_Flash_Float(AZ_ZERO_ADDR);
	flash_param.el_encoder_zero = Read_Flash_Float(EL_ZERO_ADDR);
}

void Write_Flash_Float(uint32_t addr, float value)
{
    uint8_t buf[4];
    memcpy(&buf[0],&value,4);
    FLASH_BufWrite(addr, buf, 4);  
}

float Read_Flash_Float(uint32_t addr)
{
    uint8_t buf[4];
    float value = 0;
	FLASH_BufRead(addr, buf, 4);  
    memcpy(&value,&buf[0],4);
    return value;
}

