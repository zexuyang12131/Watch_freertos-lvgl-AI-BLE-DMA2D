#include "st7789.h"
/*
SCL = A1
SDA = A12  MOSI
RES = C9
DC  = A11   1发数据 0发命令
BLK = A0
CS  = A8
*/


//DMA2D 作用：代替CPU填充帧缓冲区
//void SCK(GPIO_PinState bit)
//{
//	if(bit)
//	{
//		GPIOA->BSRR|=(0x01<<5);
//	}
//	else GPIOA->BRR|=(0x01<<5);
//}
//void SDA(GPIO_PinState bit)
//{
//	if(bit)
//	{
//		GPIOA->BSRR|=(0x01<<7);
//	}
//	else GPIOA->BRR|=(0x01<<7);
//}

uint16_t WHITE=0xFFFF;
uint16_t BLACK=0x0000	;  
uint16_t BLUE=0x001F  ;
uint16_t BRED=0XF81F;
uint16_t GRED=0XFFE0;
uint16_t GBLUE=0X07FF;
uint16_t RED =0xF800;
uint16_t MAGENTA =0xF81F;
uint16_t GREEN=0x07E0;
uint16_t CYAN=0x07FF;
uint16_t YELLOW=0xFFE0;
uint16_t BROWN=0XBC40 ;
uint16_t BRRED=0XFC07 ;
uint16_t GRAY=0X8430 ;


void RES(GPIO_PinState bit)//C9
{
	if(bit)
	{
		GPIOC->BSRR|=(0x01<<9);
	}
	else GPIOC->BRR|=(0x01<<9);
}
void CS(GPIO_PinState bit)//A8
{
	if(bit)
	{
		GPIOA->BSRR|=(0x01<<8);
	}
	else GPIOA->BRR|=(0x01<<8);
}
void DC(GPIO_PinState bit)//A11
{
	if(bit)
	{
		GPIOA->BSRR|=(0x01<<11);
	}
	else GPIOA->BRR|=(0x01<<11);
}
void LEDK(GPIO_PinState bit)
{
	if(bit)
	{
		GPIOA->BSRR|=(0x01);
	}
	else GPIOA->BRR|=(0x01);
}


void St7789_sendbyte(uint8_t data)
{
	HAL_SPI_Transmit_DMA(&hspi1,&data,1);
	while (HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY);
}



void st7789_sendcommand(uint8_t command)
{
	DC(0);
	CS(0);
	HAL_SPI_Transmit_DMA(&hspi1,&command,1);
	while (HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY);
	CS(1);
	DC(1);
}

void St7789_senddatas(uint8_t *buf,uint16_t num)
{
	CS(0);

	HAL_SPI_Transmit_DMA(&hspi1,buf,num);
	while (HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY);

	CS(1);
}



void st7789_senddata(uint8_t data)
{
	DC(1);
	CS(0);
	St7789_sendbyte(data);
	CS(1);
}


void st7789_init()
{
	
	RES(0);
	HAL_Delay(10);
	RES(1);
	HAL_Delay(120);
//	//??????��
	st7789_sendcommand(0x01);
	HAL_Delay(120);
	//????
	st7789_sendcommand(0x11);
	HAL_Delay(120);
	
	st7789_sendcommand(0x36);//y??????? x??????
	st7789_senddata(0x00);
	
	st7789_sendcommand(0x3a);//???????
	st7789_senddata(0x05);
	
	st7789_sendcommand(0xb2);//????
	st7789_senddata(0x0c);
	st7789_senddata(0x0c);
	st7789_senddata(0x00);
	st7789_senddata(0x33);
	st7789_senddata(0x33);
	
	st7789_sendcommand(0xb7);//????
	st7789_senddata(0x05);

	st7789_sendcommand(0xbb);
	st7789_senddata(0x21);
	
	st7789_sendcommand(0xc0);
	st7789_senddata(0x2c);
	
	st7789_sendcommand(0xc2);
	st7789_senddata(0x01);	
	
	st7789_sendcommand(0xc3);
	st7789_senddata(0x15);

	st7789_sendcommand(0xc4);
	st7789_senddata(0x20);	
	
	st7789_sendcommand(0xc6);//???
	st7789_senddata(0x0f);		

	st7789_sendcommand(0xd0);
	st7789_senddata(0xa4);	
	st7789_senddata(0xa1);	
	
	st7789_sendcommand(0xd6);
	st7789_senddata(0xa1);	

	st7789_sendcommand(0xe0);
	st7789_senddata(0xf0);	
	st7789_senddata(0x05);	
	st7789_senddata(0x0e);	
	st7789_senddata(0x08);	
	st7789_senddata(0x0a);	
	st7789_senddata(0x17);	
	st7789_senddata(0x39);	
	st7789_senddata(0x54);	
	st7789_senddata(0x4e);	
	st7789_senddata(0x37);	
	st7789_senddata(0x12);	
	st7789_senddata(0x12);	
	st7789_senddata(0x31);	
	st7789_senddata(0x37);


	st7789_sendcommand(0xE1);
	st7789_senddata(0xF0);
	st7789_senddata(0x10);
	st7789_senddata(0x14);
	st7789_senddata(0x0D);
	st7789_senddata(0x0B);
	st7789_senddata(0x05);
	st7789_senddata(0x39);
	st7789_senddata(0x44);
	st7789_senddata(0x4D);
	st7789_senddata(0x38);
	st7789_senddata(0x14);
	st7789_senddata(0x14);
	st7789_senddata(0x2E);
	st7789_senddata(0x35);
	
	st7789_sendcommand(0xE4); 
	st7789_senddata(0x23);
	st7789_senddata(0x00);
	st7789_senddata(0x00);
	st7789_sendcommand(0x21);
	
	st7789_sendcommand(0x29);
	LEDK(0);
}


