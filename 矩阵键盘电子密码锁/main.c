#include "LCD1602.H"
#include <REGX52.H>
#include "Delay.h"
#include "MatrixKey.h"
unsigned int cout;
unsigned int	KeyNum;
unsigned int Password;
void main()
{
	

	LCD_Init();
	while(1)
	{
		KeyNum=MatrixKey();
    
		if(KeyNum)
		{
			if(KeyNum<10)
			{
				
				if(cout<4)
				{
					Password*=10;
					Password+=KeyNum;
					cout++;
				}
				LCD_ShowNum(2,1,Password,4);
			}
			if(KeyNum==10)
			{
				if(Password==1234)
				{
					LCD_ShowString(1,14,"OK");
					Password=0;
					cout=0;
				}
				else
				{
					LCD_ShowString(1,14,"ERR");
					Password=0;
					cout=0;
				}
			}
			if(KeyNum==11)
			{
				Password=0;
				cout=0;
			}
		}
		
	}
}