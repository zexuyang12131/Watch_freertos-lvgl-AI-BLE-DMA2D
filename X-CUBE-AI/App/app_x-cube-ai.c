
/**
  ******************************************************************************
  * @file    app_x-cube-ai.c
  * @author  X-CUBE-AI C code generator
  * @brief   AI program body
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

 /*
  * Description
  *   v1.0 - Minimum template to show how to use the Embedded Client API
  *          model. Only one input and one output is supported. All
  *          memory resources are allocated statically (AI_NETWORK_XX, defines
  *          are used).
  *          Re-target of the Uart1_printf function is out-of-scope.
  *   v2.0 - add multiple IO and/or multiple heap support
  *
  *   For more information, see the embeded documentation:
  *
  *       [1] %X_CUBE_AI_DIR%/Documentation/index.html
  *
  *   X_CUBE_AI_DIR indicates the location where the X-CUBE-AI pack is installed
  *   typical : C:\Users\[user_name]\STM32Cube\Repository\STMicroelectronics\X-CUBE-AI\7.1.0
  */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

#if defined ( __ICCARM__ )
#elif defined ( __CC_ARM ) || ( __GNUC__ )
#endif

/* System headers */
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#include "app_x-cube-ai.h"
#include "main.h"
#include "ai_datatypes_defines.h"
#include "health.h"
#include "health_data.h"

/* USER CODE BEGIN includes */
#include "frame.h"
/* USER CODE END includes */

/* IO buffers ----------------------------------------------------------------*/

#if !defined(AI_HEALTH_INPUTS_IN_ACTIVATIONS)
AI_ALIGNED(4) ai_i8 data_in_1[AI_HEALTH_IN_1_SIZE_BYTES];
ai_i8* data_ins[AI_HEALTH_IN_NUM] = {
data_in_1
};
#else//指针数组，成员指向输入数据缓冲区（用户使用）
ai_i8* data_ins[AI_HEALTH_IN_NUM] = {
NULL
};
#endif

#if !defined(AI_HEALTH_OUTPUTS_IN_ACTIVATIONS)
AI_ALIGNED(4) ai_i8 data_out_1[AI_HEALTH_OUT_1_SIZE_BYTES];
AI_ALIGNED(4) ai_i8 data_out_2[AI_HEALTH_OUT_2_SIZE_BYTES];
ai_i8* data_outs[AI_HEALTH_OUT_NUM] = {
data_out_1,
data_out_2
};
#else//指针数组，成员指向输出数据缓冲区
ai_i8* data_outs[AI_HEALTH_OUT_NUM] = {
NULL,
NULL
};
#endif

/* Activations buffers -------------------------------------------------------*/

AI_ALIGNED(32)
static uint8_t pool0[AI_HEALTH_DATA_ACTIVATION_1_SIZE];

ai_handle data_activations0[] = {pool0};//模型内部的激活区

/* AI objects ----------------------------------------------------------------*/

static ai_handle health = AI_HANDLE_NULL;

static ai_buffer* ai_input;
static ai_buffer* ai_output;

static void ai_log_err(const ai_error err, const char *fct)
{
  /* USER CODE BEGIN log */
  if (fct)
    Uart1_printf("TEMPLATE - Error (%s) - type=0x%02x code=0x%02x\r\n", fct,
        err.type, err.code);
  else
    Uart1_printf("TEMPLATE - Error - type=0x%02x code=0x%02x\r\n", err.type, err.code);

  do {} while (1);
  /* USER CODE END log */
}

