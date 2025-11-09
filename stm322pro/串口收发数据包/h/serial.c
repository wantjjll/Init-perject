#include "stm32f10x.h"// Device header
#include "stdio.h"
#include "stdarg.h"

uint8_t serial_rxflag;
uint8_t serial_txpacket[4];
uint8_t serial_rxpacket[4];

void serial_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef a_Initstruct;
	a_Initstruct.GPIO_Mode=GPIO_Mode_AF_PP;
	a_Initstruct.GPIO_Pin=GPIO_Pin_9;
	a_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a_Initstruct);
	
	a_Initstruct.GPIO_Mode=GPIO_Mode_IPU;
	a_Initstruct.GPIO_Pin=GPIO_Pin_10;
	a_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&a_Initstruct);
	
	USART_InitTypeDef b_Initstruct;
	b_Initstruct.USART_BaudRate=9600;
	b_Initstruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	b_Initstruct.USART_Mode=USART_Mode_Tx|USART_Mode_Rx;
	b_Initstruct.USART_Parity=USART_Parity_No;
	b_Initstruct.USART_StopBits=USART_StopBits_1;
	b_Initstruct.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART1,&b_Initstruct);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef c_Initstructure;
	c_Initstructure.NVIC_IRQChannel=USART1_IRQn;
	c_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	c_Initstructure.NVIC_IRQChannelPreemptionPriority=1;
	c_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&c_Initstructure);
	
	USART_Cmd(USART1,ENABLE);
}

void USART1_IRQHandler(void)
{
	static uint8_t rxstate=0;
	static uint8_t prxpacket=0;
	if(USART_GetITStatus(USART1,USART_IT_RXNE)==SET)
    {
		uint8_t rxdata=USART_ReceiveData(USART1);
		
	    if(rxstate==0)
		{
			if(rxdata==0xFF)
			{
			    rxstate=1;
				prxpacket=0;
			}
		}
		else if(rxstate==1)
        {
			serial_rxpacket[prxpacket]=rxdata;
			prxpacket++;
			if(prxpacket>=4)
			{
				rxstate=2;
			}
		}
		else if(rxstate==2)
        {
			if(rxdata==0xFE)
            {
				rxstate=0;
				serial_rxflag=1;
		    }
		}
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
}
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

void serial_Sendpacket(void)
{
	serial_Sendbyte(0xFF);
	serial_Sendarray(serial_txpacket,4);
	serial_Sendbyte(0xFE);
}

uint8_t serial_getrxflag(void)
{
	if(serial_rxflag==1)
    {
		serial_rxflag=0;
		return 1;
	}
	return 0;
}
