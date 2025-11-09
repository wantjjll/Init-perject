#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "encoder.h"

int16_t n;
int b;
int main(void)
{
	    float a;
	    a=1.1;
        OLED_Init();
		enconder_Init();
	OLED_ShowString(a,1,"a");

     while(1)
    {
		b= e_c();
		n+=b;
		OLED_ShowSignedNum(1,5,n,2);
		if(b!=0){
		OLED_ShowNum(2,5,b,1);}
    }
}