static int ai_boostrap(ai_handle *act_addr)
{
  ai_error err;

  /* Create and initialize an instance of the model */
  err = ai_health_create_and_init(&health, act_addr, NULL);
  if (err.type != AI_ERROR_NONE) {
    ai_log_err(err, "ai_health_create_and_init");
    return -1;
  }

  ai_input = ai_health_inputs_get(health, NULL);//ai_buffer指针，指向网络输入数组首地址
  ai_output = ai_health_outputs_get(health, NULL);
//零拷贝共享模式
#if defined(AI_HEALTH_INPUTS_IN_ACTIVATIONS)
  /*  In the case where "--allocate-inputs" option is used, memory buffer can be
   *  used from the activations buffer. This is not mandatory.
   */
  for (int idx=0; idx < AI_HEALTH_IN_NUM; idx++) {
	data_ins[idx] = ai_input[idx].data;
  //ai_input[idx].data 指向的是 pool0 中划分给输入的区域
  }
#else
  for (int idx=0; idx < AI_HEALTH_IN_NUM; idx++) {
	  ai_input[idx].data = data_ins[idx];
  }
#endif

#if defined(AI_HEALTH_OUTPUTS_IN_ACTIVATIONS)
  /*  In the case where "--allocate-outputs" option is used, memory buffer can be
   *  used from the activations buffer. This is no mandatory.
   */
  for (int idx=0; idx < AI_HEALTH_OUT_NUM; idx++) {
	data_outs[idx] = ai_output[idx].data;
  }
#else
  for (int idx=0; idx < AI_HEALTH_OUT_NUM; idx++) {
	ai_output[idx].data = data_outs[idx];
  }
#endif

  return 0;
}

static int ai_run(void)
{
  ai_i32 batch;

  batch = ai_health_run(health, ai_input, ai_output);
  if (batch != 1) {
    ai_log_err(ai_health_get_error(health),
        "ai_health_run");
    return -1;
  }

  return 0;
}

/* USER CODE BEGIN 2 */
int acquire_and_process_data(ai_i8* data[])
{
	float raw[7]={0};
	xQueueReceive(Ai_msg_Queue,&Msg_Ai_receive,portMAX_DELAY);
	
	raw[0]=(float)Msg_Ai_receive.MAX30102_message.HeartRate;
	 Uart1_printf("%.1f  \r\n",raw[0]);
	raw[1]=Msg_Ai_receive.MAX30102_message.BloodOxygen;
	raw[2]=(float)Msg_Ai_receive.step_message.steps;
	raw[3]=(float)Msg_Ai_receive.step_message.Kcal;
	raw[4]=(float)Msg_Ai_receive.Flag_fd;
	raw[5]=Msg_Ai_receive.Aht20_message.Tempature;
	raw[6]=Msg_Ai_receive.Aht20_message.Humidity;

  const float min[7] = {40.0f, 85.0f, 0.0f, 0.0f, 0.0f, -10.0f, 10.0f};
  const float max[7] = {180.0f, 100.0f, 20000.0f, 500.0f, 1.0f, 50.0f, 95.0f};

  float norm[7];
  for (int i = 0; i < 7; i++) {
        norm[i] = (raw[i] - min[i]) / (max[i] - min[i]);
        if (norm[i] < 0.0f) norm[i] = 0.0f;
        if (norm[i] > 1.0f) norm[i] = 1.0f;
    }
	
  memcpy(data[0],norm,7*sizeof(float));

  return 0;
}

static const char* advice_strings[] = {
    "Excellent health! Keep it up!",                     // 0
    "Good health condition.",                            // 1
    "Fair health, consider improvements.",               // 2
    "Poor health status, attention needed.",             // 3
    "Critical health! Seek medical attention!",          // 4
    "FALL DETECTED - Check for injuries!",               // 5
    "FALL DETECTED - Seek assistance immediately!",      // 6
    "SpO2 low - Breathe deeply and rest.",               // 7
    "SpO2 critically low - Seek medical help!",          // 8
    "HR elevated - Relax and hydrate.",                  // 9
    "HR too high - Rest and monitor.",                   // 10
    "HR dangerously high - Seek medical attention!",     // 11
    "HR low - If symptomatic, consult doctor.",          // 12
    "Env temp high - Seek cooler area!",                 // 13
    "Env temp very high - Heat danger! Cool down now!",  // 14
    "Env temp low - Warm up gradually.",                 // 15
    "Env temp freezing - Risk of hypothermia!",          // 16
    "Env humidity high - Ensure ventilation.",           // 17
    "Env humidity very high - Mold risk! Dehumidify.",   // 18
    "Env humidity low - Too dry, humidify.",             // 19
    "Env humidity extremely low - Health risk!"          // 20
};

