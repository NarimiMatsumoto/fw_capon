/******************************************************************************
 * File: func_gptimer.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_gptimer.h"
// *****************************************************************************
// Callback Function
// *****************************************************************************
SemaphoreHandle_t gpt_alarm_sem = NULL;
static bool IRAM_ATTR timer_on_alarm_cb(gptimer_handle_t timer, const gptimer_alarm_event_data_t *edata, void *user_ctx) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    // stop timer immediately
    gptimer_stop(timer);
    gptimer_set_raw_count(timer, 0);
    xSemaphoreGiveFromISR(gpt_alarm_sem, &xHigherPriorityTaskWoken);
    return (xHigherPriorityTaskWoken == pdTRUE);
}
// *****************************************************************************
// Main Function
// *****************************************************************************
gptimer_handle_t gptimer;
void GPT_Initialize(void) {
    ESP_LOGI(TAG_GPT, "GPT initialization");
    gptimer = NULL;
    gptimer_config_t timer_config = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000, // 1MHz, 1 tick=1us
    };
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_config, &gptimer));

    gptimer_event_callbacks_t cbs = {
        .on_alarm = timer_on_alarm_cb,
    };
    gpt_alarm_sem = xSemaphoreCreateBinary();
    ESP_ERROR_CHECK(gptimer_register_event_callbacks(gptimer, &cbs, NULL));
    ESP_ERROR_CHECK(gptimer_enable(gptimer));
    ESP_LOGI(TAG_GPT, "GPT initialization DONE");
    return;
}
void GPT_DelayMs(int delay) {
    xSemaphoreTake(gpt_alarm_sem, 0);
    gptimer_alarm_config_t alarm_config1 = {
        .alarm_count = delay * 1000,
    };
    ESP_ERROR_CHECK(gptimer_set_alarm_action(gptimer, &alarm_config1));
    ESP_ERROR_CHECK(gptimer_set_raw_count(gptimer, 0));
    ESP_ERROR_CHECK(gptimer_start(gptimer));
    xSemaphoreTake(gpt_alarm_sem, portMAX_DELAY);
    return;
}
void GPT_DelayUs(int delay) {
    xSemaphoreTake(gpt_alarm_sem, 0);
    gptimer_alarm_config_t alarm_config1 = {
        .alarm_count = delay,
    };
    ESP_ERROR_CHECK(gptimer_set_alarm_action(gptimer, &alarm_config1));
    ESP_ERROR_CHECK(gptimer_set_raw_count(gptimer, 0));
    ESP_ERROR_CHECK(gptimer_start(gptimer));
    xSemaphoreTake(gpt_alarm_sem, portMAX_DELAY);
    return;
}
