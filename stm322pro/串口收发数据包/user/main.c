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
	KEY_Init();
	OLED_ShowString(1,1,"txpacket");
	OLED_ShowString(3,1,"rxpacket");
	serial_txpacket[0]=0x01;
	serial_txpacket[1]=0x02;
	serial_txpacket[2]=0x03;
	serial_txpacket[3]=0x04;
	serial_Sendpacket();
     while(1)
    {
         if(serial_getrxflag()==1)
         {
		     OLED_ShowHexNum(1,1,serial_rxpacket[0],2);
			 OLED_ShowHexNum(2,1,serial_rxpacket[1],2);
			 OLED_ShowHexNum(3,1,serial_rxpacket[2],2);
			 OLED_ShowHexNum(4,1,serial_rxpacket[3],2);
		 }
    }
}
