#include "Delay.h"

//#define DWT_BASE 0XE000 1000
#define DWT_CTRLR 	(*(volatile uint32_t *)(DWT_BASE+0x000))
#define DWT_CYCCNTR (*(volatile uint32_t *)(DWT_BASE+0x004))
	
uint32_t Delay_init()
{
	CoreDebug->DEMCR|=CoreDebug_DEMCR_TRCENA_Msk;//置位DEMCR的第24位（TRCENA），使能DWT
	DWT->CYCCNT=0;
	DWT_CTRLR|=DWT_CTRL_CYCCNTENA_Msk;
	if (!(DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk)) 
		{
		return 0; // 启用失败
    }
    return 1; // 启用成功
}

void Delay_us(uint32_t xus)
{
	
	uint32_t Tick_start=DWT->CYCCNT;
	//CYCCNT以Clock的频率自增
	uint32_t Tick_delay=xus*160;
	
	if(!xus)
	{
		return ;
	}
	else
	{
		while(DWT->CYCCNT-Tick_start<Tick_delay);
	}
	
	
}