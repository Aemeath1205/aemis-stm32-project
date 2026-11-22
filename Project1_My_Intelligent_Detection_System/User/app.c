#include "app.h"
#include "flash.h"
#include "tb6612.h"
#include "aht20.h"
#include "key.h"
#include "oled.h"
#include "console.h"
#include "mq2.h"
#include "alert.h"

uint8_t now_menu = 1;
volatile uint8_t g_pressed_key_num = 0;
uint8_t option_num = 1;

uint8_t menu_need_update = 1;
uint8_t threshold_need_update = 0;

threshold_t g_threshold =
    {
        .temp_threshold = 30,
        .hum_threshold = 50,
        .mq2_threshold = 5000,
        .fan_threshold = 0};

static uint16_t *App_Get_Threshold_By_Option(void)
{
    if (option_num == 1)
        return &g_threshold.temp_threshold;
    if (option_num == 2)
        return &g_threshold.hum_threshold;
    if (option_num == 3)
        return &g_threshold.mq2_threshold;
    if (option_num == 4)
        return &g_threshold.fan_threshold;
    return 0;
}

static uint16_t App_Get_Min_By_Option(void)
{
    if (option_num == 1 || option_num == 2 || option_num == 4)
        return 1;
    else
        return 200;
}
static uint16_t App_Get_Max_By_Option(void)
{
    if (option_num == 1 || option_num == 2)
        return 99;
    else if (option_num == 3)
        return 5000;
    else
        return 3;
}
static uint16_t App_Get_Step_By_Option(void)
{
    if (option_num == 1 || option_num == 2 || option_num == 4)
        return 1;
    else
        return 200;
}
static void App_Switch_Menu(void)
{
    switch (now_menu)
    {
    case 1:
    {
        Menu_1_Display_Data();
        break;
    }
    case 2:
    {
        if (g_pressed_key_num == 1)
        {
            g_pressed_key_num = 0;
            option_num++;
            if (option_num > 4)
                option_num = 1;
            menu_need_update = 1;
        }
        else if (g_pressed_key_num == 2)
        {
            g_pressed_key_num = 0;
            option_num = 1;
            now_menu = 1;
            menu_need_update = 1;
            if (threshold_need_update == 1)
            {
                Flash_Write(THRESHOLD_FLASH_ADDR, &g_threshold);
                threshold_need_update = 0;
            }
            Oled_Clear_All();
            return;
        }
        else if (g_pressed_key_num == 3)
        {
            g_pressed_key_num = 0;
            uint16_t *threshold = App_Get_Threshold_By_Option();
            uint16_t max = App_Get_Max_By_Option();
            uint16_t min = App_Get_Min_By_Option();
            uint16_t step = App_Get_Step_By_Option();
            *threshold -= step;
            if (*threshold < min)
                *threshold = max;
            menu_need_update = 1;
            threshold_need_update = 1;
        }
        else if (g_pressed_key_num == 4)
        {
            g_pressed_key_num = 0;
            uint16_t *threshold = App_Get_Threshold_By_Option();
            uint16_t max = App_Get_Max_By_Option();
            uint16_t min = App_Get_Min_By_Option();
            uint16_t step = App_Get_Step_By_Option();
            *threshold += step;
            if (*threshold > max)
                *threshold = min;
            menu_need_update = 1;
            threshold_need_update = 1;
        }
        else if (g_pressed_key_num == 5)
        {
            g_pressed_key_num = 0;
            g_threshold.temp_threshold = DEFAULT_TEMP_THRESHOLD;
            g_threshold.hum_threshold = DEFAULT_HUM_THRESHOLD;
            g_threshold.mq2_threshold = DEFAULT_MQ2_THRESHOLD;
            g_threshold.fan_threshold = DEFAULT_FAN_THRESHOLD;

            menu_need_update = 1;
            threshold_need_update = 1;
        }

        if (menu_need_update == 1)
        {
            Menu_2_Display_Threshold(option_num);
            menu_need_update = 0;
        }
        break;
    }
    case 3:
    {
        if (g_pressed_key_num == 1)
        {
            g_pressed_key_num = 0;
            option_num++;
            if (option_num > 3)
                option_num = 1;
            menu_need_update = 1;
        }
        else if (g_pressed_key_num == 2)
        {
            g_pressed_key_num = 0;
            now_menu = 1;
            option_num = 1;
            menu_need_update = 1;
            Oled_Clear_All();
            return;
        }
        else if (g_pressed_key_num == 3)
        {
            g_pressed_key_num = 0;
            // todo配网
        }

        if (menu_need_update == 1)
        {
            Menu_3_Display_Wifi(option_num);
            menu_need_update = 0;
        }
        break;
    }
    case 4:
    {
        // todo
        break;
    }
    }
}

