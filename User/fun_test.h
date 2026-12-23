#ifndef __FUN_TEST_H
#define __FUN_TEST_H

#include "dac.h"
#include "led.h"
#include "can.h"
#include "adc.h"
#include "gpio.h"
#include "i2c.h"
#include "gxht30.h"
#include "gd25q64esig.h"
#include "uart4_rs422_gyro.h"
#include "usart2_rs422_pitch_drive.h"


void CAN_test(void);
void DAC_test(void);
void GXHT30_test(void);
void FLASH_test(void);
void ADC_test(void);

#endif
