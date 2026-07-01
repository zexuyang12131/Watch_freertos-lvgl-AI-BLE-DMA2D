#include "MAX30102.h"
/*
低功耗：采样率 led电流 闲置时候关闭模式
*/
#include "filter.h"
uint8_t MAX30102_GetID(void)
{
    uint8_t id = 0;
    HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_PART_ID,I2C_MEMADD_SIZE_8BIT, &id, 1, 10);
    return id;
}

void MAX30102_Init()
{   uint8_t temp=0x40;
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_MODE_CONFIG,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
		//软复位
		uint8_t status=0x00;
		do
		{
			HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_MODE_CONFIG,I2C_MEMADD_SIZE_8BIT,&status,1,10);
		}while(status&0x40);//等待软复位完成(reset位清0)
		
		temp=0x40;//只使能新数据就绪中断
		HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_INTR_ENABLE_1,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
    temp=0x00;
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_INTR_ENABLE_2,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
		temp=0x1f;//FIFO满了自动回0 重新接收
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_FIFO_CONFIG,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
    temp=0x07;
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_MODE_CONFIG,I2C_MEMADD_SIZE_8BIT,&temp,1,10);//不关闭不复位，心率血氧模式
    temp=0x67;//18位adc 100hz 
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_SPO2_CONFIG,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
    temp=0x7f;//led工作电流大小
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_LED1_PA  ,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
    HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_LED2_PA  ,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
		//2时隙模式 6字节 时隙1红光
		temp=0x21;
		HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS, MAX30102_REG_LED_CTRL1 ,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
		temp=0x00;
		HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS, MAX30102_REG_LED_CTRL2  ,I2C_MEMADD_SIZE_8BIT,&temp,1,10);
}

void MAX30102_ResetFifo()
{
	uint8_t zero[3]={0,0,0};
	HAL_I2C_Mem_Write(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_FIFO_WR_PTR,I2C_MEMADD_SIZE_8BIT,zero,3,10);
}

uint8_t MAX30102_Getcount()
{
    uint8_t temp=0;
    uint8_t wr=0,rd=0;
		HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_FIFO_WR_PTR,I2C_MEMADD_SIZE_8BIT,&wr,1,10);
		HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_FIFO_RD_PTR,I2C_MEMADD_SIZE_8BIT,&rd,1,10);
		int16_t diff=wr-rd;
		if (diff<0) diff+=32;
		temp=diff;
    return temp;
}
//18位adc  
void MAX30102_ReadFIFO(uint32_t *rd,uint32_t *ir)
{		
	/*
	
	FIFO有32个样本，每一个样本1或2通道，一个通道3字节
	adc数据是左对齐在低17位，不管adc分辨率是几位，最高位都在低17位，fifo的18-23位无效
	
	*/
		uint8_t buf[6]={0};
		uint8_t Ppg_ready=0;
		
		do{
			HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_INTR_STATUS_1,I2C_MEMADD_SIZE_8BIT,&Ppg_ready,1,20);
			vTaskDelay(2);
			}while(!(Ppg_ready&0x40));//Ppg_ready位为1表示数据就绪
		
    HAL_I2C_Mem_Read(&hi2c3,MAX30102_ADDRESS,MAX30102_REG_FIFO_DATA ,I2C_MEMADD_SIZE_8BIT,buf,6,20);
    *rd=(buf[0]<<16)|(buf[1]<<8)|buf[2];
		*rd&=0x03ffff;
		*ir=(buf[3]<<16)|(buf[4]<<8)|buf[5];
		*ir&=0x03ffff;

}
typedef struct
{
	
	uint32_t Red_value;
	uint32_t Time_ms;
	
}Redlight;
#define RED_VALUE_MIN 20000
#define NUM 1000 //1秒100个样本（100hz），10个测量周期
#define THRESHOLD 5000
#define MS_MIN 300//对应200BPM
#define MS_MAX 1200//对应50BPM
#define S 0.05
/*


*/


