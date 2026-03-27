#include "stm32f10x.h"                  // Device header

void ADC1_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 | RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AIN ;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1 ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz ;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);// ADC周期 为72/6=12MHz 
	
	ADC_DeInit(ADC1);//复位
	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode= ADC_Mode_Independent; //ADC 工作模式:独立模式
	ADC_InitStructure.ADC_ScanConvMode= DISABLE; //AD 单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode= DISABLE; //AD 单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv= ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign= ADC_DataAlign_Right; //ADC 数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel= 1; //顺序进行规则转换的 ADC 通道的数目 1
	ADC_Init(ADC1,&ADC_InitStructure);
	
	ADC_Cmd(ADC1, ENABLE);
	
	ADC_ResetCalibration(ADC1);//校准
	while(ADC_GetResetCalibrationStatus(ADC1)); //等待复位校准结束
	ADC_StartCalibration(ADC1);//校准
	while(ADC_GetCalibrationStatus(ADC1)); //等待校 AD 准结束

}

uint16_t ADC_Get()
{
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_1Cycles5);//采样时间为1.5个ADC周期，，最后总转换时间为:采样时间+12.5个ADC周期(12位采样)
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);//软件转换启动功能
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束,第二个参数是结束标志位(有看门狗,进入中断等)
	return ADC_GetConversionValue(ADC1); //返回最近一次 ADC1 规则组的转换结果
}

