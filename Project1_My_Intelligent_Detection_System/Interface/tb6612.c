#include "tb6612.h"
#include "log.h"

uint8_t fan_is_running = 0;
static float fan_now_duty = 0.0f;

static uint8_t Set_Stby(GPIO_PinState status)
{
    HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, status);
    if(status != HAL_GPIO_ReadPin(STBY_GPIO_Port, STBY_Pin))
    {
        LOG_DEBUG("Set_Stby: write pin failed");
        return 1;
    }
    return 0;
}

static uint8_t Set_Pwm(float duty)
{
    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(&TB6612_TIM);
    if(arr < 5)
    {
        LOG_DEBUG("Set_Pwm: tim not init completely");
        return 1;
    }

    uint32_t ccr = (uint32_t)(duty * arr);
    __HAL_TIM_SET_COMPARE(&TB6612_TIM, TB6612_TIM_CHANNEL, ccr);
    if(ccr != __HAL_TIM_GET_COMPARE(&TB6612_TIM, TB6612_TIM_CHANNEL))
    {
        LOG_DEBUG("Set_Stby: get wrong ccr");
        return 1;
    }   
    return 0;
}

static float clamp_duty(float duty)
{
    if(duty > FAN_SPEED_HIGH) return FAN_SPEED_HIGH;
    if(duty < FAN_SPEED_LOW)  return FAN_SPEED_LOW;
    return duty;
}

static void Set_Pwm_Smooth(float duty)
{
    uint8_t one_time_delay_time = 10;
    uint8_t steps = TB6612_DELAY_TIME_MS / one_time_delay_time;
    if(steps < 1) steps = 1;

    float start      = fan_now_duty;
    float end        = duty;
    float step_width = (end - start) / steps;
    for(uint8_t i = 1; i <= steps; i++)
    {
        start += step_width;
        if((step_width > 0 && start > end) || (step_width < 0 && start < end))
        {
            start = end;
        }
        Set_Pwm(start);
        HAL_Delay(one_time_delay_time);
        fan_now_duty = start;
    }
}

void Tb6612_Init(void)
{
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);

    //设置待机
    uint8_t res = Set_Stby(GPIO_PIN_RESET);
    if(res != 0)
    {
        LOG_DEBUG("Tb6612_Init: set stby failed");
        return;
    }

    //设置pwm
    fan_now_duty = 0.0f;
    Set_Pwm(fan_now_duty);
    HAL_TIM_PWM_Start(&TB6612_TIM, TB6612_TIM_CHANNEL);
}

void Tb6612_Start(float duty_target)
{
    duty_target = clamp_duty(duty_target);
    uint8_t res = Set_Stby(GPIO_PIN_SET);
    if(res != 0)
    {
        LOG_DEBUG("Tb6612_Start: set stby failed");
        return;
    }
    Set_Pwm_Smooth(duty_target);
}

void Tb6612_Stop(void)
{
    Set_Pwm_Smooth(0.0f);
    Set_Stby(GPIO_PIN_RESET);
}   

void Tb6612_SetPwm(float duty_cycle)
{
    duty_cycle = clamp_duty(duty_cycle);
    Set_Pwm(duty_cycle);
}

float Tb6612_GetDuty(uint8_t gear)
{
    if(gear == 1) return FAN_SPEED_LOW;
    if(gear == 2) return FAN_SPEED_MEDIUM;
    if(gear == 3) return FAN_SPEED_HIGH;
    return FAN_SPEED_LOW;
}

