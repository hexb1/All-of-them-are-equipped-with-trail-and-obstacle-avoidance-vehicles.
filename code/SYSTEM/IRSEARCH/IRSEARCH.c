#include "IRSEARCH.h"

char ctrl_comm = COMM_STOP;//控制指令
char ctrl_comm_last = COMM_STOP;//上一次的指令

/*
右循迹	SEARCH_R_PIN	PA7
左循迹	SEARCH_L_PIN	PB0
*/

void IRSearchInit(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB , ENABLE);

	GPIO_InitStructure.GPIO_Pin = SEARCH_R_PIN;//配置使能GPIO管脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//配置GPIO模式,输入上拉
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//配置GPIO端口速度
	GPIO_Init(SEARCH_R_GPIO , &GPIO_InitStructure); 

	GPIO_InitStructure.GPIO_Pin = SEARCH_L_PIN;//配置使能GPIO管脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//配置GPIO模式,输入上拉
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//配置GPIO端口速度
	GPIO_Init(SEARCH_L_GPIO , &GPIO_InitStructure); 
}

void SearchRun(void)
{
	//白线为零 黑线为1
	if(SEARCH_L_IO == WHITE_AREA && SEARCH_R_IO == WHITE_AREA)
		ctrl_comm = COMM_UP;
	else if (SEARCH_L_IO == BLACK_AREA && SEARCH_R_IO == WHITE_AREA)
		ctrl_comm = COMM_LEFT;
	else if (SEARCH_R_IO == BLACK_AREA && SEARCH_L_IO == WHITE_AREA)
		ctrl_comm = COMM_RIGHT;
	else ctrl_comm = COMM_STOP;
	
	if(ctrl_comm_last != ctrl_comm)
	{
			ctrl_comm_last = ctrl_comm;
		 	switch(ctrl_comm)
				{
					case COMM_UP:    hex_run(50,5);break;
					case COMM_DOWN:  hex_back(50,5);break;
					case COMM_LEFT:  hex_Left(50,5);break;
					case COMM_RIGHT: hex_Right(50,5);break;
					case COMM_STOP:  hex_brake(1000);break;
					default : break;
				}
	}
}

//char ctrl_comm = COMM_STOP; // 控制指令
//char ctrl_comm_last = COMM_STOP; // 上一次的指令
//PID_Controller pid;  // 定义 PID 控制器

//void IRSearchInit(void) {
//    GPIO_InitTypeDef  GPIO_InitStructure;
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);

//    GPIO_InitStructure.GPIO_Pin = SEARCH_R_PIN; // 配置使用 GPIO 引脚
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 配置 GPIO 模式,上拉输入
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 配置 GPIO 端口速度
//    GPIO_Init(SEARCH_R_GPIO, &GPIO_InitStructure);

//    GPIO_InitStructure.GPIO_Pin = SEARCH_L_PIN; // 配置使用 GPIO 引脚
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 配置 GPIO 模式,上拉输入
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 配置 GPIO 端口速度
//    GPIO_Init(SEARCH_L_GPIO, &GPIO_InitStructure);
//	/*
//	float Kp;  // 比例系数
//    float Ki;  // 积分系数
//    float Kd;  // 微分系数
//    float setpoint;  // 设定值
//    float integral;  // 积分项
//    float prev_error;  // 上一次的误差
//	*/
//    // 初始化 PID 控制器
//    PID_Init(&pid, 1.0, 0, 0, 0); // 这里的参数需要根据实际情况调整
//}

//void SearchRun(void) {
//    float error = 0;
//    // 计算误差
//    if (SEARCH_L_IO == WHITE_AREA && SEARCH_R_IO == WHITE_AREA) {
//        error = 0;
//    } else if (SEARCH_L_IO == BLACK_AREA && SEARCH_R_IO == WHITE_AREA) {
//        error = -1;
//    } else if (SEARCH_R_IO == BLACK_AREA && SEARCH_L_IO == WHITE_AREA) {
//        error = 1;
//    } else {
//        error = 0;
//    }

//    // 计算 PID 输出
//    float pid_output = PID_Compute(&pid, error);

//    // 根据 PID 输出调整控制指令
//    if (pid_output > 0) {
//        ctrl_comm = COMM_RIGHT;
//    } else if (pid_output < 0) {
//        ctrl_comm = COMM_LEFT;
//    } else {
//        ctrl_comm = COMM_UP;
//    }

//    if (ctrl_comm_last != ctrl_comm) {
//        ctrl_comm_last = ctrl_comm;
//        switch (ctrl_comm) {
//            case COMM_UP:    hex_run(50, 5); break;
//            case COMM_DOWN:  hex_back(50, 5); break;
//            case COMM_LEFT:  hex_Left(50, 5); break;
//            case COMM_RIGHT: hex_Right(50, 5); break;
//            case COMM_STOP:  hex_brake(1000);break;
//            default: break;
//        }
//    }
//}





