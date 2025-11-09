#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void KEY_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef b_InitSstructure;
	b_InitSstructure.GPIO_Mode=GPIO_Mode_IPU;
	b_InitSstructure.GPIO_Pin=GPIO_Pin_0 ;
	b_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &b_InitSstructure);
}

uint8_t K_G(void)
{
	uint8_t a=0;
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)==0)
	{
		Delay_ms(5);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)==0);
		Delay_ms(5);
		a=1;
	}else{a=0;}
	return a;
}
