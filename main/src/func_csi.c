/******************************************************************************
 * File: func_csi.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_csi.h"

esp_isp_processor_cfg_t isp_config;
size_t m_buffer_len = 0;
size_t sampl_pts = 0;
static esp_cam_ctlr_trans_t s_esp_cam_trans;
static uint8_t *s_dma_buffers[2] = {NULL, NULL};
static volatile int s_dma_buffer_to_fill = 0;
volatile uint8_t *g_ready_frame_p = NULL;

volatile int cntr1 = 0;
volatile int cntr2 = 0;

// *****************************************************************************
// Callback Function
// *****************************************************************************
IRAM_ATTR static bool u_new_trans(esp_cam_ctlr_handle_t handle, esp_cam_ctlr_trans_t *trans, void *user_data) {
    trans->buffer = s_dma_buffers[s_dma_buffer_to_fill];
    trans->buflen = m_buffer_len;
    cntr1++;
    return false;
}

IRAM_ATTR static bool u_trans_finished(esp_cam_ctlr_handle_t handle, esp_cam_ctlr_trans_t *trans, void *user_data) {
    // ESP_EARLY_LOGI(TAG_CSI, "RX fin");
    // CRITICAL: Do not perform heavy operations like memcpy inside an ISR.
    // This blocks the CPU for too long and causes WDT timeouts on other cores.
    // The data copy from the DMA buffer (m_buffer) to the ring buffer (fifo_buf)
    // will be handled by the task that is notified below.
    // A frame has been received into trans->buffer.
    // Make this buffer available to the processing task.
    volatile uint8_t *buf0 = s_dma_buffers[0];
    volatile uint8_t *buf1 = s_dma_buffers[1];
    g_ready_frame_p = trans->buffer;
    cntr2++;
    if (trans->buffer == buf0) {
        s_dma_buffer_to_fill = 1;
    } else {
        s_dma_buffer_to_fill = 0;
    }
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(core0_handle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    return false;
}

// *****************************************************************************
// Main Function
// *****************************************************************************
void CSI_Initialize(void) {
    ESP_LOGI(TAG_CSI, "CSI initialization");

    // ------------------------------------
    // memory allocation
    // ------------------------------------
    // fifo_buf = heap_caps_aligned_alloc(0x80, fifo_buf_len, MALLOC_CAP_SPIRAM); //MALLOC_CAP_SPIRAM=External RAM
    // memset(fifo_buf, 0xFF, fifo_buf_len);
    // ESP_ERROR_CHECK(esp_cache_msync((void *)fifo_buf, fifo_buf_len, ESP_CACHE_MSYNC_FLAG_DIR_C2M)); //Cache Sync to Memory
    //--AD_SAMPLE_NUM : number of samples
    //--There are 16[chs] * AD_SAMPLE_NUM[samples] samples,
    //--for 53.3Msps, 12[bit]/8 * 16 * AD_SAMPLE_NUM = 24 * AD_SAMPLE_NUM
    //--for 20Msps, 16[bit]/8 * 16 * AD_SAMPLE_NUM = 32 * AD_SAMPLE_NUM
    sampl_pts = (rfic_setting.dfilbyps)? (rfic_setting.csi2_smpls_a_val * 2) : rfic_setting.csi2_smpls_a_val;
    if (rfic_setting.rad_rate == v53Msps) {
        m_buffer_len = ((sampl_pts * 16 * N_CHIRP) * 3 / 2);
    } else { // 20 Msps
        m_buffer_len = ((sampl_pts * 16 * N_CHIRP) * SIZE_20Msps); //byte
    }
    ESP_LOGI(TAG_CSI, "m_buffer_len %d", m_buffer_len);
    // Allocate two DMA buffers for double buffering
    s_dma_buffers[0] = heap_caps_aligned_alloc(0x80, m_buffer_len, MALLOC_CAP_DMA);
    s_dma_buffers[1] = heap_caps_aligned_alloc(0x80, m_buffer_len, MALLOC_CAP_DMA);
    assert(s_dma_buffers[0] && s_dma_buffers[1]);
    memset(s_dma_buffers[0], 0, m_buffer_len);
    memset(s_dma_buffers[1], 0, m_buffer_len);


    // ------------------------------------
    // mipi ldo
    // ------------------------------------
    esp_ldo_channel_handle_t u_ldo_mipi_phy = NULL;
    esp_ldo_channel_config_t u_ldo_mipi_phy_config = {
        .chan_id = 3,
        .voltage_mv = 2500,
    };
    ESP_ERROR_CHECK(esp_ldo_acquire_channel(&u_ldo_mipi_phy_config, &u_ldo_mipi_phy));

    // ------------------------------------
    // csi ctrl config
    // ------------------------------------
    esp_cam_ctlr_csi_config_t csi_config;
    if (rfic_setting.rad_rate == v53Msps) {
        esp_cam_ctlr_csi_config_t _csi_config = {
            .ctlr_id = 0,
            .h_res = sampl_pts,
            .v_res = 16 * N_CHIRP,
            .lane_bit_rate_mbps = 320,
            .input_data_color_type = CAM_CTLR_COLOR_RAW12,
            .output_data_color_type = CAM_CTLR_COLOR_RAW12,
            .data_lane_num = 2,
            .byte_swap_en = false,
            .bk_buffer_dis = true,
            .queue_items = 2,
        };
        csi_config = _csi_config;
    } else { //20Msps
        esp_cam_ctlr_csi_config_t _csi_config = {
            .ctlr_id = 0,
            .h_res = sampl_pts * SIZE_20Msps, //byte
            .v_res = 16 * N_CHIRP,
            .lane_bit_rate_mbps = 320,
            .input_data_color_type = CAM_CTLR_COLOR_RAW8,
            .output_data_color_type = CAM_CTLR_COLOR_RAW8,
            .data_lane_num = 2,
            .byte_swap_en = false,
            .bk_buffer_dis = true,
            .queue_items = 2,
        };
        csi_config = _csi_config;
    }
    esp_cam_ctlr_handle_t mipi_handle = NULL;
    ESP_ERROR_CHECK(esp_cam_new_csi_ctlr(&csi_config, &mipi_handle));
    // callback
    s_esp_cam_trans.buffer = s_dma_buffers[0];
    s_esp_cam_trans.buflen = m_buffer_len;
    s_esp_cam_trans.received_size = 0;
    esp_cam_ctlr_evt_cbs_t cbs;
    cbs.on_get_new_trans = u_new_trans;
    cbs.on_trans_finished = u_trans_finished;
    ESP_ERROR_CHECK(esp_cam_ctlr_register_event_callbacks(mipi_handle, &cbs, &s_esp_cam_trans));
    ESP_ERROR_CHECK(esp_cam_ctlr_enable(mipi_handle));

    // ------------------------------------
    // isp config
    // ------------------------------------
    isp_proc_handle_t isp_proc = NULL;
    if (rfic_setting.rad_rate == v53Msps) {
        esp_isp_processor_cfg_t _isp_config = {
            .clk_hz = 80 * 1000 * 1000,
            .input_data_source = ISP_INPUT_DATA_SOURCE_CSI,
            .input_data_color_type = ISP_COLOR_RAW12,
            .output_data_color_type = ISP_COLOR_RAW12,
            .has_line_start_packet = false,
            .has_line_end_packet = false,
            .h_res = sampl_pts,
            .v_res = 16 * N_CHIRP,
            .flags = {
                .bypass_isp = true,
            }
        };
        isp_config = _isp_config;
    } else { // 20 Msps
        esp_isp_processor_cfg_t _isp_config = {
            .clk_hz = 80 * 1000 * 1000,
            .input_data_source = ISP_INPUT_DATA_SOURCE_CSI,
            .input_data_color_type = ISP_COLOR_RAW8,
            .output_data_color_type = ISP_COLOR_RAW8,
            .has_line_start_packet = false,
            .has_line_end_packet = false,
            .h_res = sampl_pts * SIZE_20Msps, //byte
            .v_res = 16 * N_CHIRP,
            .flags = {
                .bypass_isp = true,
            }
        };
        isp_config = _isp_config;
    }
    ESP_ERROR_CHECK(esp_isp_new_processor(&isp_config, &isp_proc));

    // ------------------------------------
    // start receive
    // ------------------------------------
    ESP_ERROR_CHECK(esp_cam_ctlr_start(mipi_handle));
    ESP_ERROR_CHECK(esp_cam_ctlr_receive(mipi_handle, &s_esp_cam_trans, ESP_CAM_CTLR_MAX_DELAY));

    ESP_LOGI(TAG_CSI, "CSI initialization DONE");
    return;
}

size_t Get_SamplPts(void) {
    return sampl_pts;
}
