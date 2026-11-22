#pragma once

#include "gpio.h"
#include "tim.h"

/* ====== 硬件映射 ====== */
#define TB6612_TIM                    htim4
#define TB6612_TIM_CHANNEL            TIM_CHANNEL_4
#define TB6612_DELAY_TIME_MS          300

/* ====== 档位 ====== */
#define FAN_SPEED_LOW       0.3f
#define FAN_SPEED_MEDIUM    0.5f
#define FAN_SPEED_HIGH      0.8f

/* ====== 状态 ====== */
extern uint8_t fan_is_running;

/* ====== 对外接口 ====== */
void  Tb6612_Init(void);
void  Tb6612_Start(float duty_target);
void  Tb6612_Stop(void);
void  Tb6612_SetPwm(float duty_cycle);
float Tb6612_GetDuty(uint8_t gear);

