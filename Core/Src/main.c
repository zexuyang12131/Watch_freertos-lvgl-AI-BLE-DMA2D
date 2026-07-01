/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os2.h"
#include "adc.h"
#include "dcache.h"
#include "dma2d.h"
#include "gpdma.h"
#include "i2c.h"
#include "icache.h"
#include "rtc.h"
#include "sai.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "app_x-cube-ai.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FRAME.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint32_t n=0;
volatile uint8_t flag=0;
float a=0.95238;
uint16_t cnt=0;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int16_t Acc_x,Acc_y,Acc_z,Gyro_x,Gyro_y,Gyro_z;
float Angel_x,Angel_y,Angel_z;
float Angel_accx,Angel_accy,Angel_accz;
float Angel_gyrox,Angel_gyroy,Angel_gyroz;

MPU6050Data_t Outdata;
uint8_t data[6];
char state[15];
uint16_t Touch_x=0,Touch_y=0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

#define RAD_TO_DEG 57.2958f

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
//	SystemCoreClockUpdate();
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_GPDMA1_Init();
  MX_DMA2D_Init();
  MX_SAI1_Init();
  MX_USART1_UART_Init();
  MX_RTC_Init();
  MX_ICACHE_Init();
  MX_SPI1_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_I2C2_Init();
  MX_ADC1_Init();
  MX_I2C3_Init();
  MX_TIM6_Init();
  MX_DCACHE1_Init();
  MX_X_CUBE_AI_Init();
  /* USER CODE BEGIN 2 */
//	Rtc_settime();

	Delay_init();
	AHT20_Init();
	
	st7789_init();
	st7789_clear(&WHITE);
	
	uint8_t ID,MPU6050_ID;

	CST816_RESET();
	cst816_init();
	
	Cst816_readbyte(&ID,0xa7,1);
	MPU6050_Init();
	MPU6050_ID=MPU6050_GetID();
	Uart1_printf("MPUID:0X%x ",MPU6050_ID);
  MPU6050_Calibrate();
	Uart1_printf("6050 OK!\n");
	Uart1_printf("CST816ID:%x ack:%d \n",ID,ack);
  
  
	uint8_t MAX30102_ID;
	MAX30102_ID=MAX30102_GetID();
  Uart1_printf("MAX30102_ID:0X%x \n",MAX30102_ID);
	MAX30102_Init();
	
  Data_init(&Outdata);
	
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();
  /* Call init function for freertos objects (in app_freertos.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		

}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE
                              |RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_0;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV1;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = 6;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 1;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_1;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */


void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_4)
	{
		flag=1;
	}
}

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
 if (htim->Instance == TIM6)//5ms
  {

		MPU6050_Getdata(&Acc_x,&Acc_y,&Acc_z,&Gyro_x,&Gyro_y,&Gyro_z);

		float ax=0,ay=0,az=0;
		float gx=0,gy=0,gz=0;
		
		ax=(float)Acc_x/ACC_SCALE;
		ay=(float)Acc_y/ACC_SCALE;
		az=(float)Acc_z/ACC_SCALE;

		gx=(float)Gyro_x/Gyro_factor;
		gy=(float)Gyro_y/Gyro_factor;
		gz=(float)Gyro_z/Gyro_factor;
		
		Angel_gyrox+=gx*0.005;//陀螺仪 飘逸
		Angel_gyroy+=gy*0.005;//对角速度积分
		Angel_gyroz+=gz*0.005;
		
		//运动时 加速度计不可靠
		Angel_accx=atan2(ax,az)*RAD_TO_DEG;//弧度换成角度    加速度计 噪声
		Angel_accy=atan2(ay,az)*RAD_TO_DEG;
		
		//加速度模长
		
		
		Outdata.Acc_magnitude = sqrt(ax*ax + ay*ay + az*az);
		xQueueSendToBackFromISR(Step_Queue,&Outdata.Acc_magnitude,NULL);
			
		float current_a=a;
		if(Outdata.Acc_magnitude>1.2f)
		{
			current_a=0.99f;
		}
		Outdata.Angle_x=current_a*Angel_gyrox+(1-current_a)*Angel_accx;
		Outdata.Angle_y=current_a*Angel_gyroy+(1-current_a)*Angel_accy;
		
    if(Outdata.Angle_x>180) Outdata.Angle_x=180;
		if(Outdata.Angle_x<-180) Outdata.Angle_x=-180;
		if(Outdata.Angle_y>180) Outdata.Angle_y=180;
		if(Outdata.Angle_y<-180) Outdata.Angle_y=-180;
		
		Outdata.Angle_z=Angel_gyroz;

    xQueueSendToBackFromISR(Falldown_Queue,&Outdata,NULL);


		
  }
  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
