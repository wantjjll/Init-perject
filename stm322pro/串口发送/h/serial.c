#include "stm32f10x.h"// Device header
#include "stdio.h"
#include "stdarg.h"

void serial_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef a_Initstruct;
	a_Initstruct.GPIO_Mode=GPIO_Mode_AF_PP;
	a_Initstruct.GPIO_Pin=GPIO_Pin_9;
	a_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a_Initstruct);
	
	USART_InitTypeDef b_Initstruct;
	b_Initstruct.USART_BaudRate=9600;
	b_Initstruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	b_Initstruct.USART_Mode=USART_Mode_Tx;
	b_Initstruct.USART_Parity=USART_Parity_No;
	b_Initstruct.USART_StopBits=USART_StopBits_1;
	b_Initstruct.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART1,&b_Initstruct);
	
	USART_Cmd(USART1,ENABLE);
}

void serial_Sendbyte(int byte)
{
	USART_SendData(USART1,byte);
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);
}

void serial_Sendarray(uint8_t *array,uint16_t length)
{
	uint16_t i;
	for(i=0;i<length;i++)
    {
	    serial_Sendbyte(array[i]);
    }
}

void serial_Sendstring(char *string)
{
	uint8_t i;
	for(i=0;string[i]!='\0';i++)
    {
		serial_Sendbyte(string[i]);
    }
}

uint32_t serial_pow(uint32_t x,uint32_t y)
{
	uint32_t result=1;
	while(y--)
    {
		result*=x;
	}
	return result;
}

void serial_Sendnumber(uint32_t number,uint8_t length)
{
	uint8_t i;
	for(i=0;i<length;i++)
    {
		serial_Sendbyte(number/serial_pow(10,length-i-1)%10+'0');
	}
}

int fputc(int ch,FILE *f)
{
	serial_Sendbyte(ch);
	return ch;
}
void serial_printf(char *format,...)
{
	char string[100];
	va_list arg;
	va_start(arg,format);
	vsprintf(string,format,arg);
	va_end(arg);
	serial_Sendstring(string);
}
