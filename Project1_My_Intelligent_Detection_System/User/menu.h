#pragma once

#include "stdint.h"

/* ====== 结构体 ====== */
typedef struct
{
    uint16_t temp_threshold;    /* 温度阈值 */
    uint16_t hum_threshold;     /* 湿度阈值 */
    uint16_t mq2_threshold;     /* 烟雾浓度阈值 */
    uint16_t fan_threshold;     /* 风扇阈值 */
} threshold_t;

/* ====== 对外接口 ====== */
void Menu_1_Display_Data(void);//default

void Menu_2_Display_Threshold(uint8_t num);
void Menu_3_Display_Wifi(uint8_t num);         //num 选中的行数（反色处理）

void Menu_4_Display_Wifi_Connect(uint8_t num); //num 进度

// extern uint8_t now_menu;
