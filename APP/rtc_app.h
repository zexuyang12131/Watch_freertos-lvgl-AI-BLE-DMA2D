#ifndef rtc_app_h
#define rtc_app_h




#include "FRAME.h"



extern RTC_DateTypeDef sdate,gdate;
extern RTC_TimeTypeDef stime,gtime;
void Rtc_gettime();
void Rtc_settime();

#endif