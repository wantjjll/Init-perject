#include "stm32f10x.h"                  // Device header


void timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_InternalClockConfig(TIM4);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=71;
	a_Initstructure.TIM_Prescaler=1000-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM4,&a_Initstructure);
	
	
	TIM_Cmd(TIM4,ENABLE);
}

uint16_t GettimeMs(void)
{
	return TIM_GetCounter(TIM4);
}

void startcounter(void)
{
	TIM_SetCounter(TIM4,0);
}
