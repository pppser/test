#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "TIM2.h"

uint8_t count;

int main(void)
{
	OLED_Init();
  TIM2_Init();

	while (1)
	{
		OLED_ShowNum(1,1,count,5);
		OLED_ShowNum(2,1,TIM_GetCounter(TIM2),5);//读自动重装的值
	}
}


void TIM2_IRQHandler(void) //TIM2 中断
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET) //检查 TIM2 更新中断发生与否
	{
	  count++;
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update ); //清除 TIM2 更新中断标志
	}
}
