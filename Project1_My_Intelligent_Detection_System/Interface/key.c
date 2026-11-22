#include "key.h"
#include "tim.h"

extern volatile uint8_t g_pressed_key_num;


void Key_Init(void)
{
    HAL_TIM_Base_Start_IT(&htim2);
}

key_status_t  g_key[5] =
{
    {1, 11, 0, 0, 0, 0},
    {2, 22, 0, 0, 0, 0},
    {3, 33, 0, 0, 0, 0},
    {4, 44, 0, 0, 0, 0},
    {5, 55, 0, 0, 0, 0}
};

static void Key_Process(GPIO_PinState status, key_status_t* key)
{
    if(status == GPIO_PIN_SET) //not pressed
    {
        key->cnt  = 0;
        key->cnt2 = 0;
        key->debounce_finish_flag = 0;
        if(key->arrive_long_pressed_flag == 1)
        {
            g_pressed_key_num = key->long_code;
            key->arrive_long_pressed_flag = 0;
        }
    }
    else                       //pressed
    {
        if(key->debounce_finish_flag == 0)
        {
            key->cnt++;
            if(key->cnt >= KEY_DEBOUNCE_THRESHOLD_CNT)
            {
                key->debounce_finish_flag = 1;
                key->cnt = 0;
                g_pressed_key_num = key->short_code;
            }
            else return;
        }

        if(key->cnt < KEY_START_AUTOREPEAT_THRESHOLD_CNT)
        {
            key->cnt++;
            return;
        }
        else
        {
            key->cnt++;
            key->cnt2++;
            if(key->cnt >= KEY_LONG_THRESHOLD_CNT) key->arrive_long_pressed_flag = 1;
            if(key->cnt2>= KEY_AUTOREPEAT_THRESHOLD_CNT)
            {
                g_pressed_key_num = key->short_code;
                key->cnt2 = 0;
            }
        }
    }
}

void Key_Scan(void)
{
    Key_Process(KEY1, &g_key[0]);
    Key_Process(KEY2, &g_key[1]);
    Key_Process(KEY3, &g_key[2]);
    Key_Process(KEY4, &g_key[3]);
    Key_Process(KEY5, &g_key[4]);
}