#include "MPU6050.h"
/*  
    低功耗优化：使用内部FIFO，使能休眠位或在休眠模式和循环模式之间切换
*/ 
uint8_t MPU6050_GetID()
{ uint8_t address=0;
	HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_WHO_AM_I,I2C_MEMADD_SIZE_8BIT,&address,1,10);
  return address;
}
float Gyro_factor=16.4f;
float ACC_SCALE=16384.0f;
int16_t acc_offset_x=0, acc_offset_y=0, acc_offset_z=0;
int16_t gyro_offset_x=0, gyro_offset_y=0, gyro_offset_z=0;
void MPU6050_Init()
{   
		uint8_t PWR_MGMT_1=0x01;//选择x陀螺仪为时钟源
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_PWR_MGMT_1,I2C_MEMADD_SIZE_8BIT,&PWR_MGMT_1,1,10);
    HAL_Delay(100);//等待时钟源稳定
		uint8_t PWR_MGMT_2=0x00;
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_PWR_MGMT_2,I2C_MEMADD_SIZE_8BIT,&PWR_MGMT_2,1,10);
    uint8_t Div=0x04;//分配系数4    频率为1k/（4+1）=200Hz
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_SMPLRT_DIV,I2C_MEMADD_SIZE_8BIT,&Div,1,10);
    uint8_t DLPF=0x06;//低通滤波器  带宽约5hz
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_CONFIG,I2C_MEMADD_SIZE_8BIT,&DLPF,1,10);
		uint8_t GYRO_CONFIG=0x18;//陀螺仪 三轴不自检 2000°/s 16.4转换因子
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_GYRO_CONFIG,I2C_MEMADD_SIZE_8BIT,&GYRO_CONFIG,1,10);
		uint8_t ACCEL_CONFIG=0x00;//加速度计 三轴不自检 2g 16384转换因子
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_ADDRESS,MPU6050_ACCEL_CONFIG,I2C_MEMADD_SIZE_8BIT,&ACCEL_CONFIG,1,10);

}

void MPU6050_Getdata(int16_t *acc_x,int16_t *acc_y,int16_t *acc_z,int16_t *gyro_x,int16_t *gyro_y,int16_t *gyro_z)
{

    uint8_t acc_buf[6];
    uint8_t gyro_buf[6];
    HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_ACCEL_XOUT_H,I2C_MEMADD_SIZE_8BIT,acc_buf,6,10);
    *acc_x = ((int16_t)(acc_buf[0] << 8 | acc_buf[1])) - acc_offset_x;
    *acc_y = ((int16_t)(acc_buf[2] << 8 | acc_buf[3])) - acc_offset_y;
    *acc_z = ((int16_t)(acc_buf[4] << 8 | acc_buf[5])) + acc_offset_z;

    HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_GYRO_XOUT_H,I2C_MEMADD_SIZE_8BIT,gyro_buf,6,10);
    *gyro_x = ((int16_t)(gyro_buf[0] << 8 | gyro_buf[1])) - gyro_offset_x;
    *gyro_y = ((int16_t)(gyro_buf[2] << 8 | gyro_buf[3])) - gyro_offset_y;
    *gyro_z = ((int16_t)(gyro_buf[4] << 8 | gyro_buf[5])) - gyro_offset_z;
}

void MPU6050_Calibrate(void)//零飘校准
{
	int32_t acc_x_sum=0,acc_y_sum=0,acc_z_sum=0;
  int32_t gyro_x_sum=0,gyro_y_sum=0,gyro_z_sum=0;

  for(uint8_t i=0;i<200;i++)
  {
    uint8_t acc_buf[6];
    uint8_t gyro_buf[6];
    HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_ACCEL_XOUT_H,I2C_MEMADD_SIZE_8BIT,acc_buf,6,10);
    acc_x_sum += ((int16_t)(acc_buf[0] << 8 | acc_buf[1]));
    acc_y_sum += ((int16_t)(acc_buf[2] << 8 | acc_buf[3]));
    acc_z_sum += ((int16_t)(acc_buf[4] << 8 | acc_buf[5]));

    HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS,MPU6050_GYRO_XOUT_H,I2C_MEMADD_SIZE_8BIT,gyro_buf,6,10);
    gyro_x_sum += ((int16_t)(gyro_buf[0] << 8 | gyro_buf[1]));
    gyro_y_sum += ((int16_t)(gyro_buf[2] << 8 | gyro_buf[3]));
    gyro_z_sum += ((int16_t)(gyro_buf[4] << 8 | gyro_buf[5]));
    HAL_Delay(5);
  }
  acc_offset_x=acc_x_sum /200;
  acc_offset_y=acc_y_sum /200; 
  acc_offset_z=16384-acc_z_sum /200;

  gyro_offset_x=gyro_x_sum/200;
  gyro_offset_y=gyro_y_sum/200;
  gyro_offset_z=gyro_z_sum/200;
	
}