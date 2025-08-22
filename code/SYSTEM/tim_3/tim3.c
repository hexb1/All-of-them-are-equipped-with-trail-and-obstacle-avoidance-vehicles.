#include "tim3.h"

volatile car_status Flag = {0};

void TIM3_Init(u16 arr, u16 psc)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = arr - 1;
    TIM_TimeBaseStructure.TIM_Prescaler = psc - 1;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

	NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM3, ENABLE);
}    

void TIM3_IRQHandler(void)
{
	static vu16 counter = 0;
	
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
		counter++;
		if(counter % 100 == 0){
			Flag.ic_test_flag = 1;
			counter = 0;
		}
		
		if(counter % 20 == 0){
			Flag.search_run_flag = 1;	
		}
		
		if(counter % 80 == 0){
			Flag.ultra_flag = 1;
		}
		
		if (Flag.ic_test_flag){
            Flag.ic_test_flag = 0;
            SearchRun();
        }
			
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}


