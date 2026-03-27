#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "Motor.h"
#include "PID.h"
#include "ADC.h"

int main(void)
{
	OLED_Init();
	ADC1_Init();
	Motor_Init();
	//PID参数：
	PID PID_InitStruct;
	PID_InitStruct.Kp=0.17;
	PID_InitStruct.Ki=0.2;
	PID_InitStruct.Kd=0.09;
	
	PID_InitStruct.Set=1500;//设定值
	
	PID_InitStruct.Lasterror=0;
	PID_InitStruct.Integral=0; 
	
	while (1)
	{
    PID_Run(&PID_InitStruct);
		Motor_SetSpeed(PID_InitStruct.Result);
		OLED_ShowNum(1,1,ADC_Get(),8);
	}
}
