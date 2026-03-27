#include "stm32f10x.h"                  // Device header

uint16_t CountSensor_Count;

void EXTI14_Init()
{
	//进入中断的 口 设置 PB14
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU ;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_14 ;  //中断输入的口PB14
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	//AFIO设置
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource14);//因为中断的口是 PB14 所以是14系列
	EXTI_InitTypeDef EXTI_InitStruct;
	EXTI_InitStruct.EXTI_Line=EXTI_Line14 ;//因为中断的口是 PB14 所以是14系列
	EXTI_InitStruct.EXTI_LineCmd=ENABLE ;
	EXTI_InitStruct.EXTI_Mode=EXTI_Mode_Interrupt ;
	EXTI_InitStruct.EXTI_Trigger=EXTI_Trigger_Falling ;//找出处的时候那里的文档写错了，他应该在EXTITrigger_TypeDef这里而不是EXTIMODE_TypeDef
	EXTI_Init(&EXTI_InitStruct);
	
	//NVIC 配置(在核心文件里不需要时钟使能)
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//优先级
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel=EXTI15_10_IRQn ;//中断的通道指定
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE ;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=1 ;//优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=1 ;//优先级
	NVIC_Init(&NVIC_InitStruct);
}


uint16_t CountSensor_Get()
{
	return CountSensor_Count;
}


void EXTI15_10_IRQHandler()
{
	if (EXTI_GetITStatus(EXTI_Line14) == SET) //判断是否为14系列传来的中断
	{
		CountSensor_Count ++;
		EXTI_ClearITPendingBit(EXTI_Line14);//清除中断请求
	}
}
