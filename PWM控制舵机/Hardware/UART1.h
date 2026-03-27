#ifndef __UART1_H__
#define __UART1_H__


#define EXTIx_IRQn                USART1_IRQn
#define USARTx                    USART1
#define USARTx_CLK                RCC_APB2Periph_USART1
        
#define USARTx_RX_CLK             RCC_APB2Periph_GPIOA
#define USARTx_RX_PORT            GPIOA
#define USARTx_RX_Pin             GPIO_Pin_10

#define USARTx_TX_CLK             RCC_APB2Periph_GPIOA
#define USARTx_TX_PORT            GPIOA
#define USARTx_TX_Pin             GPIO_Pin_9

void UART1_Init();
void ANO_TC_Datasend(signed long int *pst);


#endif