void st7789_setwindow(uint16_t x_start,uint16_t x_end,uint16_t y_start,uint16_t y_end)
{
	st7789_sendcommand(0x2a); 
	uint8_t d1[]={(x_start>>8),x_start&0xff,(x_end>>8),x_end&0xff};
	St7789_senddatas(d1,4);

	st7789_sendcommand(0x2b); 
	uint8_t d2[]={(y_start>>8),y_start&0xff,(y_end>>8),y_end&0xff};
	St7789_senddatas(d2,4);
	
	st7789_sendcommand(0x2C);
}




uint8_t d1[WIDTH*2];




void St7789_FillArea_lvgl(uint16_t s_x,uint16_t s_y,uint16_t e_x,uint16_t e_y,uint16_t *color)
{
	st7789_setwindow(s_x,e_x,s_y,e_y);
	uint16_t height=e_y-s_y+1,width=e_x-s_x+1;
	
	for(uint16_t i=0;i<height;i++)
	{	
		for(uint16_t j=0;j<width;j++)
		{
			uint16_t sendcolor=color[i*width+j];
			
			d1[2*j]=sendcolor>>8;
			d1[2*j+1]=sendcolor&0xff;
			
			
		}
		St7789_senddatas(d1,2*width);
	}
	
}
/*
填充一行缓冲区 一行width个点 width*2个字节
*/
void Fill(uint16_t width,uint16_t *color)
{
	 
			for(uint16_t j=0;j<width*2;j+=2)
		{
			d1[j]=*color>>8;
			d1[j+1]=*color&0xff;
			
		}
		
}
//填充纯色区域
void St7789_FillArea(uint16_t s_x,uint16_t s_y,uint16_t e_x,uint16_t e_y,uint16_t *color)
{
	st7789_setwindow(s_x,e_x,s_y,e_y);
	uint16_t height=e_y-s_y+1,width=e_x-s_x+1;
	
	Fill(width,color);
	for(uint16_t i=0;i<height;i++)
	{	
		St7789_senddatas(d1,width*2);
	}
	
}


void st7789_clear(uint16_t *color)
{
	St7789_FillArea(0,0,WIDTH-1,HEIGHT-1,color);
}


void st7789_showchar(uint16_t x,uint16_t y,char char_n,uint16_t text_color,uint16_t back_color)
{
	//8*16 һ���ַ���16���ֽ�
	uint8_t i=0,row=0;
	unsigned char temp;
	st7789_setwindow(x,x+7,y,y+15);
	
	for(row=0;row<16;row++)//1���ֽ���1��,��16��
	{
		temp=ASCII8x16_Table[(char_n-32)*16+row];//ǰ32��Ϊ�����ַ� ascii��-32��Ϊ�˶�Ӧ��ȡģ��
		
		for(i=0;i<8;i++)//ÿһ����8����
		{
			if(temp&0x01)
			{
			uint8_t d[]={text_color>>8,text_color&0xff};
			St7789_senddatas(d,2);
//			st7789_senddata(text_color>>8);		//1�����Ӧһ��16λ�Դ�Ĵ���
//			st7789_senddata(text_color&0xff);
			}
			else
			{
			uint8_t d1[]={back_color>>8,back_color&0xff};
			St7789_senddatas(d1,2);
//			st7789_senddata(back_color>>8);
//			st7789_senddata(back_color&0xff);
			}
			temp>>=1;
		}
		
	}
}

void st7789_showstring(uint16_t x,uint16_t y,const char *string_n,uint16_t text_color,uint16_t back_color)
{
	for(uint8_t i=0;i<strlen(string_n);i++)
	{
		st7789_showchar(x+i*8,y,string_n[i],text_color,back_color);
	}
	
}
//16*16 
void st7789_showchinese(unsigned char *address,uint16_t x,uint16_t y,uint16_t text_color,uint16_t back_color)
{
	uint8_t i=0,row=0;
	uint16_t temp1=0x0000;
	st7789_setwindow(x,x+15,y,y+15);
	for(row=0;row<16;row++)//��16��
	{
		temp1=(address[1+2*row]<<8)|address[0+2*row];
		
		for(i=0;i<16;i++)//һ��16����
		{
					if(temp1&0x01)
			{
			st7789_senddata(text_color>>8);		//1�����Ӧһ��16λ�Դ�Ĵ���
			st7789_senddata(text_color&0xff);
			}
			else
			{
			st7789_senddata(back_color>>8);
			st7789_senddata(back_color&0xff);
			}
			temp1>>=1;
		}
	}
}

void st7789_printf(uint16_t x,uint16_t y,uint16_t text_color,uint16_t back_color,const char *format,...)
{
	char str[100];
	va_list arg;
	va_start(arg,format);
	vsprintf(str,format,arg);
	va_end(arg);
	st7789_showstring(x,y,str,text_color,back_color);
}


void st7789_showpicture(uint16_t x,uint16_t y,const unsigned char *address,uint8_t width,uint8_t height)
{
	st7789_setwindow(x,x+width-1,y,y+height-1);
	uint16_t pack=240;
	for(uint16_t j=0;j<height*2*width/pack;j++)
	{	
		uint8_t d[pack];
		
		for(uint16_t i=0;i<pack;i++)
		{
			d[i]=address[pack*j+i];
		}
		
		St7789_senddatas(d,pack);
	}

}


void St7789_test()
{
		st7789_clear(&WHITE);
		st7789_clear(&RED);
		st7789_clear(&GREEN);
}