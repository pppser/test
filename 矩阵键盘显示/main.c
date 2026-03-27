#include <REGX52.H>
#include "Delay.h"
#include "Nixie.h"
#include "MatrixKey.h"

void main()
{
	while(1)
	{
		unsigned char KeyNum=MatrixKey();
		unsigned char tem;

		if(KeyNum)
		{
			tem=KeyNum;
		}
		Nixie(1,tem);
	}
}