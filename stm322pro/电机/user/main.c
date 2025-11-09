#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "pwm.h"
#include "motor.h"
int main(void)
{
    OLED_Init();
	motor_Init();
	motor_speed(100);
     while(1)
    {
		
    }
   }
