#include "motor.h"


//8------PB7
//9------PB8
//10-----PB9
//11-----PA4

//定时器	通道1	通道2	通道3	通道4
//TIM4	PB6	    PB7	    PB8	    PB9


void TIM4_PWM_Init(unsigned short arr,unsigned short psc)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB , ENABLE);  //使能GPIO外设时钟使能   
	
    GPIO_InitStructure.GPIO_Pin = LEFT_MOTOR_GO;         //左电机方向控制 PB7
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 	
	GPIO_Init(LEFT_MOTOR_GO_GPIO, &GPIO_InitStructure);  
	
	GPIO_InitStructure.GPIO_Pin = LEFT_MOTOR_PWM;         //左电机PWM控制 PB8
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 	   //复用推挽输出
	GPIO_Init(LEFT_MOTOR_PWM_GPIO, &GPIO_InitStructure);  
		
    GPIO_InitStructure.GPIO_Pin = RIGHT_MOTOR_GO;       //右电机方向控制  PA4
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		
	GPIO_Init(RIGHT_MOTOR_GPIO, &GPIO_InitStructure); 
	
	GPIO_InitStructure.GPIO_Pin = RIGHT_MOTOR_PWM;       //右电机PWM控制  PB9
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 	   //复用推挽输出
	GPIO_Init(RIGHT_MOTOR_PWM_GPIO, &GPIO_InitStructure);  
	

	TIM_TimeBaseStructure.TIM_Period = arr - 1; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	 80K
	TIM_TimeBaseStructure.TIM_Prescaler =psc - 1; //设置用来作为TIMx时钟频率除数的预分频值  不分频
	TIM_TimeBaseStructure.TIM_ClockDivision = 0; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure); //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2; //选择定时器模式:TIM脉冲宽度调制模式2
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_Pulse = 0; //设置待装入捕获比较寄存器的脉冲值 ccr
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性:TIM输出比较极性高
	TIM_OC3Init(TIM4, &TIM_OCInitStructure);  //根据TIM_OCInitStruct中指定的参数初始化外设TIMx
	TIM_OC4Init(TIM4, &TIM_OCInitStructure);  //根据TIM_OCInitStruct中指定的参数初始化外设TIMx
	
	TIM_CtrlPWMOutputs(TIM4,ENABLE);	//MOE 主输出使能	
  
	TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);  //CH1预装载使能	 
	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);  //CH1预装载使能
	
    TIM_ARRPreloadConfig(TIM4, ENABLE); //使能TIMx在ARR上的预装载寄存器

	TIM_Cmd(TIM4, ENABLE);  //使能TIM4  
}


void SetMotorSpeed(uint8_t ucChannel,int8_t cSpeed)
{
	u16 sPWM;

	if (cSpeed>=100)  cSpeed = 100;
	if (cSpeed<=-100) cSpeed = -100;
	
   	sPWM = 7200 - abs(cSpeed)*72;//将占空比定义在0~7200之间
	
	switch(ucChannel)
	{
		case 0://右轮
			TIM_SetCompare3(TIM4,sPWM);
			if (cSpeed>0) 	  
				RIGHT_MOTOR_GO_RESET;//PA4置0 右电机正转 L239d通过控制该引脚输出到H桥 
			else if(cSpeed<0) 
				RIGHT_MOTOR_GO_SET;	 //PA4置1 右电机反转
			break;
		case 1://左轮
		    TIM_SetCompare4(TIM4,sPWM); 
			if (cSpeed>0) 
				LEFT_MOTOR_GO_SET;	 //PB7置1 左电机反转
			else if (cSpeed<0)
				LEFT_MOTOR_GO_RESET; //PB7置0 左电机正转 //pwm2模式cnt>ccr有效
			break;			
	}
}

//----------------------------------运动函数--------------------------------
void hex_run(signed char speed,int time)  //前进函数
{
	int8_t f_speed = - speed;
	SetMotorSpeed(1,f_speed);//左轮   //为负数 
	SetMotorSpeed(0,speed);  //右轮   //为正数 
	delay_ms(time);			 
}

void hex_brake(int time) //刹车函数
{
	SetMotorSpeed(1,0);//左轮   //为0   
	SetMotorSpeed(0,0);//右轮   //为0
	LEFT_MOTOR_GO_RESET;//可防止速度过快刹不住车
	RIGHT_MOTOR_GO_RESET; //可防止速度过快刹不住车
	delay_ms(time);       
}

void hex_Left(signed char speed,int time) //左转函数
{
	SetMotorSpeed(1,0);//左轮     	//左轮不动
	SetMotorSpeed(0,speed);         //右轮为正
	delay_ms(time);                 //时间为毫秒  
}
void hex_Spin_Left(signed char speed,int time) //左旋转函数
{
	SetMotorSpeed(1,speed);//左轮       //左轮为正 左轮反转
	SetMotorSpeed(0,speed);            //右轮为正  右轮正转
	delay_ms(time);                    //时间为毫秒  
}
void hex_Right(signed char speed,int time)  //右转函数
{
	signed char f_speed = - speed;
	SetMotorSpeed(1,f_speed);//左轮     //左轮为负
	SetMotorSpeed(0,0);                 //右轮为0
	delay_ms(time);                   //时间为毫秒  

}
void hex_Spin_Right(signed char speed,int time) //右旋转函数
{
	signed char f_speed = - speed;
	SetMotorSpeed(1,f_speed);//左轮     //左轮为负
	SetMotorSpeed(0,f_speed);            //右轮为负
	delay_ms(time);                    //时间为毫秒  

}
void hex_back(signed char speed,int time) //后退函数
{
	signed char f_speed = - speed;
	SetMotorSpeed(1,speed);//左轮   //为正数
	SetMotorSpeed(0,f_speed);//右轮 //为负数
	delay_ms(time);                 //时间为毫秒  

}

void wait_break(void){
	hex_brake(1000);
	hex_brake(1000);
	hex_brake(1000);
	hex_run(50, 30);
}


