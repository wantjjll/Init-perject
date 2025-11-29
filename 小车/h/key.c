#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void KEY_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef b_InitSstructure;
	b_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	b_InitSstructure.GPIO_Pin=GPIO_Pin_1 |GPIO_Pin_11;
	b_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &b_InitSstructure);
}

void red_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef b_InitSstructure;
	b_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	b_InitSstructure.GPIO_Pin=GPIO_Pin_12 |GPIO_Pin_11;
	b_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &b_InitSstructure);
}

uint8_t K_G(void)
{
	uint8_t a=0;
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)==0)
	{
		Delay_ms(5);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)==0);
		a=1;
	}
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11)==0)
	{
		Delay_ms(5);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11)==0);
		a=2;
	}
	return a;
}

uint8_t red1_G(void)
{
	uint8_t a=0;
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_11)==0)
	{
		Delay_ms(5);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_11)==0);
		a=1;
	}
	return a;
}

uint8_t red2_G(void)
{
	uint8_t a=0;
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12)==0)
	{
		Delay_ms(5);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12)==0);
		a=1;
	}
	return a;
}
