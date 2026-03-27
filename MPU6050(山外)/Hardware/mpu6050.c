#include"i2c.h"
#include"mpu6050.h"


u8  Single_Write(unsigned char SlaveAddress, unsigned char REG_Address, unsigned char REG_data)		     
{
  	if(!I2C_Start())
	   return 0;
    I2C_SendByte(SlaveAddress);   //发送设备地址+写信号//I2C_SendByte(((REG_Address & 0x0700) >>7) | SlaveAddress & 0xFFFE);//设置高起始地址+器件地址 
  //  if(!I2C_WaitAck()){I2C_Stop(); return 0;}
	I2C_WaitAck();	
    I2C_SendByte(REG_Address);   //设置低起始地址      
    I2C_WaitAck();	
    I2C_SendByte(REG_data);
    I2C_WaitAck();   
    I2C_Stop(); 
    delay5ms();
	return 1;
}

u8 Single_Read(unsigned char SlaveAddress,unsigned char REG_Address)
{  
    u8 REG_data;     	
	I2C_Start();
    I2C_SendByte(SlaveAddress); //I2C_SendByte(((REG_Address & 0x0700) >>7) | REG_Address & 0xFFFE);//设置高起始地址+器件地址 
    I2C_WaitAck();
	I2C_SendByte((u8) REG_Address);   //设置低起始地址      
    I2C_WaitAck();
    I2C_Start();
	I2C_SendByte(SlaveAddress+1);
    I2C_WaitAck();
    REG_data= I2C_RadeByte();
    I2C_NoAck();
    I2C_Stop();
	return REG_data;

}
void Init_MPU6050(void)
{
//	Single_Write(MPU6050_Addr,PWR_MGMT_1, 0x80);//复位
//	delay5ms();
	Single_Write(MPU6050_Addr,PWR_MGMT_1, 0x00);
    delay5ms();	//解除休眠状态
	Single_Write(MPU6050_Addr,SMPLRT_DIV, 0x07);
	delay5ms();//采样速率为	125Hz
	Single_Write(MPU6050_Addr,CONFIG, 0x06);
	delay5ms();	 //5Hz带宽，FS=1Kｈｚ
	Single_Write(MPU6050_Addr,GYRO_CONFIG, 0x18);
	delay5ms(); //陀螺仪检测范围2000度/秒  ，16.4LSB
	Single_Write(MPU6050_Addr,ACCEL_CONFIG, 0x08);
	delay5ms();  //加速器检测范围4G
}

short getAccX(void)
{
	short AccX = 0;
	char AccXH = 0 , AccXL = 0;

	AccXH = Single_Read( MPU6050_Addr, ACCEL_XOUT_H );
	AccXL = Single_Read( MPU6050_Addr , ACCEL_XOUT_L );

	AccX = (AccXH<<8)|AccXL;

	return AccX;
}

short getAccY(void)
{
	short AccY = 0;
	char AccYH = 0 , AccYL = 0;

	AccYH = Single_Read( MPU6050_Addr, ACCEL_YOUT_H );
	AccYL = Single_Read( MPU6050_Addr, ACCEL_YOUT_L );

	AccY = (AccYH<<8)|AccYL;

	return AccY;
}

short getAccZ(void)
{
	short AccZ = 0;
	char AccZH = 0 , AccZL = 0;

	AccZH = Single_Read( MPU6050_Addr , ACCEL_ZOUT_H );
	AccZL = Single_Read( MPU6050_Addr, ACCEL_ZOUT_L );

	AccZ = (AccZH<<8)|AccZL;

	return AccZ;
}

short getGyroX(void)
{
	short GyroX = 0;
	char GyroXH = 0 , GyroXL = 0; 
	
	GyroXH = Single_Read( MPU6050_Addr, GYRO_XOUT_H );
	GyroXL = Single_Read( MPU6050_Addr , GYRO_XOUT_H );
	
	GyroX = (GyroXH<<8)|GyroXL;
	
	return GyroX;	
}

short getGyroY(void)
{
   	short GyroY = 0;
	char GyroYH = 0 , GyroYL = 0; 
	
	GyroYH = Single_Read( MPU6050_Addr , GYRO_YOUT_H );
	GyroYL = Single_Read( MPU6050_Addr , GYRO_YOUT_H );
	
	GyroY = (GyroYH<<8)|GyroYL;
	
	return GyroY;	
}

short getGyroZ(void)
{
   	short GyroZ = 0;
	char GyroZH = 0 , GyroZL = 0; 
	
	GyroZH = Single_Read( MPU6050_Addr , GYRO_ZOUT_H );
	GyroZL = Single_Read( MPU6050_Addr , GYRO_ZOUT_H );
	
	GyroZ = (GyroZH<<8)|GyroZL;
	
	return GyroZ;	
}

short getTemperature(void)
{
 	short temperature = 0;
	char temperatureH = 0 , temperatureL = 0;

	temperatureH = Single_Read( MPU6050_Addr , TEMP_OUT_H );
	temperatureL = Single_Read( MPU6050_Addr , TEMP_OUT_L );

	temperature = (temperatureH<<8)|temperatureL;

	return temperature;
}

void delay5ms(void)
{
		
   u16 i=1000;  
   while(i) 
   { 
     i--; 
   }  
}

