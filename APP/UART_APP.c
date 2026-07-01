#include "UART_APP.h"
uint8_t Uart_buf[50];

void Uart1_printf(const char *format,...)
{	char str[100];
	va_list arg;
	va_start(arg,format);
	vsprintf(str,format,arg);
	va_end(arg);
	HAL_UART_Transmit(&huart1,(const uint8_t *)str,strlen((const char *)str),100);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	
	if(huart->Instance==huart1.Instance)
	{
		Uart1_printf("%s",(const char *)Uart_buf);
		memset(Uart_buf,0,sizeof(Uart_buf));
	}
}


void Uart3_sendhex()
{
	uint8_t Data_send[16]={0xAA,0xEE,0x4B,0x62,0x13,0x88,0x00,0xFA,0x24,0x32,0x32,0x01,0x07,0x1E,0xF0,0xE5};
	HAL_UART_Transmit(&huart3,Data_send,sizeof(Data_send),10);
}

void Spp_progress(Message_t *msg)
{

	uint8_t Data_send[16]={0};
	uint32_t sum=0;
	Data_send[0]=0xAA;
	Data_send[1]=0xEE;//帧头

	Data_send[2]=msg->MAX30102_message.HeartRate;
	Data_send[3]=(uint8_t)msg->MAX30102_message.BloodOxygen;

	Data_send[4]=((msg->step_message.steps&0XFF00)>>8);
	Data_send[5]=(msg->step_message.steps&0XFF);

	Data_send[6]=((msg->step_message.Kcal&0XFF00)>>8);
	Data_send[7]=(msg->step_message.Kcal&0XFF);

	int16_t temp_scaled = (int16_t)(msg->Aht20_message.Tempature * 100); 
	Data_send[8] = (uint8_t)(temp_scaled >> 8);  // 高字节
	Data_send[9] = (uint8_t)(temp_scaled & 0xFF); // 低字节

	Data_send[10]=(uint8_t)msg->Aht20_message.Humidity;

	Data_send[11]=msg->Flag_fd;

	Data_send[12]=0X07;
	Data_send[13]=0X17;

	for(uint8_t i=2;i<14;i++)
	{
		 sum+=Data_send[i];
	}

	Data_send[14]=sum&0xFF;//校验和

	Data_send[15]=0xE5;//帧尾

	HAL_UART_Transmit(&huart3,Data_send,sizeof(Data_send),10);

}
