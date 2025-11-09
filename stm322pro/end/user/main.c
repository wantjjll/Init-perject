#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "encoder.h"
#include "timer.h"
#include "led.h"
#include "key.h"
#include "stdio.h"
#include "stdio.h"
char k1[10];
int led_dir,space,chose1,chose2,a,b1,b2;
extern int c,t;
extern float c2,kp1;
float k[3]={0,0,0};
int n,l;
int led_speed,led_speed1;
int d=0;
int main(void)
{
	led_dir=0;
	LED_Init();
	led_speed1=49999;
	led_speed=0;
	space=1;	
	OLED_Init();
	timer_Init();
	timer3_Init();
	chose1=1;
	chose2=2;
	n=0;
	t=0;
	KEY_Init();
	enconder_Init();
	c=0;
	l=0;
	while(1)
    {
		if(space==1){
			OLED_Clear();
			OLED_ShowString(1,2,"LED Control");
			OLED_ShowString(2,2,"PID");
			OLED_ShowString(3,2,"Image");
			OLED_ShowString(4,2,"Angle");
		}
		if(space==2|space==3){
			if(chose1==1){
			OLED_Clear();
			OLED_ShowString(1,1,"LED Control");
			OLED_ShowString(2,2,"LED_speed");
			OLED_ShowString(3,2,"LED_dir");
		}}
		if(space==2|space==3){
			if(chose1==3){
			OLED_Clear();
			OLED_ShowString(1,1,"Image");
			OLED_ShowString(2,2,"Image");
		}}
		if(space==2|space==3){
			if(chose1==4){
			OLED_Clear();
			OLED_ShowString(1,1,"Angle");
			OLED_ShowString(2,2,"Angle");
		}}
		if(space==2){
		if(chose1==2){
			OLED_Clear();
			OLED_ShowString(1,1,"PID");
			OLED_ShowString(2,2,"kp");
			OLED_ShowString(3,2,"ki");
			OLED_ShowString(4,2,"kd");
			FloatToStr(k[0],k1,1);
	            OLED_ShowString(2,13,k1);
		        FloatToStr(k[1],k1,1);
	            OLED_ShowString(3,13,k1);
		        FloatToStr(k[2],k1,1);
	            OLED_ShowString(4,13,k1);
		}}
		a=K_G();
		if(a==3&space<3){
			space++;
		}
        if(space==4&a==3){space=3;}
		if(a==4&space>1){
			space--;
			if(space==1){
			chose2=2;}
		}
		if(a==4&space==3){space=2;}
		if(space==1&a==1&chose1>1){
			chose1--;
		}
		else if(space==1&a==1&chose1==1){
			chose1=4;
	    }
		if(space==1&a==2&chose1<4){
			chose1++;
		}
		else if(space==1&a==2&chose1==4){
			chose1=1;
	    }
		if(space==1){
			OLED_ShowString(b1,1," ");
		    OLED_ShowString(chose1,1,">");}
	    if(space==2){
			b2=chose2;
			OLED_ShowString(1,5," ");
		    if(chose1==3|chose1==4){
				OLED_ShowString(2,1,">");
		    }
			if(chose1==1){
				OLED_ShowNum(2,15,led_speed,1);
				OLED_ShowNum(3,15,led_dir,1);
			
		    if(a==1&chose2>2){
			chose2--;
		    }
		    else if(a==1&chose2==2){
			chose2=3;
	    }
		    if(a==2&chose2<3){
			chose2++;
		}
		    else if(a==2&chose2==3){
			    chose2=2;
	    }}
			if(chose1==2){
		    if(a==1&chose2>2){
			    chose2--;
		}
		    else if(a==1&chose2==2){
			chose2=4;
	    }
		    if(a==2&chose2<4){
			    chose2++;
		}
		    else if(a==2&chose2==4){
			    chose2=2;
	    }}
		    if(chose1==1|chose1==2){
			    if(space==2){
			    OLED_ShowString(b2,1," ");
		        OLED_ShowString(chose2,1,">");}}
		}
	if(space==3){
			OLED_ShowString(1,15,"E");
		    if(chose1==3|chose1==4){
			OLED_ShowString(2,1,">");}
		    if(chose1==1){
				OLED_ShowString(chose2,1,">");
				if(chose2==2){
					int *N;
					N=&led_speed;
					if(a==1&led_speed>0){
					    *N-=1;
						timer_Init();}
					else if(a==1&led_speed==0){
					    *N=2;
						timer_Init();}
				    if(a==2){
					    *N+=1;
					    *N=*N%3;
					    timer_Init();}}
				if(chose2==3){
					int *M;
					M=&led_dir;
					if(a==1&led_dir>0){
					    *M-=1;}
					else if(a==1&led_dir==0){
					    *M=1;}
					if(a==2&led_dir<1){
						*M+=1;
					}
					else if(a==2&led_dir==1){
						*M=0;
				}
				}
				OLED_ShowNum(2,15,led_speed,1);
				OLED_ShowNum(3,15,led_dir,1);
			}
			if(chose1==2){
				float *P;
				P=&k[chose2-2];
				OLED_Clear();
			    OLED_ShowString(1,1,"PID");
			    OLED_ShowString(2,2,"kp");
			    OLED_ShowString(3,2,"ki");
			    OLED_ShowString(4,2,"kd");
				OLED_ShowString(chose2,1,">");
				FloatToStr(k[0],k1,1);
	            OLED_ShowString(2,13,k1);
		        FloatToStr(k[1],k1,1);
	            OLED_ShowString(3,13,k1);
		        FloatToStr(k[2],k1,1);
	            OLED_ShowString(4,13,k1);
				d+=e_c();
				if(t==0){
						 *P+=d*0.1;
						 d=0;}
					if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4)==0|GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2)==0){
		                Delay_ms(5);
		                if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4)==0){
	                        TIM_Cmd(TIM3,ENABLE);
	                        TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);
				            t=1;}
					     if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2)==0){
	                        TIM_Cmd(TIM3,ENABLE);
	                        TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);
				            t=2;}}
	                else{
	                     TIM_Cmd(TIM3,DISABLE);
	                     TIM_ITConfig(TIM3,TIM_IT_Update,DISABLE);
	                     c=0;
					     t=0;
					     l=0;
					     d=0;}
						 FloatToStr(k[chose2-2],k1,1);
	                     OLED_ShowString(chose2,13,k1);
	                     if(k[chose2-2]>0){
		                 OLED_ShowString(2,16," ");}
			}
		}
	a=0;}
}
