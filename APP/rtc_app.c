#include "rtc_app.h"
RTC_DateTypeDef sdate,gdate;
RTC_TimeTypeDef stime={0},gtime={0};
void Rtc_gettime()
{ 	HAL_RTC_GetTime(&hrtc,&gtime,RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc,&gdate,RTC_FORMAT_BIN);
}



void Rtc_settime()
{	sdate.Year=26;
    sdate.Month=6;
    sdate.Date=9;
	sdate.WeekDay=2;
    stime.Hours=16;
    stime.Minutes=29;
    stime.Seconds=30;
    HAL_RTC_SetDate(&hrtc,&sdate,RTC_FORMAT_BIN);
    HAL_RTC_SetTime(&hrtc,&stime,RTC_FORMAT_BIN);
}

