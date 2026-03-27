#ifndef _BSP_ADC_H
#define _BSP_ADC_H

#include "bsp_sys.h"
void ADC_Config(void);
u16 Get_Adc(u8 ch); 
float Get_Adc_BAT(void);
float Get_Adc_SYS(void);

#endif
