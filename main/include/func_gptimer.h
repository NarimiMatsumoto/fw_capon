/******************************************************************************
 * File: func_gptimer.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_GPTIMER_H
#define INCLUDE_FUNC_GPTIMER_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "func_common.h"
#include "driver/gptimer.h"
// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_GPT = "GPT";
extern gptimer_handle_t gptimer;
// *****************************************************************************
// Prototypes
// *****************************************************************************
void GPT_Initialize(void);
void GPT_DelayMs(int delay);
void GPT_DelayUs(int delay);
#endif // INCLUDE_FUNC_GPTIMER_H