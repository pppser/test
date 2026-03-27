#include "stm32f10x.h"                  // Device header

void TIM2_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);//用内部时钟(默认为内部时钟，不写也不影响)	
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1 ;//预分频
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;
	TIM_TimeBaseInitStruct.TIM_Period =60000-1 ;//自动重装，，下面说的ARR就是这个    预分频后进入自动重装
	TIM_TimeBaseInitStruct.TIM_Prescaler= 7200-1;//预分频，，溢出率=频率/(PSC-1)/(ARR-1)  内部时钟频率为72MH(1M=10^6)
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0 ;//重复计数器(高级定时器才有)
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	TIM_ClearFlag(TIM2,TIM_IT_Update);//避免刚初始化完就进入一次中断，   影响不大 
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	NVIC_InitTypeDef NIVC_InitStruct;
	NIVC_InitStruct.NVIC_IRQChannel=TIM2_IRQn ;
	NIVC_InitStruct.NVIC_IRQChannelCmd= ENABLE;
	NIVC_InitStruct.NVIC_IRQChannelPreemptionPriority=2 ;
	NIVC_InitStruct.NVIC_IRQChannelSubPriority=1 ;
	NVIC_Init(&NIVC_InitStruct);
	
	TIM_Cmd(TIM2,ENABLE); 
}


/*
void TIM2_IRQHandler(void) //TIM3 中断
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET) //检查 TIM2 更新中断发生与否
	{
		//一些操作
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update ); //清除 TIM2 更新中断标志
	}
}
*/
