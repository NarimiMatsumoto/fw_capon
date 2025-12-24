/******************************************************************************
 * File: func_pwm.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_pwm.h"
static ledc_timer_config_t fast_timer;
static ledc_timer_config_t slow_timer;
static ledc_channel_config_t ledc_channel;

void PWM_Initialize(void)
{
    ESP_LOGI(TAG_PWM, "PWM initialization");
    //Timer Settings
    fast_timer = (ledc_timer_config_t){
        fast_timer.speed_mode       = PWM_MODE,
        fast_timer.duty_resolution  = PWM_DUTY_RES,
        fast_timer.timer_num        = PWM_FAST_TIMER,
        fast_timer.freq_hz          = FAST_FREQUENCY,
        fast_timer.clk_cfg          = LEDC_USE_XTAL_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&fast_timer));

    slow_timer = (ledc_timer_config_t){
        .speed_mode       = PWM_MODE,
        .duty_resolution  = PWM_DUTY_RES,
        .timer_num        = PWM_SLOW_TIMER,
        .freq_hz          = SLOW_FREQUENCY,
        .clk_cfg          = LEDC_USE_XTAL_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&slow_timer));

    //Pin Settings
    ledc_channel = (ledc_channel_config_t){
        .speed_mode     = PWM_MODE,
        .channel        = PWM_CHANNEL,
        .timer_sel      = PWM_FAST_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = CTL_PIN,
        .duty           = PWM_DUTY(50),
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    ESP_ERROR_CHECK(ledc_timer_pause(PWM_MODE, PWM_FAST_TIMER));
    ESP_ERROR_CHECK(ledc_timer_rst(PWM_MODE, PWM_FAST_TIMER));
    ESP_LOGI(TAG_PWM, "PWM initialization DONE");
    return;
}

static void PWM_ChgTimer(ledc_timer_t timer_sel) {
    ESP_ERROR_CHECK(ledc_bind_channel_timer(LEDC_LOW_SPEED_MODE, PWM_CHANNEL, timer_sel));
    ESP_ERROR_CHECK(ledc_timer_rst(LEDC_LOW_SPEED_MODE, timer_sel));
    return;
}

void PWM_StartFastTrig() {
    PWM_ChgTimer(PWM_FAST_TIMER);
    //Start FAST Triger
    ESP_ERROR_CHECK(ledc_timer_resume(PWM_MODE, PWM_FAST_TIMER));
    if (xSemaphoreTake(pcnt_reach_sem, pdMS_TO_TICKS(1000)) != pdTRUE) {
        ESP_LOGE(TAG_PWM, "PCNT watch point not reached in time (FastTrig)!");
    }
    //Stop FAST Triger
    ESP_ERROR_CHECK(ledc_timer_pause(PWM_MODE, PWM_FAST_TIMER));
    PCNT_CntClr();
    return;
}

void PWM_StartSlowTrig() {
    PWM_ChgTimer(PWM_SLOW_TIMER);
    //Start SLOW Triger
    ESP_ERROR_CHECK(ledc_timer_resume(PWM_MODE, PWM_SLOW_TIMER));
    if (xSemaphoreTake(pcnt_reach_sem, pdMS_TO_TICKS(1000)) != pdTRUE) {
        ESP_LOGE(TAG_PWM, "PCNT watch point not reached in time (SlowTrig)!");
    }
    //Stop SLOW Triger
    ESP_ERROR_CHECK(ledc_timer_pause(PWM_MODE, PWM_SLOW_TIMER));
    PCNT_CntClr();
    return;
}

void Start_SlowTrigFreeRun() {
    PWM_ChgTimer(PWM_SLOW_TIMER);
    //Start SLOW Triger
    ESP_ERROR_CHECK(ledc_timer_resume(PWM_MODE, PWM_SLOW_TIMER));
    return;
}

void Stop_SlowTrigFreeRun() {
    //Stop SLOW Triger
    ESP_ERROR_CHECK(ledc_timer_pause(PWM_MODE, PWM_SLOW_TIMER));
    return;
}

void PWM_TrigLoop() {
    PCNT_SetTrigNum(FAST_TRIGNUM);
    PWM_StartFastTrig();
    // GPT_DelayUs(500);
    // PCNT_SetTrigNum(SLOW_TRIGNUM);
    // PWM_StartSlowTrig();
    return;
}

void PWM_SetSlowFreq(uint32_t freq_hz) {
    ESP_ERROR_CHECK(ledc_set_freq(PWM_MODE, PWM_SLOW_TIMER, freq_hz));
}