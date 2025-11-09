#include "stm32f10x.h"                  // Device header
#include "pwm.h"

void motor_Init(void)
{
	pwm_Init();
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_Out_PP;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_12 | GPIO_Pin_13;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &a_InitSstructure);
}

void motor_speed(int speed)
{
	if(speed>=0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_12);
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);
		p_s3(speed);
	}
	else{
		GPIO_SetBits(GPIOB,GPIO_Pin_13);
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);
		p_s3(-speed);
	}
}
