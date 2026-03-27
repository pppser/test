#include "stm32f10x.h"                  // Device header

void TIM2_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);//用内部时钟(默认为内部时钟，不写也不影响)	
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1 ;//预分频
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;
	TIM_TimeBaseInitStruct.TIM_Period =65535-1 ;//自动重装，，下面说的ARR就是这个    预分频后进入自动重装
	TIM_TimeBaseInitStruct.TIM_Prescaler= 720-1;//PSC预分频，，定时频率=频率/(PSC+1)/(ARR+1)  内部时钟频率为72MH
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0 ;//重复计数器(高级定时器才有)
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	
	TIM_Cmd(TIM2,ENABLE); 
}


