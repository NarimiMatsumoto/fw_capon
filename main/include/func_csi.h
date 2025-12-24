/******************************************************************************
 * File: func_csi.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_CSI_H
#define INCLUDE_FUNC_CSI_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "driver/isp.h"
#include "soc/cam_periph.h"
#include "esp_cam_ctlr_csi.h"
#include "esp_cam_ctlr.h"
#include "esp_ldo_regulator.h"
#include "esp_cache.h"
#include "esp_heap_caps.h"
#include "func_common.h"
// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_CSI = "CSI";
extern TaskHandle_t core0_handle;
#define SIZE_53Msps 1.5f  // 12bit = 1.5byte
#define SIZE_20Msps 2     // 16bit = 2byte
extern volatile int cntr1;
extern volatile int cntr2;
extern volatile uint8_t *g_ready_frame_p;
extern size_t m_buffer_len;
// *****************************************************************************
// Prototypes
// *****************************************************************************
static bool u_new_trans(esp_cam_ctlr_handle_t handle, esp_cam_ctlr_trans_t *trans, void *user_data);
static bool u_trans_finished(esp_cam_ctlr_handle_t handle, esp_cam_ctlr_trans_t *trans, void *user_data);
void CSI_Initialize(void);
size_t Get_SamplPts(void);
// *****************************************************************************
// Macro
// *****************************************************************************

#endif // INCLUDE_FUNC_CSI_H