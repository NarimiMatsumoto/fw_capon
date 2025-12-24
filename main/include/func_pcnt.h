/******************************************************************************
 * File: func_pcnt.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_PCNT_H
#define INCLUDE_FUNC_PCNT_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "driver/pulse_cnt.h"
#include "func_common.h"
#include "func_gpio.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_PCNT = "PCNT";
#define PCNT_HIGH_LIMIT 100
#define PCNT_LOW_LIMIT  -100
extern int cur_watch_point;
// *****************************************************************************
// Prototypes
// *****************************************************************************
void PCNT_Initialize(void);
void PCNT_SetTrigNum(int trig_num);
void PCNT_CntClr(void);
// *****************************************************************************
// Macro
// *****************************************************************************
#endif // INCLUDE_FUNC_PCNt_H