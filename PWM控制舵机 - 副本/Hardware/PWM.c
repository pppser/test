#include "stm32f10x.h"                  // Device header

void PWM_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);//用内部时钟(默认为内部时钟，不写也不影响)	
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1 ;//预分频
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;
	TIM_TimeBaseInitStruct.TIM_Period =20000-1 ;//自动重装，，下面说的ARR就是这个    预分频后进入自动重装
	TIM_TimeBaseInitStruct.TIM_Prescaler= 72-1;//预分频，，溢出率=频率/(PSC-1)/(ARR-1)  内部时钟频率为72MH
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0 ;//重复计数器(高级定时器才有)
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCStructInit(&TIM_OCInitStruct);
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_Pulse=0 ;//后面用函数更改这个参数
	TIM_OC1Init(TIM2,&TIM_OCInitStruct);
	TIM_OC2Init(TIM2,&TIM_OCInitStruct);
	TIM_OC3Init(TIM2,&TIM_OCInitStruct);
	TIM_OC4Init(TIM2,&TIM_OCInitStruct);

	
	TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);//使能预装载寄存器，影子寄存器
	
	TIM_Cmd(TIM2,ENABLE);
  
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
}

void  Angle_Change(uint16_t angle)
{
	TIM_SetCompare1(TIM2,19999);
	TIM_SetCompare2(TIM2,0);//di
	TIM_SetCompare3(TIM2,0);//gao
	TIM_SetCompare4(TIM2,0);


}
