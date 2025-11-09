#include "stm32f10x.h"                  // Device header

int16_t c;
void enconder_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	GPIO_InitTypeDef a_Instructure;
	a_Instructure.GPIO_Mode=GPIO_Mode_IPU;
	a_Instructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
	a_Instructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&a_Instructure);
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource0);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource1);
	
	EXTI_InitTypeDef B_Initstructure;
	B_Initstructure.EXTI_Line=EXTI_Line0|EXTI_Line1;
	B_Initstructure.EXTI_LineCmd=ENABLE;
	B_Initstructure.EXTI_Mode=EXTI_Mode_Interrupt;
	B_Initstructure.EXTI_Trigger=EXTI_Trigger_Falling;
	EXTI_Init(&B_Initstructure);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef C_Initstructure;
	C_Initstructure.NVIC_IRQChannel=EXTI0_IRQn;
	C_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	C_Initstructure.NVIC_IRQChannelPreemptionPriority=1;
	C_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&C_Initstructure);
	
	C_Initstructure.NVIC_IRQChannel=EXTI1_IRQn;
	C_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	C_Initstructure.NVIC_IRQChannelPreemptionPriority=1;
	C_Initstructure.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&C_Initstructure);
}

int16_t e_c(void)
{
	int16_t Temp;
	Temp=c;
	c=0;
	return Temp;
}
void EXTI0_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line0)==SET)
	{
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
		{
			c--;		}
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

void EXTI1_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line1)==SET)
	{
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0)
		{
			c++;
		}
		EXTI_ClearITPendingBit(EXTI_Line1);
	}

}
