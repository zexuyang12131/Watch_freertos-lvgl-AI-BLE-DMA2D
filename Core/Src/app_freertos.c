/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : FreeRTOS applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_freertos.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FRAME.h"


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
//SRAM2 81920字节作为Freertos内存池  heap5使用前要指定用于堆分配的内存空间
const HeapRegion_t Heap_area[]=
{
  {(uint8_t *)0x20030000UL,configTOTAL_HEAP_SIZE},
  {NULL,0}
};


	//从中断接收MPU6050数据的队列
xQueueHandle Step_Queue;
xQueueHandle Falldown_Queue;

 
//（下层任务）发数据到 数据分发任务（中间任务） 的队列
xQueueHandle AHT20_Queue;
xQueueHandle MAX30102_Queue;
xQueueHandle RTC_Queue;
xQueueHandle Stepdetect_Queue;
xQueueHandle FDdetect_Queue; 


//队列集：用于接收下层任务传来的数据
xQueueSetHandle Dispatch_QueueSet;

//数据分发任务 分发给上层任务的队列
xQueueHandle Lvgl_msg_Queue;
xQueueHandle Ble_msg_Queue;
xQueueHandle Ai_msg_Queue;




Message_t Msg_Ai_receive={0};



/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */



/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 128 * 4
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void Dispatch_TASK()
{
  Message_t Msg_in={0};
  //读队列集得到的句柄
  xQueueHandle Dispatch_handle;
  for(;;)
  {

   Dispatch_handle=xQueueSelectFromSet(Dispatch_QueueSet,portMAX_DELAY);

   if(Dispatch_handle==AHT20_Queue)
  {
    xQueueReceive(AHT20_Queue,&Msg_in.Aht20_message,0);
    Msg_in.Source=S_AHT20;
 
  }else if(Dispatch_handle==RTC_Queue)
  {
    xQueueReceive(RTC_Queue,&Msg_in.Rtc_message,0);
    Msg_in.Source=S_RTC;
   
  }else if(Dispatch_handle==FDdetect_Queue)
  {

    xQueueReceive(FDdetect_Queue,&Msg_in.Flag_fd,0);
    Msg_in.Source=S_FALLDOWN;
   
    
  }else if(Dispatch_handle==Stepdetect_Queue)
  {
    xQueueReceive(Stepdetect_Queue,&Msg_in.step_message,0);
    Msg_in.Source=S_STEP;
    
  }else if(Dispatch_handle==MAX30102_Queue)
  {
    xQueueReceive(MAX30102_Queue,&Msg_in.MAX30102_message,0);
    Msg_in.Source=S_MAX30102;
  }

  //进行数据分发 
  xQueueSendToBack(Lvgl_msg_Queue,&Msg_in,0);
  xQueueSendToBack(Ble_msg_Queue,&Msg_in,0);
	xQueueSendToBack(Ai_msg_Queue,&Msg_in,0);
 

  }



}

void BLE_TASK()
{
  Message_t Msg_Ble_receive={0};
  
  while(1)
  {

    xQueueReceive(Ble_msg_Queue,&Msg_Ble_receive,portMAX_DELAY);
    Spp_progress(&Msg_Ble_receive);

    vTaskDelay(500);

  }
}
void AI_TASK()
{

	while(1)
  {
  MX_X_CUBE_AI_Process(); 
  vTaskDelay(1000*30);
  }
}

