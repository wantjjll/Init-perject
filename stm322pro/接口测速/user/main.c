#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "encoder.h"
#include "timer.h"
#include "speed.h"

//int16_t n;
int main(void)
{

    OLED_Init();
	//timer_Init();
	speed_Init();
	
	while(1)
    {
	OLED_ShowSignedNum(1,5,speed_get()
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		,5);
	}
}

//void TIM2_IRQHandler(void)
//{
//	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
//    {
//		n++;
//		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
//	}
//}
