#include "myi2c.h"
#define DELAYTM 1

void SCL_OUT(GPIO_PinState val)//PB6
{
		if(val)
	{
		GPIOB->BSRR|=(0x01<<6);
	}
	else GPIOB->BRR|=(0x01<<6);
	
}

void SDA_OUT(GPIO_PinState val)//PB3
{
		if(val)
	{
		GPIOB->BSRR|=(0x01<<3);
	}
	else GPIOB->BRR|=(0x01<<3);
	
}

uint8_t SDA_IN()
{
	uint8_t temp=0;
	if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_3)==SET)
	{
		temp=1;
	}

	return temp;
	
}
void MYI2C_init()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;//有外部上拉
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	SDA_OUT(1);
	SCL_OUT(1);
}


void MYI2C_stop()//scl高电平期间，sda由0变1
{
	SCL_OUT(1);
	
	SDA_OUT(0);
	SDA_OUT(1);
	
}
void MYI2C_start()//scl高电平期间，sda由1变0
{
	SCL_OUT(1);

	SDA_OUT(1);

	SDA_OUT(0);

	SCL_OUT(0);
//	Delay_us(DELAYTM);
}

void MYI2C_sendbyte(uint8_t data)//高位先行
{
	for(uint8_t i=0;i<8;i++)
	{
	//起始后，scl为0，第一次可直接写sda
	if(data&(0x80>>i))
	{
		SDA_OUT(1);
	}
	else SDA_OUT(0);
	
	SCL_OUT(1);//高电平从机读
	Delay_us(DELAYTM);
	SCL_OUT(0);//低电平才允许数据变化
	Delay_us(DELAYTM);
	}

}


uint8_t MYI2C_readbyte()
{
	uint8_t temp=0x00;
	SDA_OUT(1);//主机在接收之前，需要释放SDA总线
	
	for(uint8_t i=0;i<8;i++)
	{
	//起始后，scl为0，第一次从机写sda
		
	SCL_OUT(1);//SCL高电平期间，主机读取数据
	Delay_us(DELAYTM);
	if(SDA_IN())
	{
		temp|=(0x80>>i);
	}
	SCL_OUT(0);//SCL低电平期间，从机变化数据
	Delay_us(DELAYTM);
	
	}

	
	return temp;
}


void MYI2C_sendack()
{

	SDA_OUT(0);
	
	SCL_OUT(1);//SCL高电平，从机读ack
	Delay_us(DELAYTM);
	SCL_OUT(0);//SCL低电平
	Delay_us(DELAYTM);

}

void MYI2C_sendnoack()
{
	

	SDA_OUT(1);
	
	SCL_OUT(1);
	Delay_us(DELAYTM);
	SCL_OUT(0);//SCL低电平
	Delay_us(DELAYTM);

}

uint8_t MYI2C_receack()
{	uint8_t ack=0;
	//发送完一个字节，scl为0
	SDA_OUT(1);//主机在接收之前,释放SDA总线，此刻从机发应答
	
	SCL_OUT(1);
	if(!SDA_IN()) ack=1;//
	Delay_us(DELAYTM);
	SCL_OUT(0);

	Delay_us(DELAYTM);
	return ack;
}



