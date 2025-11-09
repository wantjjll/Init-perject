#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "led.h"
#include "key.h"

uint8_t KeyNum;

int main(void)
{
    LED_Init();
	KEY_Init();
	
	while (1)
	{
		KeyNum=K_G();
		if(KeyNum==1)
		{
			LED1_turn();
		}
		if(KeyNum==2)
	    {
			LED2_turn();
	    }
 }}
