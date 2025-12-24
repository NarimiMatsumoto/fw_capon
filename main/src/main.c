/******************************************************************************
 * File: main.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
// *****************************************************************************
// Included Files
// *****************************************************************************
#include "func_rfic.h"

// *****************************************************************************
// Global parameter
// *****************************************************************************
TaskHandle_t core0_handle = NULL;
TaskHandle_t core1_handle = NULL;
QueueHandle_t app_queue = NULL;
EventGroupHandle_t init_event_group;
EventGroupHandle_t start_event;
EventGroupHandle_t done_event;
doa_task_args_t args0;
doa_task_args_t args1;
// *****************************************************************************
// Main Function
// *****************************************************************************
// Note:Don't rename app_main due to refer esp/v5.5/esp-idf/components/freertos/app_startup.c
void app_main(void) {

    //USB Queue
    app_queue = xQueueCreate(32, sizeof(app_message_t));
    assert(app_queue);
    //Peripheral Init -> Memory Allocate
    init_event_group = xEventGroupCreate();
    if (init_event_group == NULL) {
        printf("EventGroup Failed.\n");
        return;
    }
    // For Parallel Task
    start_event = xEventGroupCreate();
    if (start_event == NULL) {
        printf("Start EventGroup Failed.\n");
        return;
    }
    done_event = xEventGroupCreate();
    if (done_event == NULL) {
        printf("Done EventGroup Failed.\n");
        return;
    }
    // Run on CPU0
    xTaskCreatePinnedToCore(
        (TaskFunction_t)task_on_core0, //Task function
        "Core0Task",                   //Task Name
        0x9000,                        //Stack size(word)
        NULL,                          //Task parameter
        5,                             //Task priority
        &core0_handle,                 //Task handle
        0                              //CoreID
    );
    // Run on CPU1
    xTaskCreatePinnedToCore(
        (TaskFunction_t)task_on_core1, //Task function
        "Core1Task",                   //Task Name
        0x9000,                        //Stack size(word)
        NULL,                          //Task parameter
        tskIDLE_PRIORITY + 1,          //Task priority
        &core1_handle,                 //Task handle
        1                              //CoreID
    );

// *******************************************
// Parallel Task For DoA
// *******************************************
    args0.detected_bins     = 0;
    args0.num_bins          = 0;
    args0.idx_offset        = 0;
    args0.doa_map           = NULL;
    args0.acfar_th          = NULL;
    args0.acfar_tmpbuf      = NULL;
    args0.acfar_detect      = NULL;
    args0.fft_result_buffer = NULL;
    args0.sampl_pts         = 0;
    args0.start_event       = start_event;
    args0.done_event        = done_event;
    args0.start_bit         = START_CORE0;
    args0.done_bit          = DONE_CORE0;

    args1.detected_bins     = 0;
    args1.num_bins          = 0;
    args1.idx_offset        = 0;
    args1.doa_map           = NULL;
    args1.acfar_th          = NULL;
    args1.acfar_tmpbuf      = NULL;
    args1.acfar_detect      = NULL;
    args1.fft_result_buffer = NULL;
    args1.sampl_pts         = 0;
    args1.start_event       = start_event;
    args1.done_event        = done_event;
    args1.start_bit         = START_CORE1;
    args1.done_bit          = DONE_CORE1;

    xTaskCreatePinnedToCore(
        (TaskFunction_t)doa_task, //Task function
        "DoA0",                   //Task Name
        0x4000,                   //Stack size(word)
        &args0,                   //Task parameter
        5,                        //Task priority
        NULL,                     //Task handle
        0                         //CoreID
    );
    xTaskCreatePinnedToCore(
        (TaskFunction_t)doa_task, //Task function
        "DoA1",                   //Task Name
        0x4000,                   //Stack size(word)
        &args1,                   //Task parameter
        5,                        //Task priority
        NULL,                     //Task handle
        1                         //CoreID
    );
}