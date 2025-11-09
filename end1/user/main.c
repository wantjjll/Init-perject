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
	motor_Init();
	speed_Init();
	speed2_Init();
	serial_Init();
	KEY_Init();
	PID_HandleTypeDef pida;
	float ki,kp,kd,t;
	int i=1;
	int d=0;
	int tspeed=0;
     while(1)
    {
		
		OLED_ShowString(1,2,"a");
		OLED_ShowString(2,2,"b");
		OLED_ShowString(i,1," ");
		int a;
		a=K_G();
		if(a==1){
			speed_Init();
			speed2_Init();
		    i++;
		    if(i>2){
		        i=1;}}
		OLED_ShowString(i,1,">");
		if(i==2){
		int16_t angl1=angle1_get();
		int16_t angl2=angle2_get();
        motor_sync_control( angl1, angl2);}
		if(i==1){
			
			if(tspeed==0){
			int16_t angl1=angle1_get();
            motor_s1(0,angl1);
			int16_t angl2=angle2_get();
            motor_s2(0,angl2);
			d=0;}
			
			
			
			if(serial_getrxflag()==1)
            {
				speed_Init();
			    speed2_Init();
				char *end;
				long speed=strtol(serial_rxpacket,&end,10);
				tspeed=(int)speed;
			     d=1;
			
	  			 if (tspeed <= 30) {
                kp = 3.2f;
                ki = 0.12f;
              kd = 0.6f;
               t = tspeed * 1.0f;  // 低速：限幅稍大，保证驱动
             } else if (tspeed <= 60) {
                kp = 2.0f;
                ki = 0.06f;
                kd = 0.5f;
                t = tspeed * 1.0f;  // 中速：平衡驱动与稳定
              } else {  // target ≥ 60（如70）
                kp = 1.6f;
                ki = 0.04f;
                kd = 0.4f;
              t = tspeed * 1.0f;  // 高速：限幅收窄，防止过载
             }

             // 限幅兜底保护（避免超出电机能力）
            if (t < 25) t = 25;  // 最小限幅：防止低速驱动不足
            if (t > 75) t = 75;  // 最大限幅：防止电机超载

            // 更新PID参数和限幅 t
            PID_Init(&pida, kp, ki, kd, t);
         
			if(d==1){
				
			float speed1=speed1_get();
			
			float s1=PID_Calculate(&pida,tspeed,speed1);
				motora_speed(s1);}}
			if(d==1){
				motora_speed(tspeed);
			float speed1=speed1_get();
			if(tspeed>0){
				Delay_ms(100);
			serial_printf("%d,%f\n\r",tspeed,-(speed1*100));}
			if(tspeed<0){
			serial_printf("%d,%f\n\r",tspeed,-(speed1*100));
			Delay_ms(100);}}
		    }
		}
}
