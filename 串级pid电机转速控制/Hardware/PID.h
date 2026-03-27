#ifndef __PID_H__
#define __PID_H__


void Timer2_Init(void);
int PID_Run_c(int In,int Set);
int PID_Run_l(int In,int Set);
#endif
