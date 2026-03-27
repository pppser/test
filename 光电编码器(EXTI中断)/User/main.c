#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "EXTI.h"



int main(void)
{
	OLED_Init();
	EXTI14_Init();

	while (1)
	{
		OLED_ShowNum(1,1,CountSensor_Get(),8);
	}
}
