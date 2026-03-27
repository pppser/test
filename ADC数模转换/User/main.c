#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "ADC.h"

int main(void)
{
	OLED_Init();
	ADC1_Init();
	while (1)
	{
		OLED_ShowNum(1,1,ADC_Get(),8);
		Delay_ms(20);		
	}
}

