#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "math.h" //只是针对Deal函数里的三角函数定义的，不用可以删除
#include "mpu6050.h"
#include "UART1.h"
#include "Timer.h"
#include "i2c.h"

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
signed long int send_d[6]={0,0,0,0,0,0};
int16_t AX, AY, AZ, GX, GY, GZ;			//?????????????
uint8_t ID;

int temp=0,temp1=0;

void Deal();
int times_l=0;
int main(void)
{
	
	MPU6050_Init();
  /*Init_MPU6050();*/
	PWM_Init();
  UART1_Init();
	Timer3_Init();
	while (1)
	{
		//MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);		//??MPU6050???
		ID = MPU6050_GetID();
		send_d[0]=AX;
		send_d[1]=temp++;
		send_d[2]=ID;
	  send_d[3]=temp1;

		ANO_TC_Datasend((signed long int *)send_d);
		Angle_Change(10); 
	}
}

void TIM3_IRQHandler(void)  //PID函数20ms
{    
	
	if(TIM_GetFlagStatus(TIM3,TIM_FLAG_Update)==SET)//?????ms定时中断
	{   
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);   //===清除定时器1中断标志位	 
		
		//Deal();
		temp1++;
		//if(cGaol==0)Re=PID_Run_c(AD_R,Result_l);
		//else Re=PID_Run_c(AD_R,cGaol);
		//Motor_SetSpeed(Re);//最后一个位置换成Result_l

		if(times_l%5==0) //5次一进
		{
			
			                                        //===按键控制目标值
			//Result_l=PID_Run_l(encoder_speed2,lGaol);
			times_l=0;
		}
		times_l++;
		
	}       	  
} 
void Deal()
{MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
	/*Gyro_x=getGyroX();  	   //X轴数据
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
	
	temp_c=TempC/340.0+36.25;*/
}