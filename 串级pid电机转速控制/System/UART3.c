#include "stm32f10x.h"                  // Device header
#include "UART3.h"


void UART3_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB ,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate=9600 ;    //波特率 
	USART_InitStructure.USART_HardwareFlowControl=USART_WordLength_8b  ;
	USART_InitStructure.USART_Mode= USART_Mode_Tx;//模式选择 可收发同时
	USART_InitStructure.USART_Parity=USART_Parity_No ;
	USART_InitStructure.USART_StopBits=USART_StopBits_1 ;
	USART_InitStructure.USART_WordLength=USART_WordLength_8b ;
	USART_Init(USART3,&USART_InitStructure);
	
	GPIO_InitTypeDef GPIO_InitStructure; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;//   TX  B10 要接在RX上
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10 ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	//GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; // RX  B11   要接在TX上
	//GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11 ;
	//GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;
	//GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	USART_Cmd(USART3,ENABLE);
	//下面是中断

	
}

/**
void USART3_IRQHandler()//可以为USART3_IRQHandler
{
//	u8 res;  //在开头定义了,如果在这里定义会无法在主函数用这个变量
	if(USART_GetITStatus(USART3,USART_IT_RXNE))//判断是否为因为接受而进入的中断
	{
		res=USART_ReceiveData(USART3);  //接受数据
		USART_SendData(USART3,res);     //发送数据
	}
}
*/
