#include <regx52.h>

sbit ENA=P1^1;
sbit ENB=P1^2;
sbit EN1=P1^7;
sbit EN2=P1^4;
sbit EN3=P1^5;
sbit EN4=P1^6;
unsigned char Counter,Compare;	//计数值和比较值，用于输出PWM

void run()
{
	EN1=1;
	EN2=0;
	EN3=1;
	EN4=0;
	Compare=50;
	ENA=1;
	ENB=1;
}
void stop ()
{
	Compare=1;
}
void back ()
{
	EN1=0;
	EN2=1;
	EN3=0;
	EN4=1;
	Compare=15;
}