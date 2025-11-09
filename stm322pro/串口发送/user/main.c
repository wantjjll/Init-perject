#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"

int main(void)
{
     OLED_Init();
	serial_Init();
	//uint8_t myarray[]={0x42,0x43,0x45,0x44};
	//serial_Sendarray(myarray,4);
	//serial_Sendstring("dady!\r\n");
	//serial_Sendnumber(12345,5);
	//printf("num=%d\r\n",666);
	serial_printf("你好，宝贝");
     while(1)
    {
    
    }
    }
