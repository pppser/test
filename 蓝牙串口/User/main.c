#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "UART1.h"
u8 res;
int main(void)
{
	OLED_Init();
	UART1_Init();

	while (1)
	{
		OLED_ShowNum(1,1,res,8);
		OLED_ShowChar(2,1,res);
		Delay_ms(1000);
	}
}

void USART1_IRQHandler()//可以为USARTx_IRQHandler
{
//	u8 res;  //在开头定义了,如果在这里定义会无法在主函数用这个变量
	if(USART_GetITStatus(USARTx,USART_IT_RXNE))//判断是否为因为接受而进入的中断
	{
		res=USART_ReceiveData(USARTx);  //接受数据
		USART_SendData(USARTx,res);     //发送数据
	}
}
