#include "main.h"
void function_init(void){
	delay_init();	 
	uart_init(115200);
	beep_init();
	RFID_Init();
	TIM4_PWM_Init(7200, 1);
	IRSearchInit();
	TIM3_Init(1000, 72);
	Timerx_Init(5000, 7200);
	UltrasonicWave_Configuration();
	TIM5_PWM_Init(10000, 144);
}

int main(void)
{  
	int Q_temp,L_temp,R_temp;
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	function_init();
	hex_brake(500);	
	while(1)
	{	
		/*×èÈû*/
		if(Flag.search_run_flag){
            Flag.search_run_flag = 0;
            IC_test();
        }
		if(Flag.ultra_flag){
			Flag.ultra_flag = 0;
			sever_task(&Q_temp, &L_temp, &R_temp);
		}
		
	}
}


