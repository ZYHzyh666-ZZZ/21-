#ifndef __RADAR_H
#define __RADAR_H

#include "ALL_include.h"

#define Radar_RCC_Work RCC_AHB1Periph_GPIOA
#define Radar_GPIO_Work GPIOA
#define Radar_Pin_Work GPIO_Pin_8


typedef struct
{
    s16 Location_X;		//雷达位置X数据
    s16 Location_Y;		//雷达位置Y数据
    s16 Location_Z;		//雷达位置Z数据

    s16 Velocity_X;		//雷达速度X数据
    s16 Velocity_Y;		//雷达速度Y数据
    s16 Velocity_Z;		//雷达速度Z数据

    double YAW;         //雷达航向角数据

}Radar_struct;

extern Radar_struct Radar;

void Radar_init(void);              //初始化
void Radar_GetOneByte(u8 data);

#endif
