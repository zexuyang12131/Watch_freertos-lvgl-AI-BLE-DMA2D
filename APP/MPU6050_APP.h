#ifndef MPU6050_app_h
#define MPU6050_app_h
#define FD_ACC_magnitudeMin 0.75
#define FD_ACC_magnitudeMax 1.3
#define Angle_Change_Threshold  30
#define FD_ACC_threshold  0.001
typedef enum
{
	Detect_state,
	Weightloss_state,
	Strike_state,
	GestureChange_state,
	Falldown_state
	
}Falldown_state_t;



typedef struct
{
  float Acc_magnitude;
  float Angle_x;
  float Angle_y;
  float Angle_z;

}MPU6050Data_t;
void Data_init(MPU6050Data_t *data);

#include "FRAME.h"
void Steps_detect(float *acc_magnitude,uint8_t *num,uint16_t *steps,uint16_t *kcal);
uint8_t Falldown_Detect(float *acc_magnitude,float *Angle_x,float *Angle_y,float *Angle_z);
#endif