void LVGLProcess_Messages()
{
  static Message_t Msg_Lvgl_receive={0};
  xQueueReceive(Lvgl_msg_Queue,&Msg_Lvgl_receive,0);
  if(Msg_Lvgl_receive.Source==S_AHT20)
  {
    Refresh_Humiture_scr(&Msg_Lvgl_receive.Aht20_message.Tempature,&Msg_Lvgl_receive.Aht20_message.Humidity);
  }
  else if (Msg_Lvgl_receive.Source==S_RTC)
  {
     Refresh_Time(&Msg_Lvgl_receive.Rtc_message);
  }else if (Msg_Lvgl_receive.Source==S_FALLDOWN)
  {
      Refresh_Falldown(&Msg_Lvgl_receive.Flag_fd);
  }else if (Msg_Lvgl_receive.Source==S_STEP)
  {
      Refresh_Steps_scr(&Msg_Lvgl_receive.step_message.steps,&Msg_Lvgl_receive.step_message.Kcal);
  }else if (Msg_Lvgl_receive.Source==S_MAX30102)
  {
     Refresh_HeartRate_Spo2_scr(&Msg_Lvgl_receive.MAX30102_message.HeartRate,&Msg_Lvgl_receive.MAX30102_message.BloodOxygen,&Msg_Lvgl_receive.MAX30102_message.State);
  }else if (Msg_Lvgl_receive.Source==S_AI)
  {
    Refresh_Ai_scr(&Msg_Lvgl_receive.Ai_message.score,Msg_Lvgl_receive.Ai_message.str);
  }
  
  
}


void RTC_TASK()
{
  MyRTC_t RTC_send={0};
  
  while(1)
  {

		Rtc_gettime();
    RTC_send.Date=gdate.Date;
    RTC_send.Year=gdate.Year;
    RTC_send.Month=gdate.Month;
    RTC_send.WeekDay=gdate.WeekDay;
    RTC_send.Hours=gtime.Hours;
    RTC_send.Minutes=gtime.Minutes;
    RTC_send.Seconds=gtime.Seconds;

    xQueueSendToBack(RTC_Queue,&RTC_send,0);
    
		Uart1_printf("%d-%d-%d-%d\n",RTC_send.Year+2000,RTC_send.Month,RTC_send.Date,RTC_send.WeekDay);
		Uart1_printf("%02d:%02d:%02d\n",RTC_send.Hours,RTC_send.Minutes,RTC_send.Seconds);
    
		
    vTaskDelay(1000*10);

  }
}

void AHT20_TASK()
{
  AHT20_t AHT20_send;
  AHT20_send.Tempature=0;
  AHT20_send.Humidity=0;
  while(1)
  {
    AHT20_Getdata(&AHT20_send.Tempature,& AHT20_send.Humidity);
		Uart1_printf("%.1f  %.1f%% ",AHT20_send.Tempature, AHT20_send.Humidity);
    xQueueSendToBack(AHT20_Queue,&AHT20_send,0);
    vTaskDelay(1000*5);
  }
}

void MAX30102_TASK()
{		
	  MAX30102_t MAX30102_send={0};
		Moving_average_filterInit(&Max30102_Filter);
    uint32_t r=0,i=0;
    
    while (1)
    {
   
  MAX30102_send.State=MAX30102_Measure(&MAX30102_send.HeartRate,&MAX30102_send.BloodOxygen,&r,&i);
  xQueueSendToBack(MAX30102_Queue,&MAX30102_send,0);
	if(MAX30102_send.State==0)
	{
//		Uart1_printf("Place finger...  \n ");
	}
	else if(MAX30102_send.State==-1)
	{

		Uart1_printf("peaks shao...    \n");
	}
	else 
	{

		Uart1_printf("%d  %.0f%%   \r\n",MAX30102_send.HeartRate,MAX30102_send.BloodOxygen);
	}

  }
    
}


void Steps_Detection_TASK()
{
  uint8_t num=0;
  
  Step_t MY_Steps={0};
  float Stepsacc_magnitude=0;
  while (1)
  {
      xQueueReceive(Step_Queue,&Stepsacc_magnitude,portMAX_DELAY);
    	Steps_detect(&Stepsacc_magnitude,&num,&MY_Steps.steps,&MY_Steps.Kcal);
      xQueueSendToBack(Stepdetect_Queue,&MY_Steps,0);

      vTaskDelay(100);

  }
  

}

void FalldownDetection_TASK()
{
	uint8_t Flag_falldown=0;
	MPU6050Data_t Indata={0};
  Data_init(&Indata);
	
	while(1)
	{
		
	xQueueReceive(Falldown_Queue,&Indata,portMAX_DELAY);
	Flag_falldown=Falldown_Detect(&Indata.Acc_magnitude,&Indata.Angle_x,&Indata.Angle_y,&Indata.Angle_z);
  if(Flag_falldown)
	{
  xQueueSendToBack(FDdetect_Queue,&Flag_falldown,0);
  Uart1_printf("!!!!!!!!!!!!!fall!!!!!!!!!!!!!\r\n");
  Flag_falldown=0;
	}
  
  vTaskDelay(200);
	
	}


  
}


void Lvgl_TASK()
{
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();

	
	my_gui();
  while (1)
  {
    lv_timer_handler();
		LVGLProcess_Messages();

    vTaskDelay(5);
  }
  
}


/* USER CODE END FunctionPrototypes */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  vPortDefineHeapRegions(Heap_area);
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
	//从中断接收MPU6050数据的队列
	Step_Queue=xQueueCreate(20,sizeof(float));
  Falldown_Queue=xQueueCreate(15,sizeof(MPU6050Data_t));  
  
	//发数据到 数据分发任务 的队列
  RTC_Queue=xQueueCreate(5,sizeof(MyRTC_t));
  AHT20_Queue=xQueueCreate(5,sizeof(AHT20_t));
  MAX30102_Queue=xQueueCreate(5,sizeof(MAX30102_t));
  Stepdetect_Queue=xQueueCreate(5,sizeof(Step_t));
  FDdetect_Queue=xQueueCreate(5,sizeof(uint8_t));

  Dispatch_QueueSet=xQueueCreateSet(25);

  xQueueAddToSet(RTC_Queue,Dispatch_QueueSet);
  xQueueAddToSet(AHT20_Queue,Dispatch_QueueSet);
  xQueueAddToSet(MAX30102_Queue,Dispatch_QueueSet);
  xQueueAddToSet(Stepdetect_Queue,Dispatch_QueueSet);
  xQueueAddToSet(FDdetect_Queue,Dispatch_QueueSet);


  //数据分发任务  发送给lvgl，ble任务的队列
  Lvgl_msg_Queue=xQueueCreate(15,sizeof(Message_t));
  Ble_msg_Queue=xQueueCreate(10,sizeof(Message_t));
	Ai_msg_Queue=xQueueCreate(10,sizeof(Message_t));
  /* USER CODE END RTOS_QUEUES */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  xTaskCreate(Lvgl_TASK,"Lvgl TASK",2000,NULL,osPriorityNormal,NULL);
	xTaskCreate(AI_TASK,"Lvgl AI_TASK",2000,NULL,osPriorityNormal,NULL);
	xTaskCreate(Dispatch_TASK,"Dispatch_TASK",300,NULL,osPriorityNormal,NULL);
	
  xTaskCreate(AHT20_TASK,"AHT20_TASK",200,NULL,osPriorityNormal,NULL);
  xTaskCreate(MAX30102_TASK,"MAX30102_TASK",500,NULL,osPriorityNormal,NULL);
  xTaskCreate(RTC_TASK,"RTC_TASK",200,NULL,osPriorityNormal,NULL);
  xTaskCreate(Steps_Detection_TASK,"Steps_Detection_TASK",200,NULL,osPriorityNormal,NULL);
  xTaskCreate(FalldownDetection_TASK,"FalldownDetection_TASK",200,NULL,osPriorityNormal,NULL);
  xTaskCreate(BLE_TASK,"BLE_TASK",200,NULL,osPriorityNormal,NULL);
  
	 
	HAL_TIM_Base_Start_IT(&htim6);
		
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}
/* USER CODE BEGIN Header_StartDefaultTask */
/**
* @brief Function implementing the defaultTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN defaultTask */
  /* Infinite loop */
  for(;;)
  {

		osDelay(1);
		
  }
  /* USER CODE END defaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

