#include <reg52.h>
#include <intrins.h>
#include "LCD1602.h"
#include "DElay.h"
#include "TIMER.h"
#include "MOVE.h"

#define uchar unsigned char 
sbit P2_0 = P2^0;
sbit P2_1 = P2^1;
sbit P2_2 = P2^2;
sbit P2_3 = P2^3;

sbit ENA=P1^1;
sbit ENB=P1^2;
sbit EN1=P1^6;
sbit EN2=P1^5;
sbit EN3=P1^4;
sbit EN4=P1^7;


sbit Trig=P2^5;   	 //控制端 
sbit Echo=P2^4; 	 //接收端


unsigned char Counter,Compare;	//计数值和比较值，用于输出PWM


/****************主函数****************/
 void main()
 {
 	unsigned int time,distance;
	

	LCD_Init();	 
	Trig=0;          //控制端 
	Echo=0;          //接收端	
	time_init();      //初始化定时器
  run();
	 
	 while(1)
	{
		Trig=1;             //发送回音
		Delay12us();         // 
		Trig=0;             //结束发送
	
		while(Echo==0);					
		TR0=1;      //启动T0中断
		while(Echo);
		TR0=0;       //关闭T0中断
		time=TH0*256+TL0;
		distance=(int)(time*0.017);	   		//计算路程 单位为cm
		TH0=0;                //清零
		TL0=0;
		if(distance<=10)
		{
			stop();
			Delay(1000);
			back();
		}
		
 	}
 }
 
 
 
 /***************中断**********/
void timer0()interrupt 1    //中断程序   T0中断，中断号为1 
{                                             //初始化赋值 重新计数 超声波模块用 计算时间
TH0 = 0;
TL0 = 0; 
} 
void Timer1() interrupt 3  //PWM
{
	TL1 = 0x9C;		//设置定时初值
	TH1 = 0xFF;		//设置定时初值
	Counter++;
	Counter%=100;	//计数值变化范围限制在0~99
	if(Counter<Compare)	//计数值小于比较值
	{
		ENA=1;
		ENB=1;//输出1
	}
	else				//计数值大于比较值
	{
		ENB=0;
		ENA=0;		//输出0
	}
}

