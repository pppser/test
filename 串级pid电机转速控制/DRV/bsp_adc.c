/*
********************************************************************************************************
文件名：bsp_adc.c
功  能：adc的配置
备  注：
淘  宝：https://shop60670850.taobao.com
作  者：lilianhe
日  期: 2017-2-6
*********************************************************************************************************
*/

#include "bsp_sys.h"
#include "bsp_adc.h"


//***************************ADC初始化******************************//
//PC4： ADC12_IN14  电池电压 
//PC5:  ADC12_IN15  系统电压

void ADC_Config(void)
{
	ADC_InitTypeDef ADC_InitStructure; 
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC |RCC_APB2Periph_ADC1	, ENABLE );	  //使能ADC1通道时钟
 
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);                                    //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M

	//PC4/PC5 作为模拟通道输入引脚                         
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		                     //模拟输入引脚
	GPIO_Init(GPIOC, &GPIO_InitStructure);	

	ADC_DeInit(ADC1);  //复位ADC1 

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	                 //ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	                       //模数转换工作在单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	                 //模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  //转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	             //ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	                             //顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	                                 //根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

  
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	
	ADC_ResetCalibration(ADC1);	//使能复位校准   
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
	
	ADC_StartCalibration(ADC1);	 //开启AD校准
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束
}

//***************************ADC转换******************************//
//获得ADC值
//ch:通道值 0~15
u16 Get_Adc(u8 ch)   
{
  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_71Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			    
  
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}


//***************************获取系统电压*****************************//
//PC5:  ADC12_IN15  系统电压
//12位ADC  
float Get_Adc_BAT(void)
{
	u32 temp_val=0;
	float temp_val2=0;
	u8 t;
	for(t=0;t<3;t++)
	{
		temp_val+=Get_Adc(ADC_Channel_15);
		Delay_ms(1);
	}
		temp_val = temp_val/3;
		temp_val2 = (float)((temp_val*3.3)/4095)*2;
	
	return temp_val2;
} 

//***************************获取电池电压******************************//
//PC4:  ADC12_IN14  电池电压
float Get_Adc_SYS(void)
{
	u32 temp_val=0;
	float temp_val2=0;
	u8 t;
	for(t=0;t<3;t++)
	{
		temp_val+=Get_Adc(ADC_Channel_14);
		Delay_ms(1);
	}
	temp_val = temp_val/3;
	temp_val2 = (float)((temp_val*3.3)/4095)*11;//扩大2倍
	
	return temp_val2;
} 

