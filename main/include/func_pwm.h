/******************************************************************************
 * File: func_pwm.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_PWM_H
#define INCLUDE_FUNC_PWM_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "driver/ledc.h"
#include "func_common.h"
#include "func_gpio.h"
#include "func_pcnt.h"
#include "func_gptimer.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_PWM = "PWM";
#define PWM_MODE       LEDC_LOW_SPEED_MODE
#define PWM_FAST_TIMER LEDC_TIMER_0
#define PWM_SLOW_TIMER LEDC_TIMER_1
#define PWM_CHANNEL    LEDC_CHANNEL_0
#define PWM_DUTY_RES   LEDC_TIMER_13_BIT
#define FAST_FREQUENCY 300
#define FAST_TRIGNUM N_SFTFRM + 1
#define SLOW_FREQUENCY 50
#define SLOW_TRIGNUM 16
extern SemaphoreHandle_t pcnt_reach_sem;
// *****************************************************************************
// Prototypes
// *****************************************************************************
void PWM_Initialize();
void PWM_TrigLoop();
void Start_SlowTrigFreeRun();
void Stop_SlowTrigFreeRun();
void PWM_SetSlowFreq(uint32_t freq_hz);
// *****************************************************************************
// Macro
// *****************************************************************************
#define PWM_DUTY(rate) (pow(2, PWM_DUTY_RES) * rate / 100)
#endif // INCLUDE_FUNC_PWM_H