#ifndef MYTYPEDEF_H
#define MYTYPEDEF_H

#include "stdint.h"

typedef struct 
{
    uint8_t HeartRate;
	float BloodOxygen;
    int8_t State;

}MAX30102_t;

typedef struct
{
	uint16_t steps;
	uint16_t Kcal;
}Step_t;

typedef struct 
{
    
   float score;
   char str[80]; 
}Ai_t;

typedef struct 
{
    
    uint8_t Hours;       
    uint8_t Minutes;         
    uint8_t Seconds; 
    uint8_t WeekDay;  
    uint8_t Month;   
    uint8_t Date;     
    uint8_t Year; 

}MyRTC_t;


typedef struct 
{
    float Tempature;
    float Humidity;
    
}AHT20_t;

typedef enum
{
    S_RTC,
    S_MAX30102,
    S_AHT20,
    S_STEP,
    S_FALLDOWN,
	S_AI
}Msg_source_t;

typedef struct
{
    MyRTC_t Rtc_message;
    MAX30102_t MAX30102_message;
    AHT20_t Aht20_message;
    Step_t step_message;
    uint8_t Flag_fd;
    Msg_source_t Source;
    Ai_t Ai_message;
}Message_t;

#endif
