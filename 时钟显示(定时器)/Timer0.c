#include <REGX52.H>
void Timer0Init()
{
		

	TMOD&=0xF0;
	TMOD|=0x01;
	TL0=64535%256;
	TH0=64535/256;
	TF0=0;//
	TR0=1;//
	ET0=1;
	EA=1;
	PT0=0;

	
		
}	