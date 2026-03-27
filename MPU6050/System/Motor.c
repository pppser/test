#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "PID.h"

extern int Direction1,Direction2;

void Motor_Init(void)
{/*
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1||GPIO_Pin_0 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	*/
	PWM_Init();
}
void  Angle_Change(int angle_x,int angle_y)
{
	//A
	TIM_SetCompare1(TIM2,0);
	TIM_SetCompare2(TIM2,15000);//di
	//B
	TIM_SetCompare3(TIM2,0);//gao
	TIM_SetCompare4(TIM2,0);
}
void Motor_SetSpeed1(int Speed)
{
	if (Direction1 ==1)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_0);
		PWM_SetCompare2(Speed);
	}
	else if(Direction1==0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_0);
		PWM_SetCompare2(Speed);
	}
}
void Motor_SetSpeed2(int Speed)
{
	if (Direction2==1)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_1);
		PWM_SetCompare2(Speed);
	}
	else if(Direction2==0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_1);
		PWM_SetCompare2(Speed);
	}
}