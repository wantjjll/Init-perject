#include "stm32f10x.h"                  // Device header

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_Out_PP;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_12 | GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &a_InitSstructure);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_12 | GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
}
void LED1_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
}
void LED1_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
}
void LED2_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);
}
void LED2_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_13);
}
void LED3_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_14);
}
void LED3_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
}
void LED4_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_15);
}
void LED4_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_15);
}
