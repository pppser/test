/*
********************************************************************************************************
文件名：bsp_sys.c
功  能：初始化所有外设
备  注：
淘  宝：https://shop60670850.taobao.com
作  者：lilianhe
日  期: 2017-2-6
*********************************************************************************************************
*/

#include "bsp_sys.h"

void System_Init(void)
{	
	Delay_Init(72);        //滴答时钟初始化
	NVIC_Config();
	LED_GPIO_Config();     //LED初始化
	//USART1_Init(115200);   //串口初始化
	//OLED_Init();           //OLED初始
	//OLED_Clear();
  NRF24L01_Init();       //无线初始化
	ADC_Config();          //ADC初始化
	//MOTO_PWM_Init(100, 36);//PWM频率初始化20KHz
	//MOTO_GPIO_Config();    //电机驱动IO配置
	
}


