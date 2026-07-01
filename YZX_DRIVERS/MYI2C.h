#ifndef MYI2C_h
#define MYI2C_h

#include "frame.h"

void MYI2C_init();

void MYI2C_stop();

void MYI2C_start();


void MYI2C_sendbyte(uint8_t data);//高位先行


uint8_t MYI2C_readbyte();


void MYI2C_sendack();


void MYI2C_sendnoack();

uint8_t MYI2C_receack();


#endif