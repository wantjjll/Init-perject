#include "stm32f10x.h"                  // Device header

void pwm_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_AF_PP;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_3;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &a_InitSstructure);
	
	TIM_InternalClockConfig(TIM2);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=100-1;
	a_Initstructure.TIM_Prescaler=72-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&a_Initstructure);
	
	
	TIM_OCInitTypeDef b_Initstruct;
	TIM_OCStructInit(&b_Initstruct);
	b_Initstruct.TIM_OCMode=TIM_OCMode_PWM1;
	b_Initstruct.TIM_OCPolarity=TIM_OCPolarity_High;
	b_Initstruct.TIM_OutputState=TIM_OutputState_Enable;
	b_Initstruct.TIM_Pulse=0;
	TIM_OC4Init(TIM2,&b_Initstruct);
	TIM_OC4PreloadConfig(TIM2,TIM_OCPreload_Enable);
	TIM_OC3Init(TIM2,&b_Initstruct);
	TIM_OC3PreloadConfig(TIM2,TIM_OCPreload_Enable);
	
	
	
	TIM_Cmd(TIM2,ENABLE);
}

void p_s1(int compare)
{
	TIM_SetCompare3(TIM2,compare);
}

void p_s2(int compare)
{
	TIM_SetCompare4(TIM2,compare);
}
