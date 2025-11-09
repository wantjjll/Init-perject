#ifndef __SERIAL_H
#define __SERIAL_H
#include "stdio.h"

extern uint8_t serial_txpacket[];
extern uint8_t serial_rxpacket[];

void serial_Sendbyte(int byte);
void serial_Init(void);
void serial_Sendarray(uint8_t *array,uint16_t length);
void serial_Sendstring(char *string);
void serial_Sendnumber(uint32_t number,uint8_t length);
void serial_printf(char *format,...);

void serial_Sendpacket(void);
uint8_t serial_getrxflag(void);

#endif
