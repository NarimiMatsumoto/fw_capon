/******************************************************************************
 * File: func_gpio.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_gpio.h"

void GPIO_Initialize(void) {
    ESP_LOGI(TAG_GPIO, "GPIO initialization");
    //Set PullUp Pin
    gpio_config_t pullup_conf;
    pullup_conf.intr_type    = GPIO_INTR_DISABLE;
    pullup_conf.mode         = GPIO_MODE_DISABLE;
    pullup_conf.pin_bit_mask = GPIO_PULLUP_PIN_SEL;
    pullup_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    pullup_conf.pull_up_en   = GPIO_PULLUP_ENABLE;
    pullup_conf.hys_ctrl_mode = GPIO_HYS_SOFT_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&pullup_conf));

    //Set Output Pin
    gpio_config_t output_conf;
    output_conf.intr_type    = GPIO_INTR_DISABLE;
    output_conf.mode         = GPIO_MODE_INPUT_OUTPUT;
    output_conf.pin_bit_mask = GPIO_OUTPUT_PIN_SEL;
    output_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    output_conf.pull_up_en   = GPIO_PULLUP_DISABLE;
    output_conf.hys_ctrl_mode = GPIO_HYS_SOFT_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&output_conf));
    //Initial Condition
    GPIO_SetLevel(C6_EN,  0); //Not Use C6
    GPIO_SetLevel(DBGMON, 0); //Not Use Debug Monitor
    GPIO_SetLevel(LDO_EN, 0);
    GPIO_SetLevel(TRIGI,  0);
    GPIO_SetLevel(EXEC,   0);
    GPIO_SetLevel(RSTN,   0);
    GPIO_SetLevel(PDN,    0);

    //Set Input Pin
    gpio_config_t input_conf;
    input_conf.intr_type    = GPIO_INTR_DISABLE;
    input_conf.mode         = GPIO_MODE_INPUT;
    input_conf.pin_bit_mask = GPIO_INPUT_PIN_SEL;
    input_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    input_conf.pull_up_en   = GPIO_PULLUP_ENABLE;
    ESP_ERROR_CHECK(gpio_config(&input_conf));
    ESP_LOGI(TAG_GPIO, "GPIO initialization DONE");
    return;
}

void GPIO_SetLevel(gpio_num_t gpio_num, uint32_t level) {
    ESP_ERROR_CHECK(gpio_set_level(gpio_num, level));
    GPIO_ChkLevel(gpio_num);
    return;
}

void GPIO_ChkLevel(gpio_num_t gpio_num) {
    char* str = "";
    int level = gpio_get_level(gpio_num);

    switch (gpio_num) {
        case LDO_EN : str = "LDO_EN";break;
        case TRIGI  : str = "TRIGI";break;
        case EXEC   : str = "EXEC";break;
        case RSTN   : str = "RSTN";break;
        case PDN    : str = "PDN";break;
        case DBGMON : str = "DBGMON";break;
        case C6_EN  : str = "C6_EN";break;
        default     : str = "Invalid";break;
    }
    return;
}

void GPIO_PdnCtrl(uint32_t state) {
    GPIO_SetLevel(PDN, state);
    return;
}

void GPIO_RstnCtrl(uint32_t state) {
    GPIO_SetLevel(RSTN, state);
    return;
}
