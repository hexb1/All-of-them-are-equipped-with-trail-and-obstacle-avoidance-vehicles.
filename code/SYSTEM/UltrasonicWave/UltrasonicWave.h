#ifndef __UltrasonicWave_H
#define	__UltrasonicWave_H

#include "sys.h"
#include "usart.h"
#include "timer.h"
#include "delay.h"


/*这里宏定义防抄*/
#define	TRIG_PORT      GPIOC		//TRIG   触发测距信号（输入）    
#define	ECHO_PORT      GPIOC		//ECHO 
#define	TRIG_PIN       GPIO_Pin_0   //TRIG       
#define	ECHO_PIN       GPIO_Pin_1	//ECHO   

void UltrasonicWave_Configuration(void);               //对超声波模块初始化
int UltrasonicWave_StartMeasure(void);                //开始测距，发送一个>10us的脉冲，然后测量返回的高电平时间

#endif