static void App_Handle_Light_Test(void)
{
    static uint32_t start_time = 0;
    if (HAL_GetTick() - start_time >= 500)
    {
        HAL_GPIO_TogglePin(LED_CTRL_GPIO_Port, LED_CTRL_Pin);
        start_time = HAL_GetTick();
    }
}

static void Threshold_Data_Init(void)
{
    threshold_t flash_data;
    Flash_Read(THRESHOLD_FLASH_ADDR, &flash_data);
    if (flash_data.temp_threshold == 0xFFFF &&
        flash_data.hum_threshold == 0xFFFF &&
        flash_data.mq2_threshold == 0xFFFF &&
        flash_data.fan_threshold == 0xFFFF)
    {
        g_threshold.temp_threshold = DEFAULT_TEMP_THRESHOLD;
        g_threshold.hum_threshold = DEFAULT_HUM_THRESHOLD;
        g_threshold.mq2_threshold = DEFAULT_MQ2_THRESHOLD;
        g_threshold.fan_threshold = DEFAULT_FAN_THRESHOLD;
    }
    else
    {
        g_threshold.temp_threshold = flash_data.temp_threshold;
        g_threshold.hum_threshold = flash_data.hum_threshold;
        g_threshold.mq2_threshold = flash_data.mq2_threshold;
        g_threshold.fan_threshold = flash_data.fan_threshold;
    }
}

static void App_Warning(void)
{
    uint8_t temp_alarm = g_data.temperature > g_threshold.temp_threshold;
    uint8_t hum_alarm = g_data.humidity > g_threshold.hum_threshold;
    uint8_t mq2_alarm = mq2_ppm > g_threshold.mq2_threshold;

    static uint8_t alarm_flag = 0;
    if (hum_alarm == 1)
    {
        if (alarm_flag == 0)
        {
            alarm_flag = 1;
            Alert_Buzzer_ON();
        }
        Alert_Waterled_ON();
    }
    else
    {
        if (alarm_flag == 1)
        {
            alarm_flag = 0;
            Alert_Buzzer_OFF();
        }
        Alert_Waterled_OFF();
    }

    if ((temp_alarm | mq2_alarm) == 1)
    {
        if (fan_is_running == 0)
        {
            Tb6612_Start(Tb6612_GetDuty(g_threshold.fan_threshold));
            fan_is_running = 1;
        }
    }
    else
    {
        if (fan_is_running == 1)
        {
            Tb6612_Stop();
            fan_is_running = 0;
        }
    }
}

void app_init(void)
{
    Console_Usart_Init(&huart1);     /* 调试串口 */
    Key_Init();                      /* 启动 TIM2 */
    Aht20_Init();                    /* AHT20 初始化 */
    Mq2_Init();                      /* ADC + DMA */
    Oled_Init();                     /* OLED 初始化 */
    Tb6612_Init();                   /* 电机待机 */
    Threshold_Data_Init();  
}

void app_start(void)
{
    while (1)
    {
        Aht20_Start(); /* 推进 AHT20 状态机 */
        Mq2_Start();   /* 推进 MQ-2 测量 */

        App_Warning();     /* 报警 + 风扇 */
        App_Switch_Menu(); /* 按键处理 + 页面显示 */

        if (threshold_need_update == 1)
        {
            threshold_need_update = 0;
            Flash_Write(THRESHOLD_FLASH_ADDR, &g_threshold);
        }

        HAL_Delay(10);
    }
}