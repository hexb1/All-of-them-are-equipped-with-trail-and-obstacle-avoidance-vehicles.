#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"
#include "sys.h"
#include "delay.h"

#define  BEEP PCout(3)
#define  BEEP_ON()  GPIO_SetBits(GPIOC,GPIO_Pin_3)
#define  BEEP_OFF() GPIO_ResetBits(GPIOC,GPIO_Pin_3)

void beep_init(void);
void beep_on(void);
void beep_off(void);
void beep_a(void);

#endif


