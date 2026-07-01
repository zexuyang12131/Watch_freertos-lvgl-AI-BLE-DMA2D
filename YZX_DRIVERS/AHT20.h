#ifndef AHT20_H
#define AHT20_H
#include "frame.h"

void AHT20_Init();
void AHT20_measure();
void AHT20_Getdata(float *t,float *h);



#endif