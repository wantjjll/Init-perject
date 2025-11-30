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
#include "timer.h"

PID_HandleTypeDef pid1,pid2;

int main(void)
{
	OLED_Init();
	KEY_Init();
	motor_Init();
	speed2_Init();
	pwm_Init();
	speed_Init();
	speed2_Init();
	timer_Init();
	red_Init();
	int left_turn_time,right_turn_time;
	PID_Init(&pid1,1.1,0.2,0.3,100);
	PID_Init(&pid2,1.1,0.2,0.3,100);
    OLED_ShowString(1,2,"speed");
	OLED_ShowString(2,2,"start");
	int chose=1,space=1;
	int a,flag=0;
	float speed=100;
 	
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
			
			float speed1=speed1_get();
			float speed2=speed2_get();
			OLED_ShowNum(4,10,speed1,2);
			OLED_ShowNum(3,10,speed2,2);
			int l=red1_G();
			int r=red2_G();
			if(l==1&&r==1){
			left_turn_time=0;
			right_turn_time=0;
			if(flag==0)
            {
				right_turn_time=0;
				left_turn_time=0;
				flag=1;
				motora_speed(speed);
				motorb_speed(speed);
			}
			else{
			right_turn_time=0;
			left_turn_time=0;
			float p1=PID_Calculate(&pid1,speed,speed1);
			float p2=PID_Calculate(&pid2,speed,speed2);
			OLED_ShowNum(4,13,p1,2);
			OLED_ShowNum(3,13,p2,2);
			motora_speed(p1);
			motorb_speed(p2);
		}}
			if(l==0&&r==1)
            {
			OLED_ShowString(4,2,"l");
			right_turn_time=0;
			left_turn_time++;
            int speed_diff = 45;
            if(left_turn_time > 5) speed_diff = 55;
            if(left_turn_time > 10) speed_diff = 65;
            float p1=PID_Calculate(&pid1, speed - speed_diff, speed1);
            float p2=PID_Calculate(&pid2, speed, speed2);
            
			motora_speed(0);
            motorb_speed(-p2);
			}
			if(l==1&&r==0)
            {
			OLED_ShowString(4,2,"r");
			left_turn_time=0;
			right_turn_time++; 
            int speed_diff = 45;
            if(right_turn_time > 5) speed_diff =55;
            if(right_turn_time > 10) speed_diff = 65;
            float p1=PID_Calculate(&pid1, speed, speed1);
            float p2=PID_Calculate(&pid2, speed - speed_diff, speed2);
            motora_speed(-p1);
            motorb_speed(0);

			OLED_ShowNum(4,13,p1,2);
			OLED_ShowNum(3,13,p2,2);
			}
			if(l==0&&r==0)
            {
				float p1=PID_Calculate(&pid1,speed,speed1);
			    float p2=PID_Calculate(&pid2,speed,speed2);
			    motora_speed(p1);
			    motorb_speed(p2);
					}
				}
			}
		}
