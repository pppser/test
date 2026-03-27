#include "stm32f10x.h"                  // Device header
#include "TIM2.h"
#include "DELAY.h"
#include "OLED.h"



void US015_Init()
{
	TIM2_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_4;          //PA4Trig    PA5Echo
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_5;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
}

float US015_Get()
{
	uint16_t count;
	float Ju;
	GPIO_SetBits(GPIOA,GPIO_Pin_4);
	Delay_us(11);
	GPIO_ResetBits(GPIOA,GPIO_Pin_4 | GPIO_Pin_5);
	while(!GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5));

	TIM_SetCounter(TIM2,0);
	while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5));
	count=TIM_GetCounter(TIM2);
	Ju=((float)count+3.1048)/6.6214*10 ;//单位mm 相对于
	return Ju;
}
