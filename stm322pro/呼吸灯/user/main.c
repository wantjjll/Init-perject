#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "pwm.h"
int main(void)
{
	int i;
        OLED_Init();
		pwm_Init();
     while(1)
    {
    for(i=0;i<100;i++){
		p_s(i);
		Delay_ms(10);
	}
	for(i=0;i<100;i++){
		p_s(100-i);
		Delay_ms(10);
    }}
   }
