#include "cst816.h"
#define TP_WID 235
#define TP_HEI 231
//��̬ģʽ      �͹���Ҫ˯��ģʽ��0xe5�Ĵ��� 0x03��  ����ģʽ����ⲻ������0xfe�Ĵ�����
void RST(GPIO_PinState val)//PB5
{
		if(val)
	{
		GPIOB->BSRR|=(0x01<<5);
	}
	else GPIOB->BRR|=(0x01<<5);
	
}

void CST816_RESET()
{
	RST(0);
	HAL_Delay(10);
	RST(1);
	HAL_Delay(100);	
}
uint8_t ack=0;

void Cst816_writebyte(uint8_t *data,uint8_t address,uint8_t num)
{
	MYI2C_start();
	MYI2C_sendbyte(0x2a);
	ack=MYI2C_receack();
	
	MYI2C_sendbyte(address);
	ack=MYI2C_receack();
	
	while(num--)
	{
		MYI2C_sendbyte(*data++);
		ack=MYI2C_receack();
	}
	MYI2C_stop();
	
}
void Cst816_writeonebyte(uint8_t data,uint8_t address)
{
	MYI2C_start();
	MYI2C_sendbyte(0x2a);
	ack=MYI2C_receack();
	
	MYI2C_sendbyte(address);
	ack=MYI2C_receack();
	
	MYI2C_sendbyte(data);
	ack=MYI2C_receack();

	MYI2C_stop();
}
uint8_t Cst_tosend[]={0xff,0xf0};
void cst816_init()//д��ַ0x2a
{
	Cst816_writebyte(Cst_tosend,0xe5,1);
	Cst816_writebyte(&Cst_tosend[1],0xfe,1);
	Cst816_writeonebyte(0x01,0xec);//使能双击
	
}

void Cst816_readbyte(uint8_t *readbuf,uint8_t address,uint8_t num)
{
	MYI2C_start();
	MYI2C_sendbyte(0x2a);
	ack=MYI2C_receack();	
	
	MYI2C_sendbyte(address);
	ack=MYI2C_receack();
	
	MYI2C_start();
	MYI2C_sendbyte(0x2b);
	ack=MYI2C_receack();
	
	while(num--)
	{
		*readbuf++=MYI2C_readbyte();
		
		if(num) MYI2C_sendack();
		else MYI2C_sendnoack();
		
	}

	MYI2C_stop();
}

void Cst816_TouchDetect(uint8_t *data,uint16_t *x,uint16_t *y,char *state)
{
		Cst816_readbyte(data,0x01,6);

		*x=((data[2]&0x000f)<<8)|data[3];
//		*x=(*x *WIDTH)/TP_WID;
		*y=((data[4]&0x000f)<<8)|data[5];
		*y=abs(HEIGHT-1-*y);
//		*y=(*y *HEIGHT)/TP_HEI;
	
		switch(data[0])
		{
			case 0x00:strcpy(state,"NULL 	 ");break;
			case 0x01:strcpy(state,"UP 		 ");break;
			case 0x02:strcpy(state,"DOWN 	 ");break;
			case 0x03:strcpy(state,"LEFT 	 ");break;
			case 0x04:strcpy(state,"RIGHT  ");break;
			case 0x05:strcpy(state,"CLICK  ");break;
			case 0x0B:strcpy(state,"DOUBLE ");break;
			case 0x0C:strcpy(state,"LONG ");break;
		}
		
}

