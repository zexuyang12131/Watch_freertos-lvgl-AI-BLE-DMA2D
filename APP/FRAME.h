#ifndef FRAME_h
#define FRAME_h

#include "main.h"
#include "string.h"
#include "stdarg.h"
#include "stdio.h"
#include "fonts.h"
#include "st7789.h"
#include "spi.h"
#include "delay.h"
#include "myi2c.h"
#include "cst816.h"
#include "math.h"
#include "usart.h"
#include "core_cm33.h"
#include "uart_app.h"
#include "AHT20.h"
#include "math.h"
#include "stdlib.h"
#include "i2c.h"
#include "MPU6050.h"
#include "MPU6050_app.h"
#include "max30102.h"
#include "rtc_app.h"
#include "rtc.h"
#include "filter.h"
#include "lv_port_disp_template.h"
#include "lv_port_indev_template.h"
#include "lvgl.h"
#include "FreeRTOS.H"
#include "task.h"
#include "lv_demo_stress.h"
#include "dcache.h"
#include "MY_GUI.h"
#include "queue.h"
#include "tim.h"
#include "adc.h"

#include "mytypedef.h"
#include "app_x-cube-ai.h"


extern float Gyro_factor;
extern float Acc_factor;
extern uint8_t ack;
extern uint8_t Uart_buf[50];
extern volatile Falldown_state_t Detect_FD;
extern volatile uint8_t flag;
extern uint8_t data[6];
extern char state[15];
extern uint16_t Touch_x,Touch_y;
extern xQueueHandle Step_Queue;
extern xQueueHandle Falldown_Queue;
extern Message_t Msg_Ai_receive;
extern xQueueHandle Ai_msg_Queue;
extern xQueueHandle Lvgl_msg_Queue;
#endif