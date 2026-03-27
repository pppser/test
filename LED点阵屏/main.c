#include <REGX52.H>
#include "Delay.h"
#include "MATRIXLED.H"

void main ()
{
	MatrixLED_Init();
	while(1)
	{
		unsigned char j;
		for(j=0;j<=8;++j)
		{
			MatrixLED_Show(0xAA,j);
		}
		j=0;
	}
}