static const char* get_advice(float* risk, float score_val)
{
    /* 优先级1：跌倒检测 */
    if (risk[2] > 0.5f) {
        return advice_strings[6];   // "FALL DETECTED - Seek assistance immediately!"
    }

    /* 优先级2：血氧过低 */
    if (risk[1] > 0.5f) {
        return advice_strings[8];   // "SpO2 critically low - Seek medical help!"
    }

    /* 优先级3：心率异常（根据风险强度细分） */
    if (risk[0] > 0.5f) {
        if (risk[0] > 0.8f) {
            return advice_strings[11];  // "HR dangerously high - Seek medical attention!"
        } else if (risk[0] > 0.65f) {
            return advice_strings[10];  // "HR too high - Rest and monitor."
        } else {
            return advice_strings[9];   // "HR elevated - Relax and hydrate."
        }
    }

    /* 优先级4：环境温度异常（默认视为高温，可根据实际模型调整） */
    if (risk[3] > 0.5f) {
        if (risk[3] > 0.8f) {
            return advice_strings[14];  // "Env temp very high - Heat danger! Cool down now!"
        } else {
            return advice_strings[13];  // "Env temp high - Seek cooler area!"
        }
    }

    /* 优先级5：环境湿度异常（默认视为高湿） */
    if (risk[4] > 0.5f) {
        if (risk[4] > 0.8f) {
            return advice_strings[18];  // "Env humidity very high - Mold risk! Dehumidify."
        } else {
            return advice_strings[17];  // "Env humidity high - Ensure ventilation."
        }
    }

    /* 优先级6：无风险标志，依据健康评分 */
    if (score_val >= 80.0f) {
        return advice_strings[0];   // "Excellent health! Keep it up!"
    } else if (score_val >= 60.0f) {
        return advice_strings[1];   // "Good health condition."
    } else if (score_val >= 40.0f) {
        return advice_strings[2];   // "Fair health, consider improvements."
    } else if (score_val >= 20.0f) {
        return advice_strings[3];   // "Poor health status, attention needed."
    } else {
        return advice_strings[4];   // "Critical health! Seek medical attention!"
    }
}


int post_process(ai_i8* data[])
{
	static Message_t Msg_Ai={0};
  float *score=(float*)(data[0]);
	Msg_Ai.Ai_message.score=(*score)*100.0f;
	
  float *risk=(float *)(data[1]);

  const char *advice=get_advice(risk, Msg_Ai.Ai_message.score);
	strcpy(Msg_Ai.Ai_message.str,advice);
	Msg_Ai.Source=S_AI;
	xQueueSendToBack(Lvgl_msg_Queue,&Msg_Ai,0);
  Uart1_printf("%.1f  \r\n%s\r\n",Msg_Ai.Ai_message.score,Msg_Ai.Ai_message.str);
 


  return 0;
}
/* USER CODE END 2 */

/* Entry points --------------------------------------------------------------*/

void MX_X_CUBE_AI_Init(void)
{
    /* USER CODE BEGIN 5 */
  Uart1_printf("\r\nTEMPLATE - initialization\r\n");

  ai_boostrap(data_activations0);
    /* USER CODE END 5 */
}

void MX_X_CUBE_AI_Process(void)
{
    /* USER CODE BEGIN 6 */
  int res = -1;
  if (health) {
      /* 1 - acquire and pre-process input data */
      res = acquire_and_process_data(data_ins);
      /* 2 - process the data - call inference engine */
      if (res == 0)
        res = ai_run();
      /* 3- post-process the predictions */
      if (res == 0)
        res = post_process(data_outs);
				
  }

  if (res) {
    ai_error err = {AI_ERROR_INVALID_STATE, AI_ERROR_CODE_NETWORK};
    ai_log_err(err, "Process has FAILED");
  }
    /* USER CODE END 6 */
}
#ifdef __cplusplus
}
#endif
