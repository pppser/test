#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "SENSOR.h"

uint8_t KeyNum;

int main(void)
{
	LED_Init();
	Sensor_Init();
	while (1)
	{
		KeyNum=Sensor_Get();
		if(KeyNum==1)
		{
			LED0_Turn();
		}
		if(KeyNum==0)
		{
			LED1_Turn();
		}
	}
}
