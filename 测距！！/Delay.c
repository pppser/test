#include  <intrins.h>
void Delay(unsigned int x)		//@11.0592MHz
{
	while(x)
	{
		unsigned char i, j;

		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	x--;
	}
	
}

void Delay12us()		//@11.0592MHz
{
	unsigned char i;

	i = 3;
	while (--i);
}
