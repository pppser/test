#include <REGX52.H>
#include "LCD1602.H"
#include "Delay.h"
void main()
{	
	while(1)
	{
			
		LCD_ShowNum(2,1,1324l,6);
		Delay(2000);
		LCD_Init();
		LCD_ShowChar(1,1,'A');
		LCD_ShowString(1,3,"BCD");
	
		LCD_ShowNum(2,1,1234l,6);
		Delay(2000);

	}
}	
	