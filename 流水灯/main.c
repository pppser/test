#include <REGX52.H>
#include "Delay.h"
void main()
{
	
	unsigned char temp=0x01 ;
	
	while(1)
	{
		if(temp==0x00)
			temp=0x01;
		P2=~temp;
		Delay(500);
		temp=temp<<1;
		
		
		
	}
}