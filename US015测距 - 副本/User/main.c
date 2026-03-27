#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "TIM2.h"
#include "US015.h"

float Ju;
int main(void)
{
	OLED_Init();
	US015_Init();
	while (1)
	{
		Ju=US015_Get();
		OLED_ShowNum(1,1,Ju,8);
		Delay_ms(1000);
	}
}

