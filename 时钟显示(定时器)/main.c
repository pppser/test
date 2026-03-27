#include <REGX52.H>
#include "Delay.h"
#include "LCD1602.h"
#include "Timer0.h"

unsigned char Hour=21,Min=53,Sec=0;
void main()
{
	Timer0Init();
	LCD_Init();
	while(1)
	{
		LCD_ShowNum(2,1,Hour,2);
		LCD_ShowNum(2,4,Min,2);
		LCD_ShowNum(2,7,Sec,2);
	}
}	

void Timer0() interrupt 1
{
	
	static unsigned int T0count=0;
	TL0=64535%256;
	TH0=64535/256;
	T0count++;
	if(T0count>=1000)
	{
		T0count=0;
		Sec+=1;
		if(Sec>=60)
		{
			Sec=0;
			Min+=1;
			if(Min>=60)
			{
				Hour+=1;
				Min=0;
				if(Hour>=60)
				{
					Hour=0;
				}
			}
		}
	}
}