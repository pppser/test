#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "PID.h"

extern int Direction;

void Motor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	PWM_Init();
}

void Motor_SetSpeed(int Speed)
{
	if (Direction ==1)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);
		PWM_SetCompare2(Speed);
	}
	else if(Direction==0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);
		PWM_SetCompare2(Speed);
	}
}
