/******************************************************************************
 * File: func_rfic.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_RFIC_H
#define INCLUDE_FUNC_RFIC_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "esp_cache.h"
#include "func_csi.h"
#include "func_common.h"
#include "func_usb.h"
#include "func_gpio.h"
#include "func_spi.h"
#include "func_pcnt.h"
#include "func_pwm.h"
#include "func_gptimer.h"
#include "rfic_utils.h"
#include "lib_aimez.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_CORE1  = "AIMEZ_CORE1";
static const char *TAG_CORE0  = "AIMEZ_CORE0";
extern QueueHandle_t app_queue; //For USB
extern TaskHandle_t core1_handle;
extern doa_task_args_t args0;
extern doa_task_args_t args1;
//Command code from GUI
#define W_DAT         256
#define R_DAT         257
#define PDN_CTRL      259
#define RSTN_CTRL     260
#define EXE_CTRL_ONLY 262
#define FFT_EXEC      263
#define W_DAT_MCU     264
#define R_DAT_MCU     265
#define W_RFIC_CFG    266
#define R_RFIC_CFG    267
#define DEV_MODE      65535
#define INV_32768F    (1.0f / 32768.0f)
// Parallel Task Parameter
#define START_CORE0  BIT0
#define START_CORE1  BIT1
#define DONE_CORE0   BIT2
#define DONE_CORE1   BIT3
// *****************************************************************************
// Prototypes
// *****************************************************************************
void task_on_core0(void *pvParameters);
void task_on_core1(void *pvParameters);
// *****************************************************************************
// Macro
// *****************************************************************************
#endif // INCLUDE_FUNC_RFIC_H