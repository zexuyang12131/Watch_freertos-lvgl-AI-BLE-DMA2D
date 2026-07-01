#include "MPU6050_APP.h"

void Data_init(MPU6050Data_t *data)
{
	data->Acc_magnitude=0;
	data->Angle_x=0;
	data->Angle_y=0;
	data->Angle_z=0;

}

/*
步数监测   ms级间隔进一次，累计10次为一个完整的步数检测
*/


void Steps_detect(float *acc_magnitude,uint8_t *num,uint16_t *steps,uint16_t *kcal)
{
	static float Step_acc[10];
	float Tail_mean=0;
	float Head_mean=0;
	Step_acc[*num]=*acc_magnitude;
	(*num)++;
	
	
				if(*num==10)
				{
					*num=0;
					for(uint8_t i=0;i<5;i++)
					{
						Head_mean+=Step_acc[i];
					}
						for(uint8_t i=5;i<10;i++)
					{
						Tail_mean+=Step_acc[i];
					}
					float total=Tail_mean+Head_mean;
				
					if(Head_mean>5.1&&Tail_mean<4.9||Head_mean<4.9&&Tail_mean>5.1)
					{
						(*steps)++;
					}
					*kcal=(*steps)*0.03;
						Head_mean=0;
						Tail_mean=0;
				}
	
	
}

/*
状态机实现摔倒检测
*/



volatile Falldown_state_t Detect_FD=Detect_state;
uint8_t Falldown_Detect(float *acc_magnitude,float *Angle_x,float *Angle_y,float *Angle_z)
{	
	
	float Angle_x_normal=0,Angle_y_normal=0,Angle_z_normal=0;
	float Angle_x_bad=0,Angle_y_bad=0,Angle_z_bad=0;
	switch(Detect_FD)
	{
		case(Detect_state):
//		Uart1_printf("Detect_state\r\n");
		Angle_x_normal=	*Angle_x;
		Angle_y_normal=	*Angle_y;
		Angle_z_normal=	*Angle_z;
		if(*acc_magnitude<FD_ACC_magnitudeMin) 
		Detect_FD=Weightloss_state;
		
		
		break;
		case(Weightloss_state):
//		Uart1_printf("Weightloss_state\r\n");
		if(*acc_magnitude>FD_ACC_magnitudeMax) 
			
		Detect_FD=Strike_state;	
		
		break;
		case(Strike_state):
//		Uart1_printf("Strike_state\r\n");
		Angle_x_bad=*Angle_x;	
		Angle_y_bad=*Angle_y;	
		Angle_z_bad=*Angle_z;	
		if(fabsf(Angle_x_bad-Angle_x_normal)>Angle_Change_Threshold
		||fabsf(Angle_y_bad-Angle_y_normal)>Angle_Change_Threshold
		||fabsf(Angle_z_bad-Angle_z_normal)>Angle_Change_Threshold
			)
		{
			Detect_FD=GestureChange_state;
		}
			
		break;
		case(GestureChange_state):
			
//		Uart1_printf("%f  GestureChange_state\r\n",*acc_magnitude);	
		if(fabsf(*acc_magnitude-1.0f)<FD_ACC_magnitudeMin)
		{
			Detect_FD=Falldown_state;
		}			
		
		break;
		
		case(Falldown_state):

		Detect_FD=Detect_state;
		return 1;
		
		break;
	}
	return 0;
	
}