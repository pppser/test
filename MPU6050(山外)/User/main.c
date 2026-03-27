#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "mpu6050.h"
#include "i2c.h"
#include "Kalman_Filter.h"
#include "math.h" //只是针对Deal函数里的三角函数定义的，不用可以删除
#include "UART1.h"

s16 Gyro_x;
s16 Gyro_y;
s16 Gyro_z;
s16 Ayro_x;
s16 Ayro_y;
s16 Ayro_z;
s16 TempC;
float ag_x=0;
float  ax;
float  gx;
float ag_y=0;
float  ay;
float  gy;
float ag_z=0;
float  az;
float  gz;
float  temp_c;

u8 res;

void Deal();
void UASRT_SendByte(u8 Data);

int main(void)
{
	OLED_Init();
	
	OLED_ShowChar(1, 1, 'A');
  Soft_I2C_Init();
  Init_MPU6050();
	
	UART1_Init();
	while (1)
	{
		Deal();
		
		
		OLED_ShowNum(1,11,ag_x,4);
		OLED_ShowNum(2,1,ag_y,4);
		OLED_ShowNum(3,1,az,4);
		OLED_ShowNum(3,6,gz,4);
		OLED_ShowNum(3,11,Gyro_z,4);
		OLED_ShowNum(4,11,Ayro_z,4);
		OLED_ShowNum(4,1,ag_z,4);
		
	}
}

void Deal()
{
	Gyro_x=getGyroX();  	   //X轴数据
	Gyro_y=getGyroY();  	   //X轴数据
	Gyro_z=getGyroZ();  	   //X轴数据

  Ayro_x=getAccX();  	   //x轴数据 
  Ayro_y=getAccY();  	   //y轴数据 
	Ayro_z=getAccZ();  	   //z轴数据

	TempC=getTemperature();
	
  ax=atan(Ayro_x/sqrt(Ayro_z*Ayro_z+Ayro_y*Ayro_y))*180/3.14; // 好像可以注释掉
	ax=(Ayro_x - Ax_offset )*180.0/(Ax_Max-Ax_Min);
  gx=(Gyro_x-Gx_offset)*1.0/16.4;
  ag_x = ag_x + (((ax - ag_x)*1.755)+gx )*0.0285; 
	
  ay=atan(Ayro_y/sqrt(Ayro_z*Ayro_z+Ayro_x*Ayro_x))*180/3.14;  // 好像可以注释掉
	ay=(Ayro_y-Ay_offset )*180*1.0/(Ay_Max-Ay_Min);
  gy=(Gyro_y-Gy_offset)*1.0/16.4;
  ag_y = ag_y + (((ay - ag_y)*1.75)+gy )*0.0286; 
	
  az=atan(sqrt(Ayro_x*Ayro_x+Ayro_y*Ayro_y)/Ayro_z)*180/3.14;  // 好像可以注释掉
	az=(Ayro_z-Az_offset )*180*1.0/(Az_Max-Az_Min);
  gz=(Gyro_z-Gz_offset)*1.0/16.4;
  ag_z = ag_z + (((az - ag_z)*1.75)+gz )*0.0286;
	
	temp_c=TempC/340.0+36.25;
	 UASRT_SendByte(0x03);
	 UASRT_SendByte(~0x03);
	 UASRT_SendByte(Gyro_x);
	 UASRT_SendByte(Gyro_x>>8);
	 UASRT_SendByte(Ayro_x);
	 UASRT_SendByte(Ayro_x>>8);
	 UASRT_SendByte(~0x03);
	 UASRT_SendByte(0x03);
	 
}

//void USART1_IRQHandler()//???USARTx_IRQHandler
//{
////	u8 res;  //??????,???????????????????
//	if(USART_GetITStatus(USARTx,USART_IT_RXNE))//???????????????
//	{
//		res=USART_ReceiveData(USARTx);  //????
//		USART_SendData(USARTx,res);     //????
//	}
//}

void UASRT_SendByte(u8 Data)
{
	USART_SendData(USARTx,Data);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TC)!=SET);//等待发送结束
}
