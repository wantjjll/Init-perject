#include "stm32f10x.h"       // Device header

#define ppr 2500
#define time 0.1f

void speed_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	
	GPIO_InitTypeDef a_Initstructure;
	a_Initstructure.GPIO_Mode=GPIO_Mode_IPU;
	a_Initstructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	a_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &a_Initstructure);
	
	
	TIM_TimeBaseInitTypeDef b_Initstructure;
	b_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	b_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	b_Initstructure.TIM_Period=65536-1;
	b_Initstructure.TIM_Prescaler=0;
	b_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&b_Initstructure);
	
	TIM_ICInitTypeDef x_Initstruct;
	TIM_ICStructInit(&x_Initstruct);
	x_Initstruct.TIM_Channel=TIM_Channel_1;
	x_Initstruct.TIM_ICFilter=0XF;
	TIM_ICInit(TIM3,&x_Initstruct);
	x_Initstruct.TIM_Channel=TIM_Channel_2;
	x_Initstruct.TIM_ICFilter=0XF;
	TIM_ICInit(TIM3,&x_Initstruct);
	
	TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
    
	TIM_Cmd(TIM3,ENABLE);
	
}

void speed2_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;  // PA8/PA9
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 65535;
    TIM_TimeBaseStructure.TIM_Prescaler = 0;
    TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);

    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICFilter = 0xF;
    TIM_ICInit(TIM1, &TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;
    TIM_ICInit(TIM1, &TIM_ICInitStructure);

    TIM_EncoderInterfaceConfig(TIM1, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Falling);
    TIM_Cmd(TIM1, ENABLE);
	
}

int c=0;
float speed1_get(void)
{
   int a= TIM_GetCounter(TIM3);
	int d=a-c;
	c=a;
   float speed=(float)d;
	return (speed)/(ppr*time);
}

int16_t angle1_get(void)
{
    int16_t a = TIM_GetCounter(TIM3);
	float cnt=(float)a;
    int angle ;  // 计算角度（度）
	angle=(float)cnt / ppr * 360.0f;
	
    return angle;
}

int16_t speed2_get(void)
{
   int a= TIM_GetCounter(TIM1);
   float speed=(float)a;
	return (speed)/(ppr*time);
}

int16_t angle2_get(void)
{
    int16_t a = TIM_GetCounter(TIM1);
	float cnt=(float)a;
    int angle ;  // 计算角度（度）
	angle=-(float)cnt / ppr * 360.0f;
    return angle;
}
