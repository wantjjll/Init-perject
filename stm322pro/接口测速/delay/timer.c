#include "stm32f10x.h"                  // Device header


void timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=719;
	a_Initstructure.TIM_Prescaler=7200-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&a_Initstructure);
	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef b_Initstructure;
	b_Initstructure.NVIC_IRQChannel=TIM2_IRQn;
	b_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	b_Initstructure.NVIC_IRQChannelPreemptionPriority=2;
	b_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&b_Initstructure);
	
	TIM_Cmd(TIM2,ENABLE);
}

/*
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
    {
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}
*/
	