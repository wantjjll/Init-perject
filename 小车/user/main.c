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
	PID_Init(&pid1,2.5,0.15,0.6,100);
	PID_Init(&pid2,2.5,0.15,0.6,100);
    OLED_ShowString(1,2,"speed");
	OLED_ShowString(2,2,"start");
	int chose=1,space=1;
	int a,flag=0,flag1=0;
	float speed=50;
	int ftime=0;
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
			int l=red1_G();
			int r=red2_G();
			if(l==0&&r==0){
			left_turn_time=0;
			right_turn_time=0;
			if(flag==0)
            {
				flag=1;
				motora_speed(speed);
				motorb_speed(speed);
			}
			else{
			float p1=PID_Calculate(&pid1,speed,speed1);
			float p2=PID_Calculate(&pid2,speed,speed2);
			motora_speed(p1);
			motorb_speed(p2);
		}}
			if(l==1&&r==0)
            {
			right_turn_time=0;
			left_turn_time++;
            int speed_diff = 15;
            if(left_turn_time > 300) speed_diff = 25;
            if(left_turn_time > 600) speed_diff = 35;
            

			
            float p1=PID_Calculate(&pid1, speed - speed_diff, speed1);
            float p2=PID_Calculate(&pid2, speed, speed2);
            motora_speed(p1);
            motorb_speed(p2);
			}
			if(l==0&&r==1)
            {
			left_turn_time=0;
			right_turn_time++;  // 累计右偏时长
            int speed_diff = 15;
            if(right_turn_time > 300) speed_diff = 25;
            if(right_turn_time > 600) speed_diff = 35;
            
            float p1=PID_Calculate(&pid1, speed, speed1);
            float p2=PID_Calculate(&pid2, speed - speed_diff, speed2);
            motora_speed(p1);
            motorb_speed(p2);
			}
			if(l==1&&r==1)
            {
				
				if(flag1==0)
				{
					flag1=1;
					startcounter();
					ftime=GettimeMs();
				}else
				{
					startcounter();
					int time1=GettimeMs();
					if(time1>=(int)ftime*0.9)
					{
						motora_speed(0);
				        motorb_speed(0);
					}
				}
			}
		}
	}
}
