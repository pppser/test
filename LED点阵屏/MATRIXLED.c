#include <REGX52.H>
#include "Delay.h"
sbit PCK=P3^5;
sbit SCK=P3^6;
sbit SER=P3^4;

void _74HC595_WriteByte(unsigned char Byte)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		SER=Byte&(0x80>>i);
		SCK=1;
		SCK=0;
	}
	PCK=1;
	PCK=0;
	
}
void MatrixLED_Init()
{
	PCK=0;
	SCK=0;
}
/**
	* @brief LED显示数据
	*	@param Byte：一列里显示什么
	* @param Column：在哪一列显示
	*/
void MatrixLED_Show(unsigned char Byte,Column)
{
	_74HC595_WriteByte(Byte);
	P0=~(0x80>>Column);
	Delay(1);
	P0=0xFF;
}