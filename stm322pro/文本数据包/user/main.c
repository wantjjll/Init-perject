#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "key.h"

uint8_t key;

int main(void)
{
    OLED_Init();
	serial_Init();
	OLED_ShowString(1,1,"txpacket");
	OLED_ShowString(3,1,"rxpacket");
    serial_Sendstring("ahds\n\r");

     while(1)
    {
		

         if(serial_getrxflag()==1)
         {
			 
			 OLED_ShowString(4,1,"                ");
		     OLED_ShowString(4,1,serial_rxpacket);
		 }
    }
}
