#include "stm32f10x.h"                  // Device header
#include "UART1.h"
	
uint8_t Serial_RxPacket[2];	//FF 01 02 FE
uint8_t Serial_RxFlag;
extern uint16_t res;

void UART1_Init()
{
	RCC_APB2PeriphClockCmd(USARTx_RX_CLK | USARTx_TX_CLK | USARTx_CLK,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate=9600 ;    //波特率 
	USART_InitStructure.USART_HardwareFlowControl=USART_WordLength_8b  ;
	USART_InitStructure.USART_Mode=USART_Mode_Rx ;//模式选择
	USART_InitStructure.USART_Parity=USART_Parity_No ;
	USART_InitStructure.USART_StopBits=USART_StopBits_1 ;
	USART_InitStructure.USART_WordLength=USART_WordLength_8b ;
	USART_Init(USARTx,&USART_InitStructure);
	
	GPIO_InitTypeDef GPIO_InitStructure; 
	//GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;//   TX  A9 要接在RX上
	//GPIO_InitStructure.GPIO_Pin=USARTx_TX_Pin ;
	//GPIO_InitStructure.GPIO_Speed=GPIO_Speed_10MHz;
	//GPIO_Init(USARTx_TX_PORT,&GPIO_InitStructure);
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

void USART1_IRQHandler(void)
{
	static uint8_t RxState = 0;
	static uint8_t pRxPacket = 0;
	
	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
	{
		res = USART_ReceiveData(USART1);
		
		if (RxState == 0)
		{
			if (res == 0xFF)
			{
				RxState = 1;
				pRxPacket = 0;
			}
		}
		else if (RxState == 1)
		{
			Serial_RxPacket[pRxPacket] = res;
			pRxPacket ++;
			if (pRxPacket >= 4)
			{
				RxState = 2;
			}
		}
		else if (RxState == 2)
		{
			if (res == 0xFE)
			{
				RxState = 0;
				Serial_RxFlag = 1;
			}
		}
		
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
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
