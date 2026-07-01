#ifndef MAX30102_H
#define MAX30102_H
#include "frame.h"


#define MAX30102_ADDRESS         0xAE//七位地址左移后的

#define MAX30102_REG_INTR_STATUS_1   0x00
#define MAX30102_REG_INTR_STATUS_2   0x01
#define MAX30102_REG_INTR_ENABLE_1   0x02
#define MAX30102_REG_INTR_ENABLE_2   0x03

#define MAX30102_REG_FIFO_WR_PTR     0x04
#define MAX30102_REG_FIFO_OVF_CNTR    0x05
#define MAX30102_REG_FIFO_RD_PTR     0x06//SP02血氧模式之前，清零这三个

#define MAX30102_REG_FIFO_DATA       0x07

#define MAX30102_REG_FIFO_CONFIG      0x08
#define MAX30102_REG_MODE_CONFIG     0x09//关闭，复位，心率血氧模式
#define MAX30102_REG_SPO2_CONFIG     0x0A//led脉宽，血氧采样率 adc
#define MAX30102_REG_LED1_PA         0x0C//led红灯 心率

#define MAX30102_REG_LED2_PA         0x0D//led红外 血氧电流大小
#define MAX30102_REG_LED_CTRL1       0x11
#define MAX30102_REG_LED_CTRL2         0x12
#define MAX30102_REG_PART_ID         0xFF



uint8_t MAX30102_GetID(void);
void MAX30102_Init();
void MAX30102_ReadFIFO(uint32_t *rd,uint32_t *ir);
void MAX30102_ResetFifo();
int8_t MAX30102_Measure(uint8_t *HeartRate,float *BloodOxygen,uint32_t *rd,uint32_t *ir);
#endif