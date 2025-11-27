#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "pwm.h"
#include "motor.h"
#include "speed.h"
#include "pid.h"
#include "key.h"
#include "serial.h"
#include "stdlib.h"

int main(void)
{
	OLED_Init();
	KEY_Init();
	motor_Init();
	speed2_Init();
	pwm_Init();
	speed_Init();
    OLED_ShowString(1,2,"speed");
	OLED_ShowString(2,2,"start");
	int chose=1,space=1;
	int a;
	float speed=50;
     while(1)
    {
		a=K_G();
		if(a==1&&space==1)
		{
			OLED_ShowString(chose,1," ");
			chose++;
			chose>2?chose=1:2;
		}
		if(a==2)
        {
			space++;
			space>2?space=1:2;
		}
		if(space==2)
        {
			OLED_ShowString(1,15,"E");
		}else{OLED_ShowString(1,15," ");}
		OLED_ShowString(chose,1,">");
		OLED_ShowNum(1,10,speed,4);
		if(space==2&&chose==1)
        {
			if(a==1){speed+=5;}
		}
		if(space==2&&chose==2)
        {
			motora_speed(speed);
			motorb_speed(speed);
		}
	}
}
