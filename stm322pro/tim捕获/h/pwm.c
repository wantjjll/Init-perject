#include "stm32f10x.h"                  // Device header

void pwm_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_AF_PP;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_0;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &a_InitSstructure);
	
	TIM_InternalClockConfig(TIM2);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=100-1;
	a_Initstructure.TIM_Prescaler=720-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&a_Initstructure);
	
	
	TIM_OCInitTypeDef b_Initstruct;
	TIM_OCStructInit(&b_Initstruct);
	b_Initstruct.TIM_OCMode=TIM_OCMode_PWM1;
	b_Initstruct.TIM_OCPolarity=TIM_OCPolarity_High;
	b_Initstruct.TIM_OutputState=TIM_OutputState_Enable;
	b_Initstruct.TIM_Pulse=0;
	TIM_OC1Init(TIM2,&b_Initstruct);
	
	TIM_Cmd(TIM2,ENABLE);
}

void p_s(int compare)
{
	TIM_SetCompare1(TIM2,compare);
}

void pwm_sp(int p)
{
	TIM_PrescalerConfig(TIM2,p,TIM_PSCReloadMode_Immediate);
}
