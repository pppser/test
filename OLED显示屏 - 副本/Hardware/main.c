#include <REGX52.H>
#include "Delay.h"
#include "Key.h"
#include "LCD1602.h"
#include <stdio.h>
sbit motor=P1^0;
unsigned char lcdbuf[1];
unsigned char keynum,counter,speed=0;
unsigned char flag=0;
unsigned char a=0,b=0;
unsigned char k=0;
int count=0,compare;
int speedset;
float speednow;
float bef=0,bbef=0;//上次采样值，上上次采样值
float errnow,errbef,errbbef;//本次偏差，上次偏差，上上次偏差
float erradd=0;
float xdata kp=0.2;
float xdata ki=0.3;
float xdata kd=0.1;
float change=0;
void main()
{
	T2MOD = 0;		//初始化模式寄存器
	T2CON = 0;		//初始化控制寄存器
	TL2 = 0xA4;		//设置定时初始值
	TH2 = 0xFF;		//设置定时初始值
	RCAP2L = 0xA4;		//设置定时重载值
	RCAP2H = 0xFF;		//设置定时重载值
	TR2 = 1;		//定时器2开始计时
	ET2=1;
	TMOD=0X15;//T0计数T1计时
	TR0=1;
	TR1=1;
	TH0=0;
	TL0=0;
	TL1 = 0x00;		//设置定时初始值
	TH1 = 0x28;		//设置定时初始值
	TF0=0;TF1=0;
	ET0=1;ET1=1;
	EA=1;
	LCD_Init();
	LCD_ShowNum(1,1,compare,3);
	LCD_ShowChar(1,3,'%');
	EA=1;
  LCD_ShowChar(2,6,'r');
  LCD_ShowChar(2,7,'/');
	LCD_ShowChar(2,8,'s');
	while(1)
	{
		LCD_ShowNum(1,13,compare,3);
		keynum=Key();
		if(k==0)
		{
			if(keynum==1)
			{
				speed++;
				speed%=4;
			}	
			if(speed==0)
				compare=0;
			if(speed==1)
				compare=25;
			if(speed==2)
				compare=30;
			if(speed==3)
				compare=35;
		}
  	LCD_ShowNum(1,1,compare,3);
		if(keynum==2)
	  {
			compare+=2;
			if(a==0)
			{
				compare=18;
			}
			k=1;
			a++;
			a%=5;
		}
		if(a==1)
		{
			speedset=15;
			LCD_ShowNum(1,7,15,2);
			LCD_ShowChar(1,9,'r');
			LCD_ShowChar(1,10,'/');
			LCD_ShowChar(1,11,'s');
		}
		if(a==2)
		{
			speedset=20;
			LCD_ShowNum(1,7,20,2);
			
		}
		if(a==3)
		{
			speedset=25;
			//compare=22;
			LCD_ShowNum(1,7,25,2);

		}
		if(flag==1)
		{
			speednow=10*(float)count/9;
			sprintf(lcdbuf,"%0.2f",speednow);
			//TR0=1;TR1=1;
			LCD_ShowString(2,1,lcdbuf);
			LCD_ShowChar(2,9,'r');
			LCD_ShowChar(2,10,'/');
			LCD_ShowChar(2,11,'s');
			flag=0;
		}	
		if(k==1)
		{
			errnow=speedset-speednow;//增量式pid
			errbef=speedset-bef;
			errbbef=speedset-bbef;
			change=kp*(errnow-errbef)+ki*errnow+kd*(errnow-2*errbef+errbbef);
			compare=compare+change;
			if(compare>30)
			{
				compare=30;//设置最大输出
			}
			if(compare<15)
			{
				compare=15;//设置最小输出
			}
			LCD_ShowNum(1,13,compare,3);
			bbef=bef;
			bef=speednow;
			
		}
		
		
	}
}	
void Timer2_Routine() interrupt 5//定时器2
{
  TL2 = 0xA4;		//设置定时初始值，100us
	TH2 = 0xFF;		//设置定时初始值	
	counter++;
	counter%=250;
	if(counter<compare)
	{
		motor=1;//ZHUAN
	}
	else
	{
		motor=0;//BUZHUAN
	}
}
void Timer1_Routine() interrupt 3//定时器1定时计算speednow
{
	TL1 = 0x00;		//5ms
	TH1 = 0xEE;		
	b++;
	if(b==5)
	{
		TR0=0;TR1=0;//关闭定时器
		count=TH0;
		count=count<<8;
		count+=TL0;
		b=0;
		flag=1;
		TH0=0;TL0=0;
		TR0=1;TR1=1;
	}

}
