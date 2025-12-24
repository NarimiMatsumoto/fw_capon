/******************************************************************************
 * File: func_common.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_COMMON_H
#define INCLUDE_FUNC_COMMON_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "sdkconfig.h"
#include "esp_log.h"
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_timer.h"
// *****************************************************************************
// Parameter
// *****************************************************************************
extern EventGroupHandle_t init_event_group;
#define INIT_DONE_BIT BIT0

#define RFIC_SUCCESS 0
#define RFIC_FAILURE -1
#define CTL_PIN TRIGI
#define N_CHIRP 1 //per Trig
#define N_FRAME 32
#define N_TOTFRM N_CHIRP * N_FRAME
#define N_SFTFRM  4
#define SZ_HEADER 4
#define SZ_FOOTER 4
#define SZ_INFO   4
#define SZ_TIMESTAMP   4
#define SZ_CHKSUM 4

typedef struct {
    bool cvco;
    bool rpwd;
    bool tpwd;
    bool radq;
    bool rad;
    bool rpga;
    bool rrc;
    bool svco;
    bool stdc;
    bool slin;
    bool txg;
    bool rxg;

    bool autorun;
} init_cal_enables_t;

typedef struct {
    bool rpwd;
    bool tpwd;
    bool radq;
    bool rad;
    bool rpga;
    bool svco;
    bool stdc;
    bool slin;
    bool txg;

    bool autorun;
} incr_cal_enables_t;

enum _rad_rate {
    v53Msps = 0,
    v20Msps = 1
};

enum _hpf_fc {
    v200kHz = 1,
    v400kHz = 2,
    v667kHz = 3,
    v1MHz   = 4,
    v2MHz   = 5,
    v4MHz   = 6,
    v8MHz   = 7
};

enum _rmx_gain {
    v25dB   = 0,
    v30_5dB = 1
};

enum _rpga_gain {
    vm6dB = 0,
    vm3dB = 1,
    v0dB  = 2,
    v3dB  = 3,
    v6dB  = 4,
    v9dB  = 5
};

enum _modconfig {
    A_ONLY          = 0,
    B_ONLY          = 1,
    A_FOLLOWED_BY_B = 2,
    CW              = 3
};

enum _smpls {
    v32   = 0,
    v64   = 1,
    v128  = 2,
    v256  = 3,
    v512  = 4,
    v1024 = 5,
    v2048 = 6,
    v4096 = 7
};

typedef struct {
    init_cal_enables_t init_cal_enables;
    incr_cal_enables_t incr_cal_enables;
    double sfcw_trxg_GHz;
    uint16_t sfcw_trxg_code;

    double txgcal_rfpow_ref_dB;
    double txgcal_tgt_dBm;
    uint16_t txgcal_rfpow_ref_code;
    uint16_t txgcal_tgt_code;

    enum _smpls csi2_smpls_a;
    enum _smpls csi2_smpls_b;
    int csi2_smpls_a_val;
    int csi2_smpls_b_val;


    enum _rad_rate rad_rate;
    bool dfilbyps;
    int exec_loop_dur_ms;
    uint8_t exec_loop_dur_code;
    enum _rmx_gain rmx_gain;
    enum _rpga_gain rpga_gain;
    enum _hpf_fc rhpf1_fc;
    enum _hpf_fc rhpf2_fc;
    

    enum _modconfig smodconfig;

    unsigned int ssetcnta;
    unsigned int ssetcntb;
    unsigned int spatcnt;
    uint8_t ssetcnta_code;
    uint8_t ssetcntb_code;
    uint8_t spatcnt_code;

    double swait0_us;
    double ssetwait_us;
    double spatwait_us;
    uint8_t swait0_code;
    uint8_t ssetwait_code;
    uint8_t spatwait_code;

    double sfcwa_GHz;
    double sfcwb_GHz;
    uint16_t sfcwa_code;
    uint16_t sfcwb_code;

    double swait1a_us;
    double swait1b_us;
    double swait2a_us;
    double swait2b_us;
    double stm1a_us;
    double stm1b_us;
    double stm2a_us;
    double stm2b_us;
    uint16_t swait1a_code;
    uint16_t swait1b_code;
    uint16_t swait2a_code;
    uint16_t swait2b_code;
    uint16_t stm1a_code;
    uint16_t stm1b_code;
    uint16_t stm2a_code;
    uint16_t stm2b_code;

    double sfsweepa_GHz;
    double sfsweepb_GHz;
    uint16_t sfsweepa_code;
    uint16_t sfsweepb_code;

    double cwaita_us;
    double cwaitb_us;
    uint16_t cwaita_code;
    uint16_t cwaitb_code;

    bool afemsk_e;
    double afemsk_tm1_us;
    uint16_t afemsk_tm1_code;

} rfic_setting_t;
extern const rfic_setting_t default_rfic_setting;
extern rfic_setting_t rfic_setting;

typedef struct {
    uint16_t frame_rate;
    uint16_t  mti_cutoff;
    uint16_t rcfar_guard;
    uint16_t rcfar_ntrain;
    float    rcfar_th_factor;
    uint8_t  rcfar_mode;
    uint8_t  rcfar_min_r;
    uint8_t  rcfar_max_r;
    uint8_t  rcfar_pwindow;
    uint8_t  acfar_guard;
    uint8_t  acfar_ntrain;
    float    acfar_th_factor;
    uint8_t  acfar_mode;
    uint8_t  acfar_pwindow;
    float    cluster_radius;
    uint16_t min_cluster_size;
    float    cluster_xmin;
    float    cluster_xmax;
    float    cluster_ymin;
    float    cluster_ymax;
    float    cluster_zmin;
    float    cluster_zmax;

    uint8_t  location;

    float    wall_stand_1m;
    float    wall_seated_1m;
    float    wall_stand_2m;
    float    wall_seated_2m;
    float    wall_stand_3m;
    float    wall_seated_3m;

    float    ceiling_height;
    float    ceiling_upper;
    float    ceiling_lower;

    float    posture_rise_sensitivity;
    float    posture_fall_sensitivity;
    //
    uint8_t  graph_mode;
    uint8_t  developer_mode;
    int8_t   degree_pitch;
    int8_t   degree_yaw;
    uint16_t  trig_freq;
    uint8_t   n_sftfrm;
} mcu_setting_t;
extern const mcu_setting_t default_mcu_setting;
extern mcu_setting_t mcu_setting;
#define ADRS_LPTIME     0
#define ADRS_MTI        1
#define ADRS_RCFARGUARD 2
#define ADRS_RCFARTRAIN 3
#define ADRS_RCFARTH    4
#define ADRS_RCFARMODE  5
#define ADRS_RCFAR_MIN  6
#define ADRS_RCFAR_MAX  7
#define ADRS_RCFAR_PWIN 8
#define ADRS_ACFARGUARD 9
#define ADRS_ACFARTRAIN 10
#define ADRS_ACFARTH    11
#define ADRS_ACFARMODE  12
#define ADRS_ACFAR_PWIN 13
#define ADRS_CLST_RAD   14
#define ADRS_MIN_CLSTSZ 15
#define ADRS_CLS_XMIN   16
#define ADRS_CLS_XMAX   17
#define ADRS_CLS_YMIN   18
#define ADRS_CLS_YMAX   19
#define ADRS_CLS_ZMIN   20
#define ADRS_CLS_ZMAX   21
#define ADRS_LOCATION   22
#define ADRS_STND_1M    23
#define ADRS_SEATED_1M  24
#define ADRS_STND_2M    25
#define ADRS_SEATED_2M  26
#define ADRS_STND_3M    27
#define ADRS_SEATED_3M  28
#define ADRS_CEILHGT    29
#define ADRS_CEILUP     30
#define ADRS_CEILLOW    31
#define ADRS_POST_RSENSE 32
#define ADRS_POST_FSENSE 33
#define ADRS_DEG_PITCH  34
#define ADRS_DEG_YAW    35
#define ADRS_TRIGFREQ    128
#define ADRS_NSFTFRM     129
//
#define ADRS_GRAPH_MODE 255
// *****************************************************************************
// Prototypes
// *****************************************************************************

// *****************************************************************************
// Macro
// *****************************************************************************
#define delay_ms(delay) vTaskDelay(delay / portTICK_PERIOD_MS); //delay resolution = CONFIG_FREERTOS_HZ

#define SET_SFCW_TRXG_CODE(val_ptr) do { \
    int tmpval = (int)round(((val_ptr)->sfcw_trxg_GHz - 50.0) * 1000.0); \
    if (tmpval >= 0 && tmpval <= 0x3FFF) { \
        (val_ptr)->sfcw_trxg_code = tmpval; \
    } else { \
        printf("[Error] sfcw_trxg of %d (%f GHz) is out of range. Set to %d (%f GHz)!\n", \
            tmpval, tmpval / 1000.0 + 50.0, 10000, 10000 / 1000.0 + 50.0); \
        (val_ptr)->sfcw_trxg_code = 10000; \
    } \
} while (0)

#define SET_TXGCAL_RFPWR_REF_CODE(val_ptr) do { \
    int tmpval = (int)round(10432 * pow(10.0, (val_ptr)->txgcal_rfpow_ref_dB / 10.0)) + 32768; \
    if (tmpval >= 0 && tmpval <= 0xFFFF) { \
        (val_ptr)->txgcal_rfpow_ref_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->txgcal_rfpow_ref_code = 0; \
        } else { \
            (val_ptr)->txgcal_rfpow_ref_code = 0xFFFF; \
        } \
        printf("[Error] txgcal_rfpow_ref_code of %d is out of range. Set to %d!\n", \
            tmpval, (val_ptr)->txgcal_rfpow_ref_code); \
    } \
} while (0)


#define SET_TXGCAL_TGT_CODE(val_ptr) do { \
    int tmpval = (int)round((val_ptr)->txgcal_tgt_dBm * 102.4); \
    if (tmpval >= -2048 && tmpval <= 0x7FF) { \
        (val_ptr)->txgcal_tgt_code = ((uint16_t)tmpval) & 0xFFF; \
    } else { \
        if (tmpval < -2048) { \
            (val_ptr)->txgcal_tgt_code = ((uint16_t)(-2048)) & 0xFFF; \
        } else { \
            (val_ptr)->txgcal_tgt_code = 0x7FF; \
        } \
        printf("[Error] txgcal_tgt_code of %d (%f dBm) is out of range. Set to %d (%f dBm)!\n", \
            tmpval, tmpval / 102.4, (val_ptr)->txgcal_tgt_code, (val_ptr)->txgcal_tgt_code / 102.4); \
    } \
} while (0)

#define SET_CSI2_SMPLS_A_CODE(val_ptr) (val_ptr)->csi2_smpls_a_val = (int)pow(2, (val_ptr)->csi2_smpls_a + 5)

#define SET_CSI2_SMPLS_B_CODE(val_ptr) (val_ptr)->csi2_smpls_b_val = (int)pow(2, (val_ptr)->csi2_smpls_b + 5)

#define SET_EXEC_LOOP_DUR_CODE(val_ptr) do { \
    int tmpval = (int)round((val_ptr)->exec_loop_dur_ms / 10.0) - 1; \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->exec_loop_dur_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->exec_loop_dur_code = 0; \
        } else { \
            (val_ptr)->exec_loop_dur_code = 0xFF; \
        } \
        printf("[Error] exec_loop_dur_code of %d (%d ms) is out of range. Set to %d (%d ms)!\n", \
            tmpval, (tmpval + 1) * 10, \
            (val_ptr)->exec_loop_dur_code, ((val_ptr)->exec_loop_dur_code + 1) * 10); \
    } \
} while (0)

#define SET_SSETCNTA_CODE(val_ptr) do { \
    int tmpval = (val_ptr)->ssetcnta - 1; \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->ssetcnta_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->ssetcnta_code = 0; \
        } else { \
            (val_ptr)->ssetcnta_code = 0xFF; \
        } \
        printf("[Error] ssetcnta_code of %d (%d) is out of range. Set to %d (%d)!\n", \
            tmpval, tmpval + 1, (val_ptr)->ssetcnta_code, (val_ptr)->ssetcnta_code + 1); \
    } \
} while (0)

#define SET_SSETCNTB_CODE(val_ptr) do { \
    int tmpval = (val_ptr)->ssetcntb - 1; \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->ssetcntb_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->ssetcntb_code = 0; \
        } else { \
            (val_ptr)->ssetcntb_code = 0xFF; \
        } \
        printf("[Error] ssetcntb_code of %d (%d) is out of range. Set to %d (%d)!\n", \
            tmpval, tmpval + 1, (val_ptr)->ssetcntb_code, (val_ptr)->ssetcntb_code + 1); \
    } \
} while (0)

#define SET_SPATCNT_CODE(val_ptr) do { \
    int tmpval = (val_ptr)->spatcnt - 1; \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->spatcnt_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->spatcnt_code = 0; \
        } else { \
            (val_ptr)->spatcnt_code = 0xFF; \
        } \
        printf("[Error] spatcnt_code of %d (%d) is out of range. Set to %d (%d)!\n", \
            tmpval, tmpval + 1, (val_ptr)->spatcnt_code, (val_ptr)->spatcnt_code + 1); \
    } \
} while (0)


#define SET_SWAIT0_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->swait0_us * 80.0); \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->swait0_code = tmpval; \
    } else { \
        printf("[Error] swait0_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, 200, 200 / 80.0); \
        (val_ptr)->swait0_code = 200; \
    } \
} while (0)

#define SET_SSETWAIT_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->ssetwait_us / 25.0); \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->ssetwait_code = tmpval; \
    } else { \
        printf("[Error] ssetwait_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval * 25.0, 0, 0 * 25.0); \
        (val_ptr)->ssetwait_code = 0; \
    } \
} while (0)


#define SET_SPATWAIT_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->spatwait_us / 250.0); \
    if (tmpval >= 0 && tmpval <= 0xFF) { \
        (val_ptr)->spatwait_code = tmpval; \
    } else { \
        printf("[Error] spatwait_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval * 250.0, 0, 0 * 250.0); \
        (val_ptr)->spatwait_code = 0; \
    } \
} while (0)

#define SET_SFCWA_CODE(val_ptr) do { \
    int tmpval = round(((val_ptr)->sfcwa_GHz - 50.0) * 1000.0); \
    if (tmpval >= 0 && tmpval <= 0x3FFF) { \
        (val_ptr)->sfcwa_code = tmpval; \
    } else { \
        printf("[Error] sfcwa of %d (%f GHz) is out of range. Set to %d (%f GHz)!\n", \
            tmpval, tmpval / 1000.0 + 50.0, 10000, 10000 / 1000.0 + 50.0); \
        (val_ptr)->sfcwa_code = 10000; \
    } \
} while (0)

#define SET_SFCWB_CODE(val_ptr) do { \
    int tmpval = round(((val_ptr)->sfcwb_GHz - 50.0) * 1000.0); \
    if (tmpval >= 0 && tmpval <= 0x3FFF) { \
        (val_ptr)->sfcwb_code = tmpval; \
    } else { \
        printf("[Error] sfcwb of %d (%f GHz) is out of range. Set to %d (%f GHz)!\n", \
            tmpval, tmpval / 1000.0 + 50.0, 10000, 10000 / 1000.0 + 50.0); \
        (val_ptr)->sfcwb_code = 10000; \
    } \
} while (0)

#define SET_SWAIT1A_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->swait1a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->swait1a_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->swait1a_code = 1; \
        } else { \
            (val_ptr)->swait1a_code = 0xFFFF; \
        } \
        printf("[Error] swait1a_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->swait1a_code, (val_ptr)->swait1a_code / 80.0); \
    } \
} while (0)

#define SET_SWAIT1B_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->swait1a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->swait1b_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->swait1b_code = 1; \
        } else { \
            (val_ptr)->swait1b_code = 0xFFFF; \
        } \
        printf("[Error] swait1b_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->swait1b_code, (val_ptr)->swait1b_code / 80.0); \
    } \
} while (0)

#define SET_SWAIT2A_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->swait2a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->swait2a_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->swait2a_code = 1; \
        } else { \
            (val_ptr)->swait2a_code = 0xFFFF; \
        } \
        printf("[Error] swait2a_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->swait2a_code, (val_ptr)->swait2a_code / 80.0); \
    } \
} while (0)

#define SET_SWAIT2B_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->swait2a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->swait2b_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->swait2b_code = 1; \
        } else { \
            (val_ptr)->swait2b_code = 0xFFFF; \
        } \
        printf("[Error] swait2b_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->swait2b_code, (val_ptr)->swait2b_code / 80.0); \
    } \
} while (0)

#define SET_STM1A_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->stm1a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->stm1a_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->stm1a_code = 1; \
        } else { \
            (val_ptr)->stm1a_code = 0xFFFF; \
        } \
        printf("[Error] stm1a_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->stm1a_code, (val_ptr)->stm1a_code / 80.0); \
    } \
} while (0)

#define SET_STM1B_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->stm1b_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->stm1b_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->stm1b_code = 1; \
        } else { \
            (val_ptr)->stm1b_code = 0xFFFF; \
        } \
        printf("[Error] stma1b_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->stm1b_code, (val_ptr)->stm1b_code / 80.0); \
    } \
} while (0)

#define SET_STM2A_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->stm2a_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->stm2a_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->stm2a_code = 1; \
        } else { \
            (val_ptr)->stm2a_code = 0xFFFF; \
        } \
        printf("[Error] stma2a_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->stm2a_code, (val_ptr)->stm2a_code / 80.0); \
    } \
} while (0)

#define SET_STM2B_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->stm2b_us * 80.0); \
    if (tmpval >= 1 && tmpval <= 0xFFFF) { \
        (val_ptr)->stm2b_code = tmpval; \
    } else { \
        if (tmpval < 1) { \
            (val_ptr)->stm2b_code = 1; \
        } else { \
            (val_ptr)->stm2b_code = 0xFFFF; \
        } \
        printf("[Error] stma2b_code of %d (%f us) is out of range. Set to %d (%f us)!\n", \
            tmpval, tmpval / 80.0, (val_ptr)->stm2b_code, (val_ptr)->stm2b_code / 80.0); \
    } \
} while (0)

#define SET_SFSWEEPA_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->sfsweepa_GHz / 0.04); \
    if (tmpval >= -175 && tmpval <= 175) { \
        (val_ptr)->sfsweepa_code = ((uint16_t)tmpval) & 0x1FF; \
    } else { \
        if (tmpval < -175) { \
            (val_ptr)->sfsweepa_code = ((uint16_t)-175) & 0x1FF; \
        } else { \
            (val_ptr)->sfsweepa_code = ((uint16_t)175) & 0x1FF; \
        } \
        printf("[Error] sfsweepa_code of %d (%f GHz) is out of range. Set to %d (%f GHz)!\n", \
            tmpval, tmpval * 0.04, \
            (((int16_t)(val_ptr)->sfsweepa_code << 3) >> 3), \
            (((int16_t)(val_ptr)->sfsweepa_code << 3) >> 3) * 0.04); \
    } \
} while (0)

#define SET_SFSWEEPB_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->sfsweepb_GHz / 0.04); \
    if (tmpval >= -175 && tmpval <= 175) { \
        (val_ptr)->sfsweepb_code = ((uint16_t)tmpval) & 0x1FF; \
    } else { \
        if (tmpval < -175) { \
            (val_ptr)->sfsweepb_code = ((uint16_t)-175) & 0x1FF; \
        } else { \
            (val_ptr)->sfsweepb_code = ((uint16_t)175) & 0x1FF; \
        } \
        printf("[Error] sfsweepb_code of %d (%f GHz) is out of range. Set to %d (%f GHz)!\n", \
            tmpval, tmpval * 0.04, \
            (((int16_t)(val_ptr)->sfsweepb_code << 3) >> 3), \
            (((int16_t)(val_ptr)->sfsweepb_code << 3) >> 3) * 0.04); \
    } \
} while (0)

#define SET_CWAITA_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->cwaita_us * 80.0); \
    if (tmpval >= 0 && tmpval <= 0x1FFF) { \
        (val_ptr)->cwaita_code = tmpval; \
    } else { \
        printf("[Error] cwaita_code of %d (%f us) is out of range. Set to %d, (%f us)!\n", \
            tmpval, tmpval / 80.0, 40, 40 / 80.0); \
        (val_ptr)->cwaita_code = 40; \
    } \
} while (0)

#define SET_CWAITB_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->cwaitb_us * 80.0); \
    if (tmpval >= 0 && tmpval <= 0x1FFF) { \
        (val_ptr)->cwaitb_code = tmpval; \
    } else { \
        printf("[Error] cwaitb_code of %d (%f us) is out of range. Set to %d, (%f us)!\n", \
            tmpval, tmpval / 80.0, 40, 40 / 80.0); \
        (val_ptr)->cwaitb_code = 40; \
    } \
} while (0)


#define SET_AFEMSK_TM1_CODE(val_ptr) do { \
    int tmpval = round((val_ptr)->afemsk_tm1_us * 80.0); \
    if (tmpval >= 0 && tmpval <= 0x1FFF) { \
        (val_ptr)->afemsk_tm1_code = tmpval; \
    } else { \
        if (tmpval < 0) { \
            (val_ptr)->afemsk_tm1_code = 0; \
        } else { \
            (val_ptr)->afemsk_tm1_code = 0x1FFF; \
        } \
        printf("[Error] afemsk_tm1_code of %d (%f us) is out of range. Set to %d, (%f us)!\n", \
            tmpval, tmpval / 80.0, \
            (val_ptr)->afemsk_tm1_code, (val_ptr)->afemsk_tm1_code / 80.0); \
    } \
} while (0)


#define SET_ALL_CODES(val_ptr) do { \
    SET_SFCW_TRXG_CODE(val_ptr); \
    SET_TXGCAL_RFPWR_REF_CODE(val_ptr); \
    SET_TXGCAL_TGT_CODE(val_ptr); \
    SET_CSI2_SMPLS_A_CODE(val_ptr); \
    SET_CSI2_SMPLS_B_CODE(val_ptr); \
    SET_EXEC_LOOP_DUR_CODE(val_ptr); \
    SET_SSETCNTA_CODE(val_ptr); \
    SET_SSETCNTB_CODE(val_ptr); \
    SET_SPATCNT_CODE(val_ptr); \
    SET_SWAIT0_CODE(val_ptr); \
    SET_SSETWAIT_CODE(val_ptr); \
    SET_SPATWAIT_CODE(val_ptr); \
    SET_SFCWA_CODE(val_ptr); \
    SET_SFCWB_CODE(val_ptr); \
    SET_SWAIT1A_CODE(val_ptr); \
    SET_SWAIT1B_CODE(val_ptr); \
    SET_SWAIT2A_CODE(val_ptr); \
    SET_SWAIT2B_CODE(val_ptr); \
    SET_STM1A_CODE(val_ptr); \
    SET_STM1B_CODE(val_ptr); \
    SET_STM2A_CODE(val_ptr); \
    SET_STM2B_CODE(val_ptr); \
    SET_SFSWEEPA_CODE(val_ptr); \
    SET_SFSWEEPB_CODE(val_ptr); \
    SET_CWAITA_CODE(val_ptr); \
    SET_CWAITB_CODE(val_ptr); \
    SET_AFEMSK_TM1_CODE(val_ptr); \
} while (0);


#endif // INCLUDE_FUNC_COMMON_H