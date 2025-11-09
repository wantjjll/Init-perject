#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void KEY_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef b_InitSstructure;
	b_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	b_InitSstructure.GPIO_Pin=GPIO_Pin_0 | GPIO_Pin_2 | GPIO_Pin_4;
	b_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &b_InitSstructure);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	b_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	b_InitSstructure.GPIO_Pin=GPIO_Pin_14;
	b_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &b_InitSstructure);
}

uint8_t K_G(void)
{
	uint8_t a=0;
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4)==0);
		Delay_ms(20);
		a=1;
	}
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2)==0);
		Delay_ms(20);
		a=2;
	}
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)==0);
		Delay_ms(20);
		a=3;
	}
	if(GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_14)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_14)==0);
		Delay_ms(20);
		a=4;
	}
	
	return a;
}
