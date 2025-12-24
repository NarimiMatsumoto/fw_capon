/******************************************************************************
 * File: func_rfic.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_rfic.h"

static bool allocate_cube_buffers(
    size_t data_len,
    uint8_t **frame_data_1d_ptr,
    float **fft_window_buffer_ptr,
    float **fft_work_buffer_ptr,
    float **fft_cplx_buffer_ptr,
    float **fft_result_buffer_ptr,
    float **fft_mag_buffer_ptr,
    float **rcfar_buffer_ptr,
    float **mti_dly_buffer_ptr
) {
    size_t total_bytes = 0;

    // 1. frame_data_1d(PSRAM) all data
    *frame_data_1d_ptr = (uint8_t *)heap_caps_malloc((data_len * 2) * MAX_CH * N_FRAME * 2, MALLOC_CAP_SPIRAM);
    if (*frame_data_1d_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate frame_data_1d. Halting.");
        return false;
    }
    total_bytes += (data_len * 2) * MAX_CH * N_FRAME * 2;

    // 2. fft_window_buffer(PSRAM) fft sample number / ch
    *fft_window_buffer_ptr = (float *)heap_caps_malloc(data_len * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*fft_window_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate FFT window buffer. Halting.");
        return false;
    }
    total_bytes += data_len * sizeof(float);

    // 3. fft_work_buffer(PSRAM) fft sample number / ch
    *fft_work_buffer_ptr = (float *)heap_caps_malloc(data_len * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*fft_work_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate FFT work buffer. Halting.");
        return false;
    }
    total_bytes += data_len * sizeof(float);

    // 4. fft_cplx_buffer(PSRAM) fft sample number / ch
    *fft_cplx_buffer_ptr = (float *)heap_caps_malloc((data_len * 2) * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*fft_cplx_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate FFT cplx buffer. Halting.");
        return false;
    }
    total_bytes += data_len * sizeof(float);

    // 5. fft_result_buffer(PSRAM) all data(float)
    size_t max_total_samples = data_len * MAX_CH * N_FRAME;
    *fft_result_buffer_ptr = (float *)heap_caps_malloc(max_total_samples * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*fft_result_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate FFT result buffer. Halting.");
        return false;
    }
    total_bytes += max_total_samples * sizeof(float);

    // 6. fft_mag_buffer(PSRAM) all data(float)
    *fft_mag_buffer_ptr = (float *)heap_caps_malloc(data_len/2 * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*fft_mag_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate FFT mag buffer. Halting.");
        return false;
    }
    total_bytes += data_len/2 * sizeof(float);

    // 7. rcfar_buffer(PSRAM) (float)
    *rcfar_buffer_ptr = (float *)heap_caps_malloc(data_len/2 * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*rcfar_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate RCFAR buffer. Halting.");
        return false;
    }
    total_bytes += data_len/2 * sizeof(float);

    // 8. mti_dly_buffer(PSRAM) all data(float)
    *mti_dly_buffer_ptr = (float *)heap_caps_malloc(data_len * MAX_CH * sizeof(float), MALLOC_CAP_SPIRAM);
    if (*mti_dly_buffer_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate MTI dly buffer. Halting.");
        return false;
    }
    total_bytes += data_len * MAX_CH * sizeof(float);

    ESP_LOGI(TAG_CORE0, "Allocate Cube Memory: %d bytes", total_bytes);

    return true;
}

static void convert_channel_to_double(const uint8_t *frame_data, float *work_buffer, int channel_index, size_t num_samples, enum _rad_rate rate) {
    if (rate == v53Msps) {
        const uint8_t* p_in_ch = frame_data + channel_index * (num_samples * 3 / 2);

        for (size_t i = 0; i < num_samples / 2; i++) {
            uint8_t b0 = p_in_ch[0];
            uint8_t b1 = p_in_ch[1];
            uint8_t b2 = p_in_ch[2];

            int16_t sample1 = (int16_t)(((uint16_t)b0 << 8) | ((b2 & 0x0F) << 4));
            int16_t sample2 = (int16_t)(((uint16_t)b1 << 8) | (b2 & 0xF0));
            work_buffer[i*2]     = sample1 * INV_32768F;
            work_buffer[i*2 + 1] = sample2 * INV_32768F;
            p_in_ch += 3;
        }

    } else { // v20Msps
        const int16_t* p_in_ch = (const int16_t*)frame_data + channel_index * num_samples;
        for (size_t i = 0; i < num_samples; i++) {
            work_buffer[i] = (float)(p_in_ch[i] / 32768.0f);
        }
    }
}
static bool allocate_doa_buffers(
    float (**doamap_ptr)[NEL][NAZ],
    float (**acfarth_ptr)[NEL][NAZ],
    uint8_t (**acfartmpbuf_ptr)[NEL][NAZ],
    uint8_t (**acfardet_ptr)[NEL][NAZ],
    TargetList **tgtlist_ptr,
    PClud **pclud_ptr,
    Cluster **cluster_ptr,
    Cluster **clusterbuf_ptr,
    uint8_t **usbbuf_ptr,
    KalmanState **kalman_states_ptr
) {
    size_t total_bytes = 0;

    // 1. doamap(PSRAM) all data
    *doamap_ptr = (float (*)[NEL][NAZ])heap_caps_malloc(sizeof(float) * MAX_RCFAR_DET * NEL * NAZ, MALLOC_CAP_SPIRAM);
    if (*doamap_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate doamap. Halting.");
        return false;
    }
    total_bytes += sizeof(float) * MAX_RCFAR_DET * NEL * NAZ;
    // 2. acfar_threshold(PSRAM) all data
    *acfarth_ptr = (float (*)[NEL][NAZ])heap_caps_malloc(sizeof(float) * MAX_RCFAR_DET * NEL * NAZ, MALLOC_CAP_SPIRAM);
    if (*acfarth_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate acfarth. Halting.");
        return false;
    }
    total_bytes += sizeof(float) * MAX_RCFAR_DET * NEL * NAZ;
    // 3. acfar_tmpbuffer(PSRAM) all data
    *acfartmpbuf_ptr = (uint8_t (*)[NEL][NAZ])heap_caps_malloc(sizeof(uint8_t) * MAX_RCFAR_DET * NEL * NAZ, MALLOC_CAP_SPIRAM);
    if (*acfartmpbuf_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate acfartmpbuf. Halting.");
        return false;
    }
    total_bytes += sizeof(uint8_t) * MAX_RCFAR_DET * NEL * NAZ;
    // 4. acfardet(PSRAM) all data
    *acfardet_ptr = (uint8_t (*)[NEL][NAZ])heap_caps_malloc(sizeof(uint8_t) * MAX_RCFAR_DET * NEL * NAZ, MALLOC_CAP_SPIRAM);
    if (*acfardet_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate acfardet. Halting.");
        return false;
    }
    total_bytes += sizeof(uint8_t) * MAX_RCFAR_DET * NEL * NAZ;
    // 5. tgtlist(PSRAM) all data
    *tgtlist_ptr = (TargetList *)heap_caps_malloc(sizeof(TargetList) * MAX_TGTLIST, MALLOC_CAP_SPIRAM);
    if (*tgtlist_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate tgtlist. Halting.");
        return false;
    }
    total_bytes += sizeof(TargetList) * MAX_TGTLIST;
    // 6. pointcloud(PSRAM) all data
    *pclud_ptr = (PClud *)heap_caps_malloc(sizeof(PClud) * MAX_TGTLIST, MALLOC_CAP_SPIRAM);
    if (*pclud_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate pclud. Halting.");
        return false;
    }
    total_bytes += sizeof(PClud) * MAX_TGTLIST;
    // 7. Clister(PSRAM) all data
    *cluster_ptr = (Cluster *)heap_caps_malloc(sizeof(Cluster) * MAX_CLUSTER, MALLOC_CAP_SPIRAM);
    if (*cluster_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate cluster. Halting.");
        return false;
    }
    total_bytes += sizeof(Cluster) * MAX_CLUSTER;
    // 8. Clister buffer(PSRAM) all data
    *clusterbuf_ptr = (Cluster *)heap_caps_malloc(sizeof(Cluster) * MAX_CLUSTER, MALLOC_CAP_SPIRAM);
    if (*clusterbuf_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate cluster buffer. Halting.");
        return false;
    }
    total_bytes += sizeof(Cluster) * MAX_CLUSTER;

    //9. USB buffer(PSRAM)
    *usbbuf_ptr = (uint8_t *)heap_caps_malloc(sizeof(uint8_t) * 16384, MALLOC_CAP_SPIRAM);
    if (*usbbuf_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate usb buffer. Halting.");
        return false;
    }
    total_bytes += sizeof(uint8_t) * 16384;

    //10. KalmanStates(PSRAM)
    *kalman_states_ptr = (KalmanState *)heap_caps_malloc(sizeof(KalmanState) * MAX_CLUSTER, MALLOC_CAP_SPIRAM);
    if (*kalman_states_ptr == NULL) {
        ESP_LOGE(TAG_CORE0, "Failed to allocate kalman_states. Halting.");
        return false;
    }
    total_bytes += sizeof(KalmanState) * MAX_CLUSTER;

    ESP_LOGI(TAG_CORE0, "Allocate DoA Memory: %zu bytes", total_bytes);
    return true;
}
// *****************************************************************************
// Main Function
// *****************************************************************************
int64_t tim1 = 0;
int64_t tim2 = 0;
int64_t tim_total = 0;
static int idle_cnt = 0;
void task_on_core0(void *pvParameters) {
    //Wait until Initialize is done Core1.
    xEventGroupWaitBits(init_event_group, INIT_DONE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

    //Allocate Cube Memory
    static int frame_head = 0;
    static uint8_t *frame_data_rb = NULL;
    static uint8_t *frame_data_1d     = NULL;
    static float   *fft_window_buffer = NULL;
    static float   *fft_work_buffer   = NULL;
    static float   *fft_cplx_buffer   = NULL;
    static float   *fft_result_buffer = NULL;
    static float   *fft_mag_buffer    = NULL;
    static float   *rcfar_buffer      = NULL;
    static float   *mti_dly_buffer    = NULL;
    size_t channel_frame_count = MAX_CH * N_FRAME;
    size_t sampl_pts = Get_SamplPts();
    if (!allocate_cube_buffers(sampl_pts, &frame_data_1d, &fft_window_buffer, &fft_work_buffer, &fft_cplx_buffer, &fft_result_buffer, &fft_mag_buffer, &rcfar_buffer, &mti_dly_buffer)) {
        while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); }
        ESP_LOGW(TAG_CORE0, "Cube Memory allocate failed.");
    }
    frame_data_rb = frame_data_1d;

    //Allocate DoA Memory
    static float      (*doa_map)[NEL][NAZ]             = NULL;
    static float      (*acfar_th)[NEL][NAZ]            = NULL;
    static uint8_t    (*acfar_tmpbuf)[NEL][NAZ]        = NULL;
    static uint8_t    (*acfar_detect)[NEL][NAZ]        = NULL;
    static TargetList *tgt_list                   = NULL;
    static PClud      *pclud                      = NULL;
    static Cluster    *cluster                    = NULL;
    static Cluster    *clusterbuf                 = NULL;
    static uint8_t    *usb_buf                    = NULL;
    static KalmanState *kalman_states             = NULL;
    if (!allocate_doa_buffers(&doa_map, &acfar_th, &acfar_tmpbuf, &acfar_detect, &tgt_list, &pclud, &cluster, &clusterbuf, &usb_buf, &kalman_states)) {
        while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); }
        ESP_LOGW(TAG_CORE0, "DoA Memory allocate failed.");
    }
    memset(cluster,    0, sizeof(Cluster) * MAX_CLUSTER);
    memset(clusterbuf, 0, sizeof(Cluster) * MAX_CLUSTER);
    memset(kalman_states, 0, sizeof(KalmanState) * MAX_CLUSTER);

    //Other
    static int frame_count = 0;
    static int c_start = 0;
    static int cluster_count = 0;
    static int cluster_count_old = 0;
    static uint8_t doa_frame_count = 0;
    TickType_t timestamp = 0;
    uint8_t header[4] = {0xAA, 0x5E, 0x20, 0x00};
    uint8_t footer[4] = {0x55, 0xAA, 0x55, 0xAA};
    dsps_wind_blackman_harris_f32(fft_window_buffer, (int)sampl_pts);
    // Initialize dsp lib
    dsps_fft2r_init_fc32(NULL, (int)sampl_pts*2);
    // Precompute steering vector
    precompute_steering_grid(MAX_CH);
    // Memory Assignment
    args0.doa_map           = doa_map;
    args0.acfar_th          = acfar_th;
    args0.acfar_tmpbuf      = acfar_tmpbuf;
    args0.acfar_detect      = acfar_detect;
    args0.fft_result_buffer = fft_result_buffer;
    args0.sampl_pts         = sampl_pts;
    args0.start_event       = start_event;
    args0.done_event        = done_event;

    args1.doa_map           = doa_map;
    args1.acfar_th          = acfar_th;
    args1.acfar_tmpbuf      = acfar_tmpbuf;
    args1.acfar_detect      = acfar_detect;
    args1.fft_result_buffer = fft_result_buffer;
    args1.sampl_pts         = sampl_pts;
    args1.start_event       = start_event;
    args1.done_event        = done_event;

    ESP_LOGI(TAG_CORE0, "Core%d Start Main Loop", xPortGetCoreID());
    while (1) {
        if (ulTaskNotifyTake(pdTRUE, portMAX_DELAY) == pdTRUE) {
            if (g_ready_frame_p) {
                size_t total_sample_count = sampl_pts * channel_frame_count;
                size_t len_to_copy = m_buffer_len;
                if (len_to_copy > MAX_SAMPL_BYTES * channel_frame_count) {
                    ESP_LOGE(TAG_CORE0, "Frame size %zu bytes exceeds allocated buffer limit of %d bytes", len_to_copy, MAX_SAMPL_BYTES * channel_frame_count);
                    continue;
                }
                // Copy the received frame from the DMA buffer to working buffer.
                uint8_t *read_ptr = (uint8_t *)g_ready_frame_p;
                size_t len_to_sync = (len_to_copy + CONFIG_CACHE_L1_CACHE_LINE_SIZE - 1) & ~(CONFIG_CACHE_L1_CACHE_LINE_SIZE - 1);
                esp_cache_msync((void *)read_ptr, len_to_sync, ESP_CACHE_MSYNC_FLAG_DIR_M2C);
                int write_idx = (frame_head + frame_count) % N_FRAME;
                uint8_t *dst = frame_data_rb + write_idx * len_to_copy;
                memcpy(dst, read_ptr, len_to_copy);
                memcpy(dst + len_to_copy * N_FRAME, read_ptr, len_to_copy);
                g_ready_frame_p = NULL;
                frame_count++;
                if (frame_count < N_FRAME) continue;
                frame_data_1d = frame_data_rb + frame_head * len_to_copy;

tim1 = esp_timer_get_time();
                if (idle_cnt == 0) {
                    taskYIELD();
                }
                for (int c = c_start; c < channel_frame_count; c++) {
                    float *p_out_ch = fft_result_buffer + c * sampl_pts;
                    convert_channel_to_double(frame_data_1d, p_out_ch, c, sampl_pts, rfic_setting.rad_rate);
                    RangeFFT(p_out_ch, sampl_pts, fft_window_buffer, fft_cplx_buffer);
                }


tim2 = esp_timer_get_time();
printf("[Timer ]: FFT %lld ms\n", (tim2 - tim1) / 1000);
tim_total = tim2 - tim1;

                if(mcu_setting.mti_cutoff != 0) {
                    ApplyMTI(fft_result_buffer, mti_dly_buffer, total_sample_count, &mcu_setting);
                }

tim1 = esp_timer_get_time();
printf("[Timer ]: MTI %lld ms\n", (tim1 - tim2) / 1000);
tim_total += (tim1 - tim2);

                //Calculate Magnitude (average of all channels)
                CalcRangeMagAve(fft_mag_buffer, fft_result_buffer, sampl_pts, channel_frame_count);
                //Calculate CFAR
                CalcRangeCFAR(rcfar_buffer, fft_mag_buffer, sampl_pts/2, &mcu_setting, idle_cnt);
                if (idle_cnt < 4) {
                    idle_cnt++;
                }
tim2 = esp_timer_get_time();
printf("[Timer ]: RCFAR %lld ms\n", (tim2 - tim1) / 1000);
tim_total += (tim2 - tim1);

                //Detection
                uint8_t rcfar_detect[sampl_pts/2];
                uint8_t peak_flg[sampl_pts/2];
                int rcfar_detect_count = 0;
                rcfar_detect_count = ApplyRangeCFAR(rcfar_detect, fft_mag_buffer, rcfar_buffer, sampl_pts/2, &mcu_setting, peak_flg);

tim1 = esp_timer_get_time();
printf("[Timer ]: DETECT RBIN %lld ms\n", (tim1 - tim2) / 1000);
tim_total += (tim1 - tim2);

                

                // *********************************************
                // Parallel Task
                // *********************************************
                int detected_bins[MAX_RCFAR_DET];
                int num_detected = collect_detected_bins(rcfar_detect, sampl_pts/2, detected_bins);
                int half = num_detected / 2;
                args0.detected_bins = detected_bins;
                args0.num_bins      = half;
                args0.idx_offset    = 0;
                args1.detected_bins = detected_bins + half;
                args1.num_bins      = num_detected - half;
                args1.idx_offset    = half;
                printf("num_detected %d\n", num_detected);
                if(num_detected > 0) {
                    // Start Parallel Task
                    xEventGroupSetBits(start_event, START_CORE0 | START_CORE1);
                    // Wait Task Done Core0 & Core1
                    xEventGroupWaitBits(done_event, DONE_CORE0| DONE_CORE1, pdTRUE, pdTRUE, portMAX_DELAY);
                }
                // *********************************************
                // Parallel Task End
                // *********************************************
                int tgt_count = 0;
                tgt_count = generate_tgt_list(
                    tgt_list,
                    doa_map,
                    acfar_detect,
                    detected_bins,
                    num_detected
                );
                printf("num_target %d\n", tgt_count);

tim2 = esp_timer_get_time();
if (num_detected > 0) {
printf("[Timer ]: DoA %lld ms", ((tim2 - tim1) / num_detected) / 1000);
} else {
printf("[Timer ]: DoA %lld ms", 0.0l);
}
printf("[Timer ]: DoA Total %lld ms\n", (tim2 - tim1) / 1000);
tim_total += (tim2 - tim1);

                BinToXYZ(tgt_list, pclud, tgt_count, &mcu_setting);
                InversePitchYaw(pclud, tgt_count, &mcu_setting);

tim1 = esp_timer_get_time();
printf("[Timer ]: XYZ %lld ms\n", (tim1 - tim2) / 1000);
tim_total += (tim1 - tim2);

                cluster_count = CalcCluster(pclud, cluster, tgt_count, &mcu_setting);

                MatchClusters(cluster, clusterbuf, cluster_count, cluster_count_old, &mcu_setting);

                float dt = mcu_setting.frame_rate / 1000.0f;
                for (int i = 0; i < cluster_count; i++) {
                    if (!kalman_states[i].valid) {
                        InitKalmanState(&kalman_states[i], &cluster[i].center);
                    }
                    UpdateKalmanFilter(&kalman_states[i], &cluster[i].center, dt, &mcu_setting);
                    cluster[i].center = kalman_states[i].estimated;
                }

                if (cluster_count == 0) {
                    uint8_t new_cluster_count = 0;

                    for (int i = 0; i < cluster_count_old; i++) {
                        
                        if (!kalman_states[i].valid) {
                            // InitKalmanState(&kalman_states[i], &clusterbuf[i].center);
                            continue;
                        }

                        PredictKalmanOnly(&kalman_states[i], dt, &mcu_setting);

                        uint8_t new_status = MAX(cluster[i].status - 1, 0);

                        if(new_status > 0 && kalman_states[i].valid) {
                            cluster[new_cluster_count] = clusterbuf[i];
                            cluster[new_cluster_count].center = kalman_states[i].estimated;
                            cluster[new_cluster_count].status = new_status;
                            new_cluster_count++;
                            printf("PredictKalmanOnly%d", i);
                        }
                    }
                    cluster_count = new_cluster_count;
                }

tim2 = esp_timer_get_time();
printf("[Timer ]: Cluster %lld ms\n", (tim2 - tim1) / 1000);
tim_total += (tim2 - tim1);

                EstimatePose(tgt_list, cluster, cluster_count, kalman_states, &mcu_setting);
                memcpy(clusterbuf, cluster, sizeof(Cluster) * cluster_count);
                cluster_count_old = cluster_count;

tim1 = esp_timer_get_time();
printf("[Timer ]: Pose %lld ms\n", (tim1 - tim2) / 1000);
tim_total += (tim1 - tim2);

                size_t offset = 0;
                uint32_t checksum = 0;
                size_t ch_data_size = sampl_pts/2 * sizeof(float);
                timestamp = xTaskGetTickCount();
                memcpy(&usb_buf[offset], header, SZ_HEADER); offset += SZ_HEADER;
                uint8_t buf[4];
                if (mcu_setting.graph_mode == 0) {
                    memcpy(&usb_buf[offset], fft_mag_buffer, ch_data_size); offset += ch_data_size;
                    memcpy(&usb_buf[offset], rcfar_buffer, ch_data_size); offset += ch_data_size;
                    memcpy(&usb_buf[offset], rcfar_detect, (sampl_pts/2) * sizeof(uint8_t)); offset += (sampl_pts/2) * sizeof(uint8_t);
                } else if (mcu_setting.graph_mode == 1) {
                    for (int i = 0; i < NEL; i++) {
                        memcpy(&usb_buf[offset], doa_map[0][i], (32 * sizeof(float))); offset += (32 * sizeof(float));
                    }
                } else if (mcu_setting.graph_mode == 2) {
                    buf[0] = tgt_count & 0xFF;           //LSB
                    buf[1] = (tgt_count >> 8) & 0xFF;    //MSB
                    buf[2] = cluster_count & 0xFF;
                    buf[3] = doa_frame_count;
                    memcpy(&usb_buf[offset], buf, SZ_INFO); offset += SZ_INFO;
                    UpdateChecksum32(&checksum, buf, 4);
                    memcpy(&usb_buf[offset], &timestamp, SZ_TIMESTAMP); offset += SZ_TIMESTAMP;
                    UpdateChecksum32(&checksum, (uint8_t*)&timestamp, 4);
                    memcpy(&usb_buf[offset], pclud, sizeof(PClud) * tgt_count); offset += sizeof(PClud) * tgt_count;
                    UpdateChecksum32(&checksum, (uint8_t*)pclud, sizeof(PClud) * tgt_count);

                    for (int i = 0; i < cluster_count; i++) {
                        // 1. Send disp_icons & status
                        buf[0] = cluster[i].disp_icons;
                        buf[1] = cluster[i].status;
                        buf[2] = 0;
                        buf[3] = 0;
                        memcpy(&usb_buf[offset], buf, 4); offset += 4;
                        UpdateChecksum32(&checksum, buf, 4);

                        // 2. Send center x, y, z
                        memcpy(&usb_buf[offset], (uint8_t*)&cluster[i].center.x, sizeof(float)); offset += sizeof(float);
                        UpdateChecksum32(&checksum, (uint8_t*)&cluster[i].center.x, sizeof(float));

                        memcpy(&usb_buf[offset], (uint8_t*)&cluster[i].center.y, sizeof(float)); offset += sizeof(float);
                        UpdateChecksum32(&checksum, (uint8_t*)&cluster[i].center.y, sizeof(float));

                        memcpy(&usb_buf[offset], (uint8_t*)&cluster[i].center.z, sizeof(float)); offset += sizeof(float);
                        UpdateChecksum32(&checksum, (uint8_t*)&cluster[i].center.z, sizeof(float));
                    }
                }
                if (mcu_setting.developer_mode == 0) {
                    memcpy(&usb_buf[offset], &checksum, SZ_CHKSUM); offset += SZ_CHKSUM;
                } else {
                    memcpy(&usb_buf[offset], footer, SZ_FOOTER); offset += SZ_FOOTER;
                }
                USB_Write(usb_buf, offset);

tim2 = esp_timer_get_time();
printf("[Timer ]: USB %lld ms\n", (tim2 - tim1) / 1000);
tim_total += (tim2 - tim1);

                // frame_count = 0;
                //Shift frame_data_1d N_SFTFRM
                uint8_t n_sftfrm = mcu_setting.n_sftfrm;
                frame_count = N_FRAME - n_sftfrm;
                c_start = MAX_CH * frame_count;
                frame_head = (frame_head + mcu_setting.n_sftfrm) % N_FRAME;

                //Shift fft_result_buffer
                size_t to_keep = frame_count * MAX_CH * sampl_pts;
                float *src_ptr = fft_result_buffer + (n_sftfrm * MAX_CH * sampl_pts);
                memmove(fft_result_buffer, src_ptr, to_keep * sizeof(float));

                //Increment doa frame
                doa_frame_count++;
tim1 = esp_timer_get_time();
printf("[Timer ]: Memmove %lld ms\n", (tim1 - tim2) / 1000);
tim_total += (tim1 - tim2);
printf("[Timer ]: Total %lld ms\n", tim_total / 1000);

                if (core1_handle) {
                    xTaskNotify(core1_handle, 0, eNoAction);
                    taskYIELD();
                }

            } else {
                ESP_LOGW(TAG_CORE0, "(%d)CSI2 No new data frame pointer was null.", cntr2);
            }
        } else {
            delay_ms(2);
        }
    }
    if (frame_data_1d) heap_caps_free(frame_data_1d);
    if (fft_window_buffer) heap_caps_free(fft_window_buffer);
    if (fft_work_buffer) heap_caps_free(fft_work_buffer);
    if (fft_cplx_buffer) heap_caps_free(fft_cplx_buffer);
    if (fft_result_buffer) heap_caps_free(fft_result_buffer);
    if (fft_mag_buffer) heap_caps_free(fft_mag_buffer);
    if (rcfar_buffer) heap_caps_free(rcfar_buffer);
    if (mti_dly_buffer) heap_caps_free(mti_dly_buffer);
}
static TickType_t last_tick = 0;
void task_on_core1(void *pvParameters) {
    int        cmd_len = 0;
    uint16_t   int_rx[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    uint8_t    read_val[4] = {0, 0, 0, 0};
    uint8_t    frame_ctr_8b = 0;
    bool       capture = false;
    bool       was_capture = false;
    TickType_t time_start;
    int        ret = RFIC_SUCCESS;

    app_message_t rx_msg;

    //Initialize
    USB_Initialize(app_queue);
    GPIO_Initialize();
    SPI_Initialize();
    GPT_Initialize();
    PCNT_Initialize();
    PWM_Initialize();
    RFIC_Initialize();
    CSI_Initialize();
    ESP_LOGI(TAG_CORE1, "Core%d Start Main Loop", xPortGetCoreID());
    ret = RFIC_Startup();
    xEventGroupSetBits(init_event_group, INIT_DONE_BIT);
    //Main Loop
    while (1) {
        if (xQueueReceive(app_queue, &rx_msg, 0) == pdTRUE) {
            ESP_LOG_BUFFER_HEXDUMP(TAG_CORE1, rx_msg.buf, rx_msg.buf_len, ESP_LOG_INFO);
            cmd_len = stringToIntValues(rx_msg.buf, int_rx);
            ESP_LOGI(TAG_CORE1, "cmd_code:%d, data1:%d, data2:%d", int_rx[0], int_rx[1], int_rx[2]);
            if (cmd_len > 0) {
                switch (int_rx[0]) {
                    case W_DAT:
                        RFIC_w_spi(int_rx[1], int_rx[2]);
                        break;
                    case R_DAT:
                        read_val[0] = RFIC_r_spi(int_rx[1], int_rx[2], true);
                        USB_Write(read_val, 1);
                        break;
                    case PDN_CTRL:
                        GPIO_PdnCtrl(int_rx[1]);
                        break;
                    case RSTN_CTRL:
                        GPIO_RstnCtrl(int_rx[1]);
                        break;
                    case FFT_EXEC:
                        frame_ctr_8b = 0;
                        capture = (int_rx[1] == 1);
                        break;
                    case W_DAT_MCU:
                        updateRegMcu(int_rx[1], int_rx[2]);
                        break;
                    case R_DAT_MCU:
                        readRegMcu(int_rx[1], read_val);
                        USB_Write(read_val, 2);
                        break;
                    case DEV_MODE:
                        mcu_setting.developer_mode = int_rx[1];
                        break;
                    default:
                        break;
                }
            }
            memset(int_rx, 0, sizeof(int_rx));
        }
        if (!was_capture & capture) {
            ESP_LOGI(TAG_CORE1, "Start Chrip");
            time_start = xTaskGetTickCount();
            if(SLP2TRX() == RFIC_FAILURE) {
                capture = false;
            } else {
                Start_SlowTrigFreeRun();
            }
        } else if (was_capture & capture) {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            TickType_t now = xTaskGetTickCount();
            ESP_LOGI(TAG_CORE1, "Notify interval: %d ms", (now - last_tick) * portTICK_PERIOD_MS);
            last_tick = now;
        } else if (was_capture & !capture) {
            Stop_SlowTrigFreeRun();
            ESP_LOGI(TAG_CORE1, "Exit Chirp");
            TRX2SLP();
        } else {
            delay_ms(100);
        }
        was_capture = capture;
    }
}