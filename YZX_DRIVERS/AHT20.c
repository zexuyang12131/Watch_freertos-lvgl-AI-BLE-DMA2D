#include "AHT20.h"
#define DELAYTM 1

void AHT_SDA_OUT(GPIO_PinState val)//C7
{
		if(val)
	{
		GPIOC->BSRR|=(0x01<<7);
	}
	else GPIOC->BRR|=(0x01<<7);
}

void AHT_SCL_OUT(GPIO_PinState val)//C8
{
		if(val)
	{
		GPIOC->BSRR|=(0x01<<8);
	}
	else GPIOC->BRR|=(0x01<<8);
}

uint8_t AHT_SDA_IN()
{
	uint8_t temp=0;
	if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_7)==SET)
	{
		temp=1;
	}

	return temp;
	
}

void AHT_IIC_Init()
{
	AHT_SCL_OUT(1);
	AHT_SDA_OUT(1);
	HAL_Delay(2);
}

void AHT_IIC_Start()
{
	AHT_SCL_OUT(1);
	AHT_SDA_OUT(1);
	AHT_SDA_OUT(0);
	AHT_SCL_OUT(0);
}

void AHT_IIC_Stop()
{
	AHT_SCL_OUT(1);

	AHT_SDA_OUT(0);
	AHT_SDA_OUT(1);
}

void AHT_IIC_Writebyte(uint8_t data)//SCL为0才允许改变sda
{
	for(uint8_t i=0;i<8;i++)
	{
	if(data&(0x80>>i))
	{
		AHT_SDA_OUT(1);
	}
	else AHT_SDA_OUT(0);

	AHT_SCL_OUT(1);
	Delay_us(DELAYTM);
	AHT_SCL_OUT(0);
	Delay_us(DELAYTM);
	}

	
}

uint8_t AHT_IIC_Readbyte()
{
	AHT_SDA_OUT(1);//读取之前，主机释放sda
	uint8_t data=0x00;
	
	for(uint8_t i=0;i<8;i++)
	{

	AHT_SCL_OUT(1);	
	Delay_us(DELAYTM);
	if(AHT_SDA_IN())
	{
		data|=(0x80>>i);
	}
	AHT_SCL_OUT(0);
	Delay_us(DELAYTM);

	}
	return data;

}

void AHT_IIC_Sendack()
{
	 AHT_SDA_OUT(0);

	 AHT_SCL_OUT(1);	
	 Delay_us(DELAYTM);
	 AHT_SCL_OUT(0);	
	 Delay_us(DELAYTM);

}

void AHT_IIC_Sendnack()
{
		AHT_SDA_OUT(1);
	 
	 	AHT_SCL_OUT(1);	
		Delay_us(DELAYTM);
	 	AHT_SCL_OUT(0);	
		Delay_us(DELAYTM);
}

uint8_t AHT_IIC_Readack()
{	AHT_SDA_OUT(1);//读取之前，主机释放sda
	//发送一个字节末尾，scl为0，此时从机发送应答
	uint8_t temp=0;
	AHT_SCL_OUT(1);	
	Delay_us(DELAYTM);
	if(!AHT_SDA_IN()) temp=1;
	
	AHT_SCL_OUT(0);	
	Delay_us(DELAYTM);
	return temp;

}
void AHT_Write(uint8_t *data,uint8_t num)//写地址0x70
{
	AHT_IIC_Start();

	AHT_IIC_Writebyte(0x70);
	AHT_IIC_Readack();
	
	while(num--)
	{
	AHT_IIC_Writebyte(*data++);
	AHT_IIC_Readack();	
	}

	AHT_IIC_Stop();
	
}
void AHT_Writeone(uint8_t data)//写地址0x70
{
	AHT_IIC_Start();

	AHT_IIC_Writebyte(0x70);
	AHT_IIC_Readack();

	AHT_IIC_Writebyte(data);

	AHT_IIC_Stop();
	
}

void AHT_Read(uint8_t *data,uint8_t num)//读地址0x71
{
	AHT_IIC_Start();

	AHT_IIC_Writebyte(0x71);
	AHT_IIC_Readack();

	while(num--)
	{
		*data++=AHT_IIC_Readbyte();
		
		if(num) AHT_IIC_Sendack();
		else AHT_IIC_Sendnack();
	}

	AHT_IIC_Stop();

}

void AHT20_Init()
{
	AHT_IIC_Init();
	uint8_t status=0;
	AHT_Read(&status,1);
	if(!(status&0x08))//未校准
	{
	uint8_t d[]={0xbe,0x08,0x00};//初始化校准命令
	AHT_Write(d,3);
	}

}

void AHT20_measure()
{
	uint8_t d[]={0xac,0x33,0x00};
	AHT_Write(d,3);
	
}


void AHT20_Getdata(float *t,float *h)
{	
	AHT20_measure();
	
	vTaskDelay(80);
	uint8_t Aht20_data[6];
	AHT_Read(Aht20_data,6);
	uint32_t temp=0;
	uint32_t hum=0;
	if((Aht20_data[0]&0x80)==0)//状态字
	{
		hum=(Aht20_data[1]<<12)|(Aht20_data[2]<<4)|((Aht20_data[3]&0xf0)>>4);
		temp=((Aht20_data[3]&0x0f)<<16)|(Aht20_data[4]<<8)|(Aht20_data[5]);
	}
	
	*t=(temp/(1024.0f*1024.0f))*200.0f-50.0f;
	*h=(hum/(1024.0f*1024.0f))*100.0f;
}