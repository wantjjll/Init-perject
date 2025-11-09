#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"

uint8_t rxdata;
int main(void)
{
    OLED_Init();
	serial_Init();
	serial_Sendbyte(0x41);
     while(1)
    {
        if(serial_getrxflag()==1)
        {
			rxdata=serial_getrxdata();
			serial_Sendbyte(rxdata);
			OLED_ShowHexNum(1,1,rxdata,2);
		}
    }
}
