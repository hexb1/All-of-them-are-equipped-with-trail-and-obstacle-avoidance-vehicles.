#ifndef _TIM_3_H
#define _TIM_3_H

#include "sys.h"
#include "IRSEARCH.h"
#include "usart.h"	
#include "timer.h"
#include "UltrasonicWave.h"
#include "beep.h"
#include "Server.h"


typedef struct{
	vu8 ic_test_flag;//rfid
	vu8 search_run_flag;	//ir
	vu8 ultra_flag;
}car_status;

extern volatile car_status Flag;

void TIM3_Init(u16 arr, u16 psc);


#endif

