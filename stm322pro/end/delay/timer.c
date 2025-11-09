#include "stm32f10x.h"                  // Device header
#include "led.h"
#include "key.h"
#include "Delay.h"
#include "OLED.h"
#include "encoder.h"

extern int led_speed1,time2,ge,led_dir,led_speed,c,l;
int t;
extern char k1[10];
void timer_Init(void)
{
	int n;
	if(led_speed==0){
		led_speed1=9999;
		n=3599;
	}
	if(led_speed==1){
		led_speed1=9999;
		n=7199;
	}
	if(led_speed==2){
		led_speed1=9999;
		n=1439;
	}
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=led_speed1;
	a_Initstructure.TIM_Prescaler=n;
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


void TIM2_IRQHandler(void)
{
	static int i=0;
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
    {
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		uint16_t led_di[]={GPIO_Pin_12 , GPIO_Pin_13,GPIO_Pin_14,GPIO_Pin_15};
		GPIO_SetBits(GPIOB,GPIO_Pin_12 | GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
		GPIO_ResetBits(GPIOB,led_di[i]);
		if(led_dir==0){
			i=(i+1)%4;
		}else{
            i=(i+3)%4;
		}
		

}}

void timer3_Init(void)
{
	KEY_Init();
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	TIM_InternalClockConfig(TIM3);
	TIM_TimeBaseInitTypeDef a_Initstructure;
	a_Initstructure.TIM_ClockDivision=TIM_CKD_DIV1;
	a_Initstructure.TIM_CounterMode=TIM_CounterMode_Up;
	a_Initstructure.TIM_Period=10000-1;
	a_Initstructure.TIM_Prescaler=720-1;
	a_Initstructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&a_Initstructure);
	
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef b_Initstructure;
	b_Initstructure.NVIC_IRQChannel=TIM3_IRQn;
	b_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	b_Initstructure.NVIC_IRQChannelPreemptionPriority=3;
	b_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&b_Initstructure);
	
}

float c2;
extern  float k[];
extern int c,chose2;
void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET)
    {
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);
		c++;
		OLED_Clear();
		OLED_ShowString(1,1,"PID");
		OLED_ShowString(2,2,"kp");
		OLED_ShowString(3,2,"ki");
		OLED_ShowString(4,2,"kd");
		OLED_ShowString(1,15,"E");
		OLED_ShowString(chose2,1,">");
		if(c>10){
		    if(t==1){
		         k[chose2-2]+=0.1;}
			if(t==2){
			     k[chose2-2]-=0.1;}
	    }
		else if(c==2){
	    if(t==1&l==0&c==2){
		k[chose2-2]+=0.1;
		l=1;}
		if(t==2&l==0&c==2){
		k[chose2-2]-=0.1;
		l=1;}}
		
		FloatToStr(k[chose2-2],k1,1);
	    OLED_ShowString(chose2,13,k1);
	    if(k[chose2-2]>0){
		OLED_ShowString(2,16," ");}
	
	}
}
