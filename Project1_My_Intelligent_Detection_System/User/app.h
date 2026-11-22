#pragma once

#include "menu.h"


#define DEFAULT_TEMP_THRESHOLD  30
#define DEFAULT_HUM_THRESHOLD   50
#define DEFAULT_MQ2_THRESHOLD   1000
#define DEFAULT_FAN_THRESHOLD   1


/**
 * @brief 负责所有的初始化逻辑
 * 
 */
void app_init(void);

/**
 * @brief 负责整个应用的启动逻辑
 * 
 */
void app_start(void);

extern threshold_t g_threshold;
extern uint8_t now_menu;
extern volatile uint8_t g_pressed_key_num;
extern uint8_t option_num;
extern uint8_t menu_need_update;