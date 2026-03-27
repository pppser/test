#ifndef _BSP_SYS_H
#define _BSP_SYS_H


#include "stm32f10x.h"
#include "delay.h"
#include "bsp_GPIO.h"
#include "bsp_nvic.h"
//#include "bsp_usart.h"
//#include "oled.h"
#include "24l01.h"

#include "bsp_adc.h"
#include "bsp_timer3.h"
//#include "moto.h"
#include "encoder.h"

void System_Init(void);

#endif

