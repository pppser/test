#include "stm32f10x.h"                  // Device header
#include "TIM2.h"
#include "DELAY.h"
#include "OLED.h"
void Distance_Init()
{
	TIM2_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_4; //4Trig 5Echo
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_5;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
}

uint16_t Distance_Get()
{
	GPIO_SetBits(GPIOA,GPIO_Pin_4);
	Delay_us(11);
	GPIO_ResetBits(GPIOA,GPIO_Pin_4 | GPIO_Pin_5);
	OLED_ShowNum(2,1,3,1);
	while(!GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5));

	TIM_SetCounter(TIM2,0);
	while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5));
	return TIM_GetCounter(TIM2);
}
