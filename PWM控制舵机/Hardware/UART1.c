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

void UASRT_SendByte(u8 Data)
{
	USART_SendData(USARTx,Data);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TC)!=SET);//µÈ´ý·¢ËÍ½áÊø
}
/*
 *匿名科创上位机传输数据
 *
 */

void ANO_TC_Datasend(signed long int *pst)
{
    unsigned char _cnt=0;   unsigned char sum = 0;
    unsigned char data_to_send[23] = {0};         //发送缓存

    data_to_send[_cnt++] = 0xAA;
    data_to_send[_cnt++] = 0xAA;
    data_to_send[_cnt++] = 0x02;
    data_to_send[_cnt++] = 0;

    data_to_send[_cnt++]=(unsigned char)(pst[0]>>8);      //高8位
    data_to_send[_cnt++]=(unsigned char)pst[0];           //低8位
    data_to_send[_cnt++]=(unsigned char)(pst[1]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[1];
    data_to_send[_cnt++]=(unsigned char)(pst[2]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[2];
    data_to_send[_cnt++]=(unsigned char)(pst[3]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[3];
    data_to_send[_cnt++]=(unsigned char)(pst[4]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[4];
    data_to_send[_cnt++]=(unsigned char)(pst[5]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[5];

    /*传太多有问题，此处屏蔽
    data_to_send[_cnt++]=(unsigned char)(pst[6]>8);
    data_to_send[_cnt++]=(unsigned char)pst[6];
    data_to_send[_cnt++]=(unsigned char)(pst[7]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[7];
    data_to_send[_cnt++]=(unsigned char)(pst[8]>>8);
    data_to_send[_cnt++]=(unsigned char)pst[8];
    */

    data_to_send[3] = _cnt-4;

    sum = 0;

    for(unsigned char i=0;i<_cnt;i++)
    {
        sum += data_to_send[i];
    }
    data_to_send[_cnt++] = sum;
    for(unsigned char i=0;i<_cnt;i++)
    {
      //  uart_write_byte(uart_x, data_to_send[i]);
			UASRT_SendByte(data_to_send[i]);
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
