#pragma once

/* 需要 uint8_t / GPIO_PinState */
#include "gpio.h"

/* ====== 按键读取宏 ====== */
#define KEY1        HAL_GPIO_ReadPin(SYS_SW1_GPIO_Port, SYS_SW1_Pin)
#define KEY2        HAL_GPIO_ReadPin(SYS_SW2_GPIO_Port, SYS_SW2_Pin)
#define KEY3        HAL_GPIO_ReadPin(SYS_SW3_GPIO_Port, SYS_SW3_Pin)
#define KEY4        HAL_GPIO_ReadPin(SYS_SW4_GPIO_Port, SYS_SW4_Pin)
#define KEY5        HAL_GPIO_ReadPin(EC11_KEY_GPIO_Port, EC11_KEY_Pin)

/* ====== 时间阈值（单位：扫描次数，2ms 一次） ====== */
#define KEY_DEBOUNCE_THRESHOLD_CNT          10      /* 消抖过程时长 */

#define KEY_START_AUTOREPEAT_THRESHOLD_CNT  500     /* 触发连发阈值 1s */
#define KEY_AUTOREPEAT_THRESHOLD_CNT        25      /* 连发间隔阈值 50ms */

#define KEY_LONG_THRESHOLD_CNT              1000    /* 触发长按阈值 2s */

/* ====== 结构体 ====== */
typedef struct
{
    uint8_t  short_code;        /* 短按参考键值 */
    uint8_t  long_code;         /* 长按参考键值 */

    uint8_t  debounce_finish_flag;             /* 消抖锁 */
    uint8_t  arrive_long_pressed_flag;         /* 长按标志 */

    uint16_t cnt;               /* 主计数 */ //短长按
    uint16_t cnt2;              /* 连击计数 */
} key_status_t;

/* ====== 对外接口 ====== */
void Key_Init(void);
void Key_Scan(void);

    