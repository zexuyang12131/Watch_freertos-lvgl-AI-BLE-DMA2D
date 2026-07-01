#ifndef MY_GUI_H
#define MY_GUI_H
#include "FRAME.h"
#include "mytypedef.h"

void my_gui(void);
void Refresh_HeartRate_Spo2_scr(uint8_t *HeartRate,float *BloodOxygen,int8_t *state);
void Refresh_Humiture_scr(float *Teperture,float *Humidity);
void Refresh_Time(MyRTC_t *time);
void Refresh_Falldown(uint8_t *flag);
void Refresh_Steps_scr(uint16_t *steps,uint16_t *kcal);
void Refresh_Ai_scr(float *score,char *str);
#endif