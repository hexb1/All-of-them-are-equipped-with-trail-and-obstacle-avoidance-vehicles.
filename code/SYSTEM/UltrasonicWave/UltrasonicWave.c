#include "UltrasonicWave.h"

/*
 * 函数名：UltrasonicWave_Configuration
 * 描述  ：超声波模块的初始化
 * 输入  ：无
 * 输出  ：无	
 PC0
 PC1
 */
 
void UltrasonicWave_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;	
	EXTI_InitTypeDef EXTI_InitStructure;
 	NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_AFIO, ENABLE);
															 /*这里宏定义防抄*/
    GPIO_InitStructure.GPIO_Pin = TRIG_PIN;					 //PC0接Echo 回波信号（输出）
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  		 //设为推挽输出模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	         
    GPIO_Init(TRIG_PORT, &GPIO_InitStructure);	      		 //初始化外设GPIO 
    
    GPIO_InitStructure.GPIO_Pin = ECHO_PIN;				   	 //PC1接Trig 触发测距信号（输入）
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;		 	 //设为输入
    GPIO_Init(ECHO_PORT,&GPIO_InitStructure);				 //初始化GPIOC
	
 	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource1);

 	EXTI_InitStructure.EXTI_Line = EXTI_Line1;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;	
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;   //检测上升沿
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);		                     //根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器
		
			
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;		 //使能按键所在的外部中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;//抢占优先级2 
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;		 //子优先级2 
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			 //使能外部中断通道
    NVIC_Init(&NVIC_InitStructure);  	                     //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器
}


float UltrasonicWave_Distance;      //计算出的距离  

//------------------------通道1中断函数---------------------------------------------
void EXTI1_IRQHandler(void)
{
	delay_us(10);		                      									 //延时10us
	if(EXTI_GetITStatus(EXTI_Line1) != RESET)
	{
			TIM_SetCounter(TIM2,0);
			TIM_Cmd(TIM2, ENABLE);                                       		 //开启时钟
			
			while(GPIO_ReadInputDataBit(ECHO_PORT,ECHO_PIN));	           		 //PC1等待低电平 上升沿开始测距 
			
			TIM_Cmd(TIM2, DISABLE);			                                	 //定时器2失能
			UltrasonicWave_Distance=TIM_GetCounter(TIM2)*5*34/200.0;			 //计算距离&&UltrasonicWave_Distance<150
			
			EXTI_ClearITPendingBit(EXTI_Line1);  								 //清除EXTI1线路挂起位
	}
}


/*
 * 描述  ：开始测距，发送一个>10us的脉冲，然后测量返回的高电平时间
 */
int UltrasonicWave_StartMeasure(void)
{
    int u_temp;
	GPIO_SetBits(TRIG_PORT,TRIG_PIN); 		  //送>10US的高电平RIG_PORT,TRIG_PIN这两个在define中有?
    delay_us(20);		                      //延时20US
    GPIO_ResetBits(TRIG_PORT,TRIG_PIN);
	u_temp = UltrasonicWave_Distance*10;
	return u_temp;
	
}

