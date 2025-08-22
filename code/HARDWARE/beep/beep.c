#include "beep.h"

void beep_init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

	GPIO_InitTypeDef GPIO_BEEP;
	GPIO_BEEP.GPIO_Mode	   = 	GPIO_Mode_Out_PP;
	GPIO_BEEP.GPIO_Pin     = 	GPIO_Pin_3;
	GPIO_BEEP.GPIO_Speed   = 	GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_BEEP);
}

void beep_on(void){
	GPIO_SetBits(GPIOC, GPIO_Pin_3);
}

void beep_off(void){
	GPIO_ResetBits(GPIOC, GPIO_Pin_3);
}

void beep_a(void){
	beep_on();
	delay_ms(100);
	beep_off();
	delay_ms(100);
}



