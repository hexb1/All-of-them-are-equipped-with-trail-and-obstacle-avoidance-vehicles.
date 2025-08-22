#ifndef __SERVER_H
#define __SERVER_H


#include "stm32f10x.h"   
#include "UltrasonicWave.h"
#include "delay.h"
#include "sys.h"
#include "motor.h"
#include "IRSEARCH.h"
#include "beep.h"
#include "IRSEARCH.h"


void sever_task(int *Q_temp, int *L_temp, int *R_temp);
void TIM5_PWM_Init(u16 arr,u16 psc);
void SetJointAngle(float angle);
int front_detection(void);
int left_detection(void);
int right_detection(void);


#endif 
