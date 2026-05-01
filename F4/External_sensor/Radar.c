#include "Radar.h"

Radar_struct Radar;

static u8 state = 0, data_count = 0, data_sum = 0, data_len = 0;
static u8 buf[100] = {0};

void Radar_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);

	RCC_AHB1PeriphClockCmd(Radar_RCC_Work, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = Radar_Pin_Work;
	GPIO_Init(Radar_GPIO_Work, &GPIO_InitStructure);

	GPIO_ResetBits(Radar_GPIO_Work, Radar_Pin_Work);

    Radar.Location_X = 0;
    Radar.Location_Y = 0;
    Radar.Location_Z = 0;
    Radar.Velocity_X = 0;
    Radar.Velocity_Y = 0;
    Radar.Velocity_Z = 0;
    Radar.YAW = 0.0f;
}

void Radar_Updata(void)
{
    switch(buf[0])
    {
        case 0x01://位置数据
        {

            break;
        }
        case 0x02://速度数据
        {

            break;
        }
        default:
            break;
    }

    if(buf[0] == 0x01)
    {
		ANO_DT_Send_MY_DATA(0xF6,2,Radar.Location_X,Radar.Location_Y,Radar.Location_Z);
    }
    else if(buf[0] == 0x02)
    {
        ANO_DT_Send_MY_DATA(0xF7,2,Radar.Velocity_X,Radar.Velocity_Y,(int)(Radar.YAW*100));
    }
}

void Radar_GetOneByte(u8 data)
{
    if(state == 0 && data == 0xEF)		//帧头
    {
        data_len = 0;
        state = 1;
    }
    else if(state == 1)
    {
        data_len = data;		//数据长度
        data_sum = 0;
        data_count = 0;
        state = 2;
    }
    else if(state == 2 && data_count < data_len)
    {
        buf[data_count++] = data;	//数据内容
        data_sum += data;
        if(data_count >= data_len)
            state = 3;
    }
    else if(state == 3 && data == data_sum)	//校验和
    {
        state = 4;
    }
    else if(state == 4 && data == 0xFE)		//帧尾
    {
        Radar_Updata();
        state = 0;
    }
    else
    {
        state = 0;		//异常，重新接收
    }
}
