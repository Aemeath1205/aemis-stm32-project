#include "menu.h"
#include "oled.h"
#include "mq2.h"
#include "aht20.h"
#include "font.h"
#include <stdio.h>
#include <stdbool.h>

extern uint8_t fan_is_running;
extern threshold_t g_threshold;
extern uint8_t now_menu;

void Menu_1_Display_Data(void)
{
    Oled_String_To_Char(0, 0 , "Tem: ", OLED_8X16);
    Oled_String_To_Char(0, 16, "Hum: ", OLED_8X16);
    Oled_String_To_Char(0, 32, "Mq2: ", OLED_8X16);
    Oled_String_To_Char(0, 48, "Fan: ", OLED_8X16);

    Oled_String_To_Char(8*(4+5+1), 0 , "C"  , OLED_8X16);
    Oled_String_To_Char(8*(4+5+1), 16, "%"  , OLED_8X16);
    Oled_String_To_Char(8*(4+5+1), 32, "ppm", OLED_8X16);
    // Oled_String_To_Char(风扇无)

    Aht20_Start();
    char tmp_data_buf[8];
    sprintf(tmp_data_buf, "%-4.1f", g_data.temperature);
    Oled_String_To_Char(8*5, 0, tmp_data_buf, OLED_8X16);  //显示tmp

    sprintf(tmp_data_buf, "%-4.1f", g_data.humidity);
    Oled_String_To_Char(8*5, 16, tmp_data_buf, OLED_8X16); //显示hum

    Mq2_Start();
    sprintf(tmp_data_buf, "%-4d", (int)mq2_ppm);
    Oled_String_To_Char(8*5, 32, tmp_data_buf, OLED_8X16);

    if(fan_is_running == 1) 
    Oled_String_To_Char(8*5, 48, "ON", OLED_8X16);
    else
    Oled_String_To_Char(8*5, 48, "OFF", OLED_8X16);

    Oled_Update_Buffer_To_Oled();
}

void Menu_2_Display_Threshold(uint8_t num)
{
    Oled_String_To_Char(0, (num-1)*16, ">", OLED_8X16);

    Oled_String_To_Char(8, 0 , "Tem: ", OLED_8X16);
    Oled_String_To_Char(8, 16, "Hum: ", OLED_8X16);
    Oled_String_To_Char(8, 32, "Mq2: ", OLED_8X16);
    Oled_String_To_Char(8, 48, "Fan: ", OLED_8X16);

    Oled_Fixed_Nums_To_String(8*6, 0 , g_threshold.temp_threshold, 4, OLED_8X16);
    Oled_Fixed_Nums_To_String(8*6, 16, g_threshold.hum_threshold , 4, OLED_8X16);
    Oled_Fixed_Nums_To_String(8*6, 32, g_threshold.mq2_threshold , 4, OLED_8X16);
    Oled_Fixed_Nums_To_String(8*6, 48, g_threshold.fan_threshold , 4, OLED_8X16);

    Oled_Invert_Line(num - 1);
    Oled_Update_Buffer_To_Oled();
}

void Menu_3_Display_Wifi(uint8_t num)
{
    Oled_String_To_Char(0, (num-1)*16, ">", OLED_8X16);

    Oled_String_To_Char(8, 0 , "1.Reset Module", OLED_8X16);
    Oled_String_To_Char(8, 16, "2.SoftAP Mode" , OLED_8X16);
    Oled_String_To_Char(8, 32, "3.AirLink Mode", OLED_8X16);

    Oled_Invert_Line(num - 1);
    Oled_Update_Buffer_To_Oled();
}

void Menu_4_Display_Wifi_Connect(uint8_t num)
{
    if(num >= 100)
    {
        Oled_String_To_Char(0, 16, "CONNECT SUCCESS", OLED_8X16);
        Oled_Clear_All();
        Oled_Update_Buffer_To_Oled();
        return;
    }

    Oled_String_To_Char(0, 0, "Connect WIFI...", OLED_8X16);

    char line2_buf[17] = {' ', ' ', ' ', ' ', ' ',
                          ' ', ' ', ' ', ' ', ' ',
                          ' ', ' ', ' ', ' ', ' ',
                          ' ', '\0'};
    line2_buf[0]  = '[';
    line2_buf[11] = ']';

    uint8_t block_num = num / 10;
    if(block_num == 0) block_num = 1;
    for(uint8_t i = 1; i <= block_num; i++)
    {
        line2_buf[i] = '=';
    }
    if(num < 10)
    {
        line2_buf[11+1] = ' ';
        line2_buf[11+2] = num + '0';
    }
    else
    {
        line2_buf[11+1] = num / 10 + '0';
        line2_buf[11+2] = num % 10 + '0';
    }
    line2_buf[11+3] = '%';
    static bool flag = false;
    line2_buf[15] = (flag ?  '-' : '+');
    flag = !flag;

    Oled_String_To_Char(0, 16, line2_buf, OLED_8X16);
    Oled_Update_Buffer_To_Oled();       
}