int8_t MAX30102_Measure(uint8_t *HeartRate,float *BloodOxygen,uint32_t *rd,uint32_t *ir)//100hz
{
		
		/*
	心率采用峰值检测法:
	原理：心脏舒张，血液变少，吸收的红光少，反射的多，adc就大，统计两次峰值之间的时间
		*/
	static Redlight RD[NUM]={0};
	static uint32_t rate[NUM]={0};	
	static uint32_t ir_buf[NUM]={0};	
	
	uint32_t rd_mean=0;
	uint32_t ir_mean=0;
	uint32_t rd_max=0,ir_max=0;
	uint32_t rd_min=0,ir_min=0;
	memset(RD,0,NUM);
	memset(rate,0,NUM);
	memset(ir_buf,0,NUM);
	MAX30102_ResetFifo();
	uint16_t nofinger_cnts=0;
	
	for(uint16_t i=0;i<NUM ;i++)
	{	
		MAX30102_ReadFIFO(rd,ir);
		*rd=Moving_average_filter(&Max30102_Filter,*rd);
		*ir=Moving_average_filter(&Max30102_Filter,*ir);
		
		if(*rd<RED_VALUE_MIN)
		{
			nofinger_cnts++;
		}
		if(nofinger_cnts>10)
		{	
			nofinger_cnts=0;
			return 0;//没检测到手指，直接返回
		}
		
		RD[i].Red_value=*rd;
		ir_buf[i]=*ir;
		RD[i].Time_ms=HAL_GetTick();
		if(i==0)
		{		rd_max=rd_min=*rd;
				ir_max=ir_min=*ir;
		}
		rd_mean+=RD[i].Red_value;
		ir_mean+=ir_buf[i];
		if(RD[i].Red_value>rd_max) rd_max=RD[i].Red_value;
		if(RD[i].Red_value<rd_min) rd_min=RD[i].Red_value;
		if(ir_buf[i]>ir_max) ir_max=ir_buf[i];
		if(ir_buf[i]<ir_min) ir_min=ir_buf[i];
	}
	
	rd_mean/=NUM ;//均值
	ir_mean/=NUM ;
	uint32_t rd_range=rd_max-rd_min;//红光幅度
	uint32_t ir_range=ir_max-ir_min;//红外幅度 视作交流分量
	uint32_t peak_times=0,last_peak_times=0;
	uint16_t cnt=0;
	uint32_t peak_threshold=rd_mean+rd_range*S;
	float rd_ac=(float)(rd_range);
	float ir_ac=(float)(ir_range);
	float rd_dc=rd_mean;
	float ir_dc=ir_mean;
	//R = (Red_AC / Red_DC) / (IR_AC / IR_DC)

	float R=(rd_ac/rd_dc)/(ir_ac/ir_dc);

	
	for(uint16_t i=1;i<NUM-1;i++)
	{	
		//大于峰值阈值，且是局部最大值
		if(RD[i].Red_value>peak_threshold&&RD[i].Red_value>RD[i+1].Red_value&&RD[i].Red_value>RD[i-1].Red_value)
		{	
				peak_times=RD[i].Time_ms;
			if(last_peak_times!=0)//筛掉第一个峰值，避免无效时间差
			{
				if(peak_times-last_peak_times>=MS_MIN&&peak_times-last_peak_times<=MS_MAX)
				{
					rate[cnt]=peak_times;
					cnt++;
				}
			}

			last_peak_times=peak_times;
				
		}
		
	}
		
	
	if(cnt<3) return -1;
	
	uint32_t rate_mean=0;
	for(uint16_t i=0;i<cnt-1;i++)
	{
		rate_mean+=(rate[i+1]-rate[i]);
	}
	rate_mean=rate_mean/(cnt-1);
	*HeartRate=60000/rate_mean;
	if(*HeartRate<50||*HeartRate>200) return -1;
	
	*BloodOxygen=110.0-9.0*R;
	if(*BloodOxygen>100) *BloodOxygen=100;
	return 1;
}