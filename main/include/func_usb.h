/******************************************************************************
 * File: func_usb.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_USB_H
#define INCLUDE_FUNC_USB_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "tinyusb.h"
#include "tusb_cdc_acm.h"
#include "func_common.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_USB = "USB";
typedef struct {
    uint8_t buf[CONFIG_TINYUSB_CDC_RX_BUFSIZE + 1];     // Data buffer
    size_t buf_len;                                     // Number of bytes received
    uint8_t itf;                                        // Index of CDC device interface
} app_message_t;

static uint8_t rx_buf[CONFIG_TINYUSB_CDC_RX_BUFSIZE + 1];

// *****************************************************************************
// Prototypes
// *****************************************************************************
void USB_Initialize(QueueHandle_t queue);
bool USB_Write(const uint8_t *buf, size_t len);

#endif // INCLUDE_FUNC_USB_H