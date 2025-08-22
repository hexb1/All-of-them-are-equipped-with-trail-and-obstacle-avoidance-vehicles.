#ifndef __MOTOR_H_
#define __MOTOR_H_

#include "stm32f10x.h"
#include "Math.h"
#include "delay.h"              
#include <stdlib.h>
#include "beep.h"
#include "IRSEARCH.h"

void TIM4_PWM_Init(unsigned short arr,unsigned short psc);
void SetMotorSpeed(unsigned char ucChannel,signed char cSpeed);

void hex_run(signed char speed,int time);       //前进函数
void hex_brake(int time);               		//刹车函数
void hex_Left(signed char speed,int time);      //左转函数
void hex_Spin_Left(signed char speed,int time); //左旋转函数
void hex_Right(signed char speed,int time);     //右转函数
void hex_Spin_Right(signed char speed,int time);//右旋转函数
void hex_back(signed char speed,int time);      //后退函数


void wait_break(void);

/*LEFT*/
//8------PB7   
//9------PB8 


/*RIGHT*/
//10-----PB9
//11-----PA4


//电机驱动IO定义 
/* 
LEFT_MOTOR_GO	PB7				左电机方向控制
LEFT_MOTOR_PWM	PB8	TIM4_CH3	左电机PWM

RIGHT_MOTOR_GO	PA4 			右电机方向控制
RIGHT_MOTOR_PWM	PB9	TIM4_CH4	右电机电机PWM 
*/
 
#define LEFT_MOTOR_GO              GPIO_Pin_7
#define LEFT_MOTOR_GO_GPIO         GPIOB
#define LEFT_MOTOR_GO_SET          GPIO_SetBits(LEFT_MOTOR_GO_GPIO,LEFT_MOTOR_GO)
#define LEFT_MOTOR_GO_RESET        GPIO_ResetBits(LEFT_MOTOR_GO_GPIO,LEFT_MOTOR_GO)
								   
#define LEFT_MOTOR_PWM             GPIO_Pin_8
#define LEFT_MOTOR_PWM_GPIO        GPIOB
#define LEFT_MOTOR_PWM_SET         GPIO_SetBits(LEFT_MOTOR_PWM_GPIO,LEFT_MOTOR_PWM)
#define LEFT_MOTOR_PWM_RESET       GPIO_ResetBits(LEFT_MOTOR_PWM_GPIO,LEFT_MOTOR_PWM)

#define RIGHT_MOTOR_GO             GPIO_Pin_4
#define RIGHT_MOTOR_GPIO           GPIOA
#define RIGHT_MOTOR_GO_SET         GPIO_SetBits(RIGHT_MOTOR_GPIO,RIGHT_MOTOR_GO)
#define RIGHT_MOTOR_GO_RESET       GPIO_ResetBits(RIGHT_MOTOR_GPIO,RIGHT_MOTOR_GO)

#define RIGHT_MOTOR_PWM            GPIO_Pin_9
#define RIGHT_MOTOR_PWM_GPIO       GPIOB
#define RIGHT_MOTOR_PWM_SET        GPIO_SetBits(RIGHT_MOTOR_PWM_GPIO,RIGHT_MOTOR_PWM)
#define RIGHT_MOTOR_PWM_RESET      GPIO_ResetBits(RIGHT_MOTOR_PWM_GPIO,RIGHT_MOTOR_PWM)





#endif
