#include "stm32f10x.h"                  // Device header
#include "Delay.h"

int main(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef b_Initstrucyure;
	b_Initstrucyure.GPIO_Mode=GPIO_Mode_Out_PP;
	b_Initstrucyure.GPIO_Pin=GPIO_Pin_12;
	b_Initstrucyure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&b_Initstrucyure);
	
	
	while (1)
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);
		Delay_ms(500);
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);
		Delay_ms(500);
	}
 }
