#include "tim_isr.h"
#include "tim.h"
#include "key.h"
#include "menu.h"
#include "app.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim == &htim2)
    {
        Key_Scan();

        if(g_pressed_key_num == 11 && now_menu == 1)
        {
            g_pressed_key_num = 0;
            now_menu = 2;
            menu_need_update = 1;
        }

        if(g_pressed_key_num == 4 && now_menu == 1)
        {
            g_pressed_key_num = 0;
            now_menu = 3;
            menu_need_update = 1;
        }
    }
}
