#pragma once

#include <stdint.h>      /* uint8_t */
#include "menu.h"        /* threshold_t */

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

extern uint8_t key_num;
extern threshold_t g_td;
extern uint8_t menu;       // 页面编号 1：数据显示页
extern uint8_t option_num; // 页面编号 1：默认在第一行
