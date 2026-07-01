#include "filter.h"

void Moving_average_filterInit(MovingFilter_typedef *f)
{
	memset(f->Fifo,0,Window_size*sizeof(Mytype));
	f->count=0;
	f->sum=0.0f;
	f->index=0;
}
MovingFilter_typedef Max30102_Filter;

/*
滑动窗口均值滤波:
满了踢最旧的值，写入新值
*/
Mytype Moving_average_filter(MovingFilter_typedef *f,Mytype newvalue)
{
	
	Mytype average=0.0f;
	
	if(f->count==Window_size)//满了踢最旧的值
	{
		f->sum-=f->Fifo[f->index];
	}
	else
	{
		f->count++;
	}
	
	f->Fifo[f->index]=newvalue;
	f->sum+=newvalue;
	
	
	f->index=(f->index+1)%Window_size;
	
	average=f->sum/f->count;
	
	return average;
	
}