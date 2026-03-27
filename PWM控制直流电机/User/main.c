#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "MOTOR.h"

int8_t i;

int main(void)
{
	OLED_Init();
	Motor_Init();

	
	while (1)
	{
		Motor_SetSpeed(50);
		OLED_ShowNum(1,1,321,4);
	}
}
