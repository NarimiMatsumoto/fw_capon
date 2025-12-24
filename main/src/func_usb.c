/******************************************************************************
 * File: func_usb.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_usb.h"

// *****************************************************************************
// Callback Function
// *****************************************************************************
static QueueHandle_t app_queue = NULL;
void tinyusb_cdc_rx_callback(int itf, cdcacm_event_t *event)
{
    // /* initialization */
    size_t rx_size = 0;
    uint8_t rx_buf[64];   // temporary buffer

    static char line_buf[CONFIG_TINYUSB_CDC_RX_BUFSIZE]; // line buffer
    static size_t line_pos = 0;  // buffer position

    esp_err_t ret = tinyusb_cdcacm_read(itf, rx_buf, sizeof(rx_buf), &rx_size);
    if (ret == ESP_OK && rx_size > 0) {
        for (size_t i = 0; i < rx_size; i++) {
            char c = (char)rx_buf[i];

            if (c == '\n') {
                // line marker
                line_buf[line_pos] = '\0';

                app_message_t tx_msg = {
                    .buf_len = line_pos,
                    .itf = itf,
                };
                memcpy(tx_msg.buf, line_buf, line_pos + 1); // copy include '\0'

                xQueueSend(app_queue, &tx_msg, 0);

                line_pos = 0; // reset buffer
            } else {
                if (line_pos < sizeof(line_buf) - 1) {
                    line_buf[line_pos++] = c;
                } else {
                    // overflow -> reset buffer
                    line_pos = 0;
                }
            }
        }
    } else if (ret != ESP_OK) {
        ESP_LOGI(TAG_USB, "Read Error");
    }
}

void tinyusb_cdc_line_state_changed_callback(int itf, cdcacm_event_t *event)
{
    int dtr = event->line_state_changed_data.dtr;
    int rts = event->line_state_changed_data.rts;
    ESP_LOGI(TAG_USB, "Line state changed on channel %d: DTR:%d, RTS:%d", itf, dtr, rts);
}


// *****************************************************************************
// USB Function
// *****************************************************************************
void USB_Initialize(QueueHandle_t queue) {
    // static QueueHandle_t app_queue = NULL;
    app_queue = queue;

    ESP_LOGI(TAG_USB, "USB initialization");
    const tinyusb_config_t tusb_cfg = {
        .device_descriptor = NULL,
        .string_descriptor = NULL,
        .external_phy = false,
#if (TUD_OPT_HIGH_SPEED)
        .fs_configuration_descriptor = NULL,
        .hs_configuration_descriptor = NULL,
        .qualifier_descriptor = NULL,
#else
        .configuration_descriptor = NULL,
#endif // TUD_OPT_HIGH_SPEED
    };
    ESP_ERROR_CHECK(tinyusb_driver_install(&tusb_cfg));

    tinyusb_config_cdcacm_t acm_cfg = {
        .usb_dev = TINYUSB_USBDEV_0,
        .cdc_port = TINYUSB_CDC_ACM_0,
        .rx_unread_buf_sz = 64,
        .callback_rx = &tinyusb_cdc_rx_callback, // the first way to register a callback
        .callback_rx_wanted_char = NULL,
        .callback_line_state_changed = NULL,
        .callback_line_coding_changed = NULL
    };
    ESP_ERROR_CHECK(tusb_cdc_acm_init(&acm_cfg));
    /* the second way to register a callback */
    ESP_ERROR_CHECK(tinyusb_cdcacm_register_callback(
                        TINYUSB_CDC_ACM_0,
                        CDC_EVENT_LINE_STATE_CHANGED,
                        &tinyusb_cdc_line_state_changed_callback));

#if (CONFIG_TINYUSB_CDC_COUNT > 1)
    acm_cfg.cdc_port = TINYUSB_CDC_ACM_1;
    ESP_ERROR_CHECK(tusb_cdc_acm_init(&acm_cfg));
    ESP_ERROR_CHECK(tinyusb_cdcacm_register_callback(
                        TINYUSB_CDC_ACM_1,
                        CDC_EVENT_LINE_STATE_CHANGED,
                        &tinyusb_cdc_line_state_changed_callback));
#endif

    ESP_LOGI(TAG_USB, "USB initialization DONE");
    return;
}

bool USB_Write(const uint8_t *buf, size_t buf_len) {
    // Wait until host is ready
    if (!tud_cdc_n_connected(0)) {
        return false;
    }

    size_t remaining = buf_len;
    const uint8_t *buf_ptr = buf;

    while (remaining > 0) {
        // Wait until there is space in the TX buffer
        uint32_t available = tud_cdc_n_write_available(0);
        if (available == 0) {
            tinyusb_cdcacm_write_flush(0, 0); // flush to make space
            taskYIELD();
            continue;
        }
        size_t to_write = (remaining < available) ? remaining : available;
        size_t written = tud_cdc_n_write(0, buf_ptr, to_write);
        remaining -= written;
        buf_ptr += written;
    }

    esp_err_t err = tinyusb_cdcacm_write_flush(0, portMAX_DELAY);
    if (err != ESP_OK) {
        ESP_LOGE(TAG_USB, "CDC ACM write flush error: %s", esp_err_to_name(err));
        return false;
    }
    return true;
}

