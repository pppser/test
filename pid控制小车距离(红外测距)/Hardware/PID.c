#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include "ADC.h"
void PID_Init()
{
	PID PID_InitStruct;
	PID_InitStruct.Kp=0.17;
	PID_InitStruct.Ki=0.2;
	PID_InitStruct.Kd=0.09;
	
	PID_InitStruct.Set=89;
	
	PID_InitStruct.Lasterror=0;
	PID_InitStruct.Integral=0;
}

void PID_Run(PID *PID_InitStruct)
{
	float err,Perr,Derr,ierr;
	
	PID_InitStruct->err=PID_InitStruct->Set-ADC_Get();
	
	Perr=PID_InitStruct->err;
	if (PID_InitStruct->err<80)
	{
		ierr+=PID_InitStruct->err;
		if (ierr<20 && ierr>-20)
		{
			PID_InitStruct->Integral=ierr;
		}
		else if (ierr > 0 )
		{
			PID_InitStruct->Integral=20;
		}
		else
		{
			PID_InitStruct->Integral=-20;
		}
	}
	Derr=err-PID_InitStruct->Lasterror;
	PID_InitStruct->Result=PID_InitStruct->Kp*Perr+PID_InitStruct->Ki*PID_InitStruct->Integral+PID_InitStruct->Kd*Derr;
	PID_InitStruct->Lasterror=PID_InitStruct->err;
}