#include "stm32f10x.h"                  // Device header

void ic_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_6;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &a_InitSstructure);
	
	TIM_InternalClockConfig(TIM3);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=65536-1;
	a_Initstructure.TIM_Prescaler=72-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&a_Initstructure);
	
	TIM_ICInitTypeDef x_Initstruct;
	x_Initstruct.TIM_Channel=TIM_Channel_1;
	x_Initstruct.TIM_ICFilter=0XF;
	x_Initstruct.TIM_ICPolarity=TIM_ICPolarity_Rising;
	x_Initstruct.TIM_ICPrescaler=TIM_ICPSC_DIV1;
	x_Initstruct.TIM_ICSelection=TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM3,&x_Initstruct);
	
	TIM_SelectInputTrigger(TIM3,TIM_TS_TI1FP1);
	TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_Reset);
	
	TIM_Cmd(TIM3,ENABLE);
}

uint32_t ic_g(void)
{
	return 1000000/(TIM_GetCapture1(TIM3)+1);
}
