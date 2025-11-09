#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
int main(void)
{
        OLED_Init();
		
		OLED_ShowString(1,1,"hall");
	    OLED_ShowString(1,2,"hall");
     while(1)
    {
    
    }
    }
