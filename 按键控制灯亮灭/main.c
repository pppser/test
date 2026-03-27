#include "Delay.h"
#include <REGX52.H>
void main()
{
	
	while(1)
	{				
		if(P3_1==0)
		{	
			Delay(20);
			while(P3_1==0);
			Delay(20);
			P2_1=~P2_1;
			
			
		}
	}	
}