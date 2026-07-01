#ifndef filter_h
#define filter_h

#include "FRAME.h"
#define Window_size 3
typedef uint32_t Mytype;

typedef struct 
{
	Mytype Fifo[Window_size];
	uint8_t index;
	uint8_t count;
	Mytype sum;
	
}MovingFilter_typedef;



void Moving_average_filterInit(MovingFilter_typedef *f);
Mytype Moving_average_filter(MovingFilter_typedef *f,Mytype newvalue);
extern MovingFilter_typedef Max30102_Filter;
#endif