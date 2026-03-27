#include "stm32f10x.h"                  // Device header
#include "bsp_nvic.h"
#include "encoder.h"
#include "delay.h"
#include "bsp_GPIO.h"

#include "stdio.h"
#include "motor.h"
#include "UART3.h"
#include "UART1.h"
#include "oled.h"
#include "AD.h"
#include "PID.h"
//***************************设置全局变量***************************//

int TTT,TTT1,TT[4],TT_l[4];

uint8_t a;
uint16_t AD_R=0;
int encoder_speed2=0;//减速箱输出轴转速 RPM
uint16_t res=6;
uint16_t ADD;
int lGaol=900,cGaol;
int Result_l;
int Re;
uint16_t tt=0,t1;

u8 times_l=1,times_c=0;
uint16_t *Res;
uint8_t Serial_RxPacket_t[2];


//extern float Integral_l,Integral_c;
void UASRT_SendByte(u8 Data);
int Max_Min(int* TT);
//*****************************************************************//

/**
  * @brief  主函数
  * @param  无  
  * @retval 无
  */
int main(void)
 {	
//***************************设置局部变量***************************//
	ADD=AD_R;
	u8 sign;

	uint8_t time_count=0;
	uint8_t str[50];
	uint16_t ttemp;
	int Speed=19;	//最大	200	

//*****************************************************************//
	
//*****************************系统初始*****************************//
	
	
	Encoder_Init_TIM4(0xffff,0);    //第二个参数0or71    //TIM2编码器初始化
	Delay_Init(72);        //滴答时钟初始化
	NVIC_Config();
	LED_GPIO_Config();     //LED初始化
	
	Motor_Init();
	UART3_Init();//fa
	UART1_Init();//shou
	OLED_Init();
	AD_Init();
	Timer2_Init();



//*****************************************************************//
	
//*****************************显示界面*****************************//

	
	OLED_ShowString(1,1, "lGAOL:       RPM");//显示系统电压：5V
	OLED_ShowString(2,1, "cGAOL:      mA");//显示电池电压
	OLED_ShowString(3,1, "LUNZ:        PRM");//电机转速
	OLED_ShowString(4,1, "CUR:        mA");//轮子转速
	Delay_ms(10);
	

	//Motor_SetSpeed(Speed);
//*****************************************************************//
	encoder_speed2=0 ;

	while (1)
	{

		

		time_count++;
    //************************转速测量及显示*************************//
		if(time_count>=1)
    {	
			OLED_ShowNum(3,6,encoder_speed2,6);
			time_count=0;
		}
		

		/*************判断目标对象**************/
		if(res==1)
		{
			sign=1;
		}
		else if(res==2)
		{
			sign=2;
		}
		if(sign==1 && res!=1 && res!=2)
		{
			OLED_ShowNum(2,6,res,4);
			cGaol=res;
			lGaol=0;
		}
		else if(sign==2 && res!=1 && res!=2)
		{
			Serial_RxPacket_t[1]=Serial_RxPacket[0];
	    Serial_RxPacket_t[0]=Serial_RxPacket[1];
			lGaol=*(uint16_t *)Serial_RxPacket_t;
			
			cGaol=0;
			OLED_ShowNum(1,6,lGaol,4);
		}

		/****************/

		
		
		
		/*************判断目标对象**************/
		OLED_ShowNum(4, 5, (ADD), 4);
		
	  UASRT_SendByte(0x03);
	  UASRT_SendByte(~0x03);
		UASRT_SendByte(TTT1);//滤波后的转速
		UASRT_SendByte(TTT1>>8);
		UASRT_SendByte((uint16_t)AD_R);
		UASRT_SendByte((uint16_t)AD_R>>8);
		UASRT_SendByte((uint16_t)encoder_speed2);
		UASRT_SendByte((uint16_t)encoder_speed2>>8);	
		UASRT_SendByte((uint16_t)Result_l);
		UASRT_SendByte((uint16_t)Result_l>>8);
		UASRT_SendByte((uint16_t)tt*2);       //
		UASRT_SendByte((uint16_t)tt*2>>8);   //
			

		//////////////////////////		
	  UASRT_SendByte(~0x03);
  	UASRT_SendByte(0x03);  
		//*****************..********************************//
 	}	
}

void UASRT_SendByte(u8 Data)
{
	USART_SendData(USART3,Data);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TC)!=SET);//等待发送结束
}
void TIM2_IRQHandler(void)  //PID函数
{    
	
	if(TIM_GetFlagStatus(TIM2,TIM_FLAG_Update)==SET)//?????ms定时中断
	{   
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);   //===清除定时器1中断标志位	 
		ADD=AD_GetValue();
		if(ADD>40)AD_R=ADD;
		t1+=AD_R;
		if(cGaol==0)Re=PID_Run_c(AD_R,Result_l);
		else Re=PID_Run_c(AD_R,cGaol);
		Motor_SetSpeed(Re);//最后一个位置换成Result_l

		if(times_l%5==0) //5次一进
		{
			//tt=t1;
			TT_l[TTT]=t1;
			t1=0;
			encoder_speed2=Read_Encoder_TIM4();                                         //===按键控制目标值
			Result_l=PID_Run_l(encoder_speed2,lGaol);
			TT[TTT]=encoder_speed2;
			TTT++;			
		}
		if (times_l>=20)
		{
			TTT1=Max_Min(TT);
			tt=Max_Min(TT_l);
			TTT=0;
			times_l=0;
		}
		times_l++;
		
	}       	  
} 

/*********************************************END OF FILE**********************/
int Max_Min(int* TT)//滤波
{
	int temp,Average;;
	for (int i=0;i<3;i++)
	{
		for(int j=0;j<3-i;j++)
		{
			if (TT[j]>TT[j+1])
			{
				temp=TT[j];
				TT[j]=TT[j+1];
				TT[j+1]=temp;
			}
		}
	}
	for (int i=0;i<4;i++)
	{
		Average+=TT[i];
	}
	Average/=4;
	if((Average-TT[0])>(TT[3]-Average)) return (TT[1]+TT[2]+TT[3])/3;
	else return (TT[1]+TT[2]+TT[0])/3;
}
	