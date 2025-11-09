#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "pwm.h"
#include "ic.h"

int main(void)
{
        OLED_Init();
		pwm_Init();
	ic_Init();
	OLED_ShowString(1,1,"freq:00000Hz");
	pwm_sp(720-1);
	p_s(50);
     while(1)
    {
		OLED_ShowNum(1,6,ic_g(),5);
    }
  }
