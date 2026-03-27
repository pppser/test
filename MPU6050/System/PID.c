#include "stm32f10x.h"                  // Device header
#include "PID.h"


extern uint16_t ADD;
extern u8 times_l,times_c;
float Lasterror_l,Lasterror_c,Integral_l,Integral_c;
int Direction;
int Direction1,Direction2;

void Timer2_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 50 - 1;///////////////yaogai
	TIM_TimeBaseInitStructure.TIM_Prescaler = 250 - 1;//////////////yaogai
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_3);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM2, ENABLE);
}

int PID_Run_l(int In,int Set)
{
	float err,Perr,Derr,Integral;
	float Kp=0.5; //比例
	float Ki=0.021	; //积分
	float Kd=0.9; //微分
	int Result;
	if(Set!=0)
	{
		if(In>60000)In=0;
		err=Set-In;		
		Perr=err;

			//if (err<20 && err>-20)
			Integral_l+=err;
			//else if (err > 20 )Integral_l+=20;
			//else Integral_l+=-20;
			if(Integral_l>2300)Integral_l=2300;
			if(Integral_l<-1000)Integral_l=-1000;

		Derr=err-Lasterror_l;;
		Result=Kp*Perr+Ki *Integral_l+Kd*Derr;
		Lasterror_l=err;
		
		if (Result>100 )Result=100;
		else if (Result<30)Result=Result-60;
		if (Result<0)Result=-60;
	}
	return Result;
}

int PID_Run_c(int In,int Set)
{
	float err,Perr,Derr,Integral;
	float Kp=0; //比例
	float Ki=0.14; //积分
	float Kd=0.35; //微分
	int Result;
	
	if(Set!=0)
	{
		if(Set<0)
		{
			Set=-Set;
			Direction=0;
		}
		else 	Direction=1;
		err=Set-In;
		Perr=err;
		if(In<=100)
		{
		  if (err<30 && err>-30)Integral_c=Integral_c+err;
			else if (err >30 )Integral_c+=30;
			else if (err <-30 )Integral_c-=30;
			if(Integral_c>2000 )Integral_c=2000;
			if(Integral_c<-2000 )Integral_c=-2000;
		}

		Derr=err-Lasterror_c;
		Result=Kp*Perr+Ki*Integral_c+Kd*Derr;
		Lasterror_c=err;
		
		if (Result>199 )Result=199;
		else if (Result<0)Result=0;
	}
	return Result;
}


