#include <REGX52.H>
#include "UART.h"
#include "Delay.h"
#include "Timer0.h"

sbit Motor=P1^0;

unsigned char Counter,Compare;	//计数值和比较值，用于输出PWM
unsigned char KeyNum,Speed;

void main()
{
	//Uart_Init();
	Timer0_Init();
	KeyNum=2;
	while(1)
	{
		if(KeyNum)
		{
			if(KeyNum==0){Compare=0;}	//设置比较值，改变PWM占空比
			if(KeyNum==1){Compare=50;}
			if(KeyNum==2){Compare=75;}
			if(KeyNum==3){Compare=100;}
		}
	}
}

void Timer0_Routine() interrupt 1
{
	TL0 = 0x9C;		//设置定时初值
	TH0 = 0xFF;		//设置定时初值
	Counter++;
	Counter%=100;	//计数值变化范围限制在0~99
	if(Counter<Compare)	//计数值小于比较值
	{
		Motor=1;		//输出1
	}
	else				//计数值大于比较值
	{
		Motor=0;		//输出0
	}
}
/*
void UART_Routine() interrupt 4
{
	if(RI==1)					//如果接收标志位为1，接收到了数据
	{
		KeyNum=SBUF;				//读取数据，取反后输出到LED
		UART_SendByte(SBUF);	//将受到的数据发回串口
		RI=0;					//接收标志位清0
	}
}
*/
