#ifndef __PID_H__
#define __PID_H__

typedef struct
{
	float Set;//设定值
	float Kp; //比例系数
	float Ki; //积分系数
	float Kd; //微分系数
	float Integral;//积分值
	float Lasterror;//上一次误差
	float Result;//输出值
	float err;
}PID;

void PID_Run(PID *PID_InitStruct);
void PID_Init();

#endif
