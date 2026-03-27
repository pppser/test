#include "stm32f10x.h"                  // Device header
#include "UART1.h"

void UART1_Init()
{
	RCC_APB2PeriphClockCmd(USARTx_RX_CLK | USARTx_TX_CLK | USARTx_CLK,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate=9600 ;    //波特率 
	USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None ;
	USART_InitStructure.USART_Mode=USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_Parity=USART_Parity_No ;
	USART_InitStructure.USART_StopBits=USART_StopBits_1 ;
	USART_InitStructure.USART_WordLength=USART_WordLength_8b ;
	USART_Init(USARTx,&USART_InitStructure);
	
	GPIO_InitTypeDef GPIO_InitStructure; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;//   TX  A9 要接在RX上
	GPIO_InitStructure.GPIO_Pin=USARTx_TX_Pin ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;
	GPIO_Init(USARTx_TX_PORT,&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; // RX  A10   要接在TX上
	GPIO_InitStructure.GPIO_Pin=USARTx_RX_Pin ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;
	GPIO_Init(USARTx_RX_PORT,&GPIO_InitStructure);
	
	USART_Cmd(USARTx,ENABLE);
	//下面是中断
	USART_ITConfig(USARTx,USART_IT_RXNE,ENABLE);//选择触发中断的方式(有很多种类)---现在是开启接受中断
	
	//NVIC 配置(在核心文件里不需要时钟使能)
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断通道(优先级)
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel=EXTIx_IRQn ;//中断的通道指定
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE ;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=1 ;//优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=1 ;//优先级
	NVIC_Init(&NVIC_InitStruct);
	
}

/**
void USART1_IRQHandler()//可以为USARTx_IRQHandler
{
//	u8 res;  //在开头定义了,如果在这里定义会无法在主函数用这个变量
	if(USART_GetITStatus(USARTx,USART_IT_RXNE))//判断是否为因为接受而进入的中断
	{
		res=USART_ReceiveData(USARTx);  //接受数据
		USART_SendData(USARTx,res);     //发送数据
	}
}
*/
