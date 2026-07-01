#ifndef __sct816_H
#define __sct816_H
#include "frame.h"

void Cst816_writebyte(uint8_t *data,uint8_t address,uint8_t num);
void Cst816_writeonebyte(uint8_t data,uint8_t address);
void Cst816_readbyte(uint8_t *readbuf,uint8_t address,uint8_t num);
void cst816_init();
void CST816_RESET();
void Cst816_TouchDetect(uint8_t *data,uint16_t *x,uint16_t *y,char *state);
#endif