/******************************************************************************
 * File: rfic_utils.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "rfic_utils.h"
// *****************************************************************************
// Sub Function
// *****************************************************************************
int stringToIntValues(const uint8_t* buffer, uint16_t* int_array) {
    int count = 0;
    char* token;
    char tempBuffer[CONFIG_TINYUSB_CDC_RX_BUFSIZE + 1];

    // strtok modifies the original string, so we use a temporary buffer.
    strncpy(tempBuffer, (const char*)buffer, sizeof(tempBuffer) - 1);
    tempBuffer[sizeof(tempBuffer) - 1] = '\0'; // Ensure null-termination

    token = strtok(tempBuffer, ",");
    while (token != NULL && count < 4) {
        int_array[count++] = atoi(token);
        token = strtok(NULL, ",");
    }
    return count;
}

static uint8_t get_byte(uint16_t value, ByteSelect which) {
    return (which == BYTE_HIGH) ? (value >> 8) & 0xFF : value & 0xFF;
}

void get_writeval2byte(uint16_t code, uint8_t *write_val) {
    write_val[0] = get_byte(code, BYTE_HIGH);
    write_val[1] = get_byte(code, BYTE_LOW);
    write_val[2] = 0;
    write_val[3] = 0;
    return;
}

// *****************************************************************************
// RFIC Initial Settings
// *****************************************************************************
const rfic_setting_t default_rfic_setting = {
    .init_cal_enables = {
        .cvco = true,
        .rpwd = true,
        .tpwd = true,
        .radq = true,
        .rad = true,
        .rpga = true,
        .rrc = true,
        .svco = true,
        .stdc = true,
        .slin = true,
        .txg = false,
        .rxg = true,
        .autorun = false
    },
    .incr_cal_enables = {
        .rpwd = true,
        .tpwd = true,
        .radq = true,
        .rad = true,
        .rpga = true,
        .svco = true,
        .stdc = true,
        .slin = true,
        .txg = false,
        .autorun = false
    },
    .sfcw_trxg_GHz       = 60.0,
    .txgcal_rfpow_ref_dB = -0.3,
    .txgcal_tgt_dBm      = 6.0,
    .csi2_smpls_a        = v256,
    .csi2_smpls_b        = v256,
    .rad_rate            = v53Msps,
    .dfilbyps            = false,
    .exec_loop_dur_ms    = 50,
    // .rmx_gain            = v25dB,
    .rmx_gain            = v30_5dB,
    .rpga_gain           = v0dB,
    .rhpf1_fc            = v1MHz,
    .rhpf2_fc            = v1MHz,
    .smodconfig          = A_ONLY,
    .ssetcnta            = 1,
    .ssetcntb            = 1,
    .spatcnt             = 1,
    .swait0_us           = 2.5,
    .ssetwait_us         = 0,
    .spatwait_us         = 0,
    .sfcwa_GHz           = 64.0,
    .sfcwb_GHz           = 64.0,
    .swait1a_us          = 3.2,
    .swait1b_us          = 3.2,
    .swait2a_us          = 0.0125,
    .swait2b_us          = 0.0125,
    .stm1a_us            = 5.45,
    .stm1b_us            = 5.45,
    .stm2a_us            = 0.0125,
    .stm2b_us            = 0.0125,
    .sfsweepa_GHz        = -5.0,
    .sfsweepb_GHz        = -5.0,
    .cwaita_us           = 0.5,
    .cwaitb_us           = 0.5,
    .afemsk_e            = true,
    .afemsk_tm1_us       = 1.075,
};
const mcu_setting_t default_mcu_setting = {
    .frame_rate       = 250,
    .mti_cutoff      = 5,
    .rcfar_guard      = 1,
    .rcfar_ntrain     = 4,
    .rcfar_th_factor  = 1.1875f,
    .rcfar_mode       = 1,
    .rcfar_min_r      = 4,
    .rcfar_max_r      = 255,
    .rcfar_pwindow    = 1,
    .acfar_guard      = 2,
    .acfar_ntrain     = 2,
    .acfar_th_factor  = 1.80f,
    .acfar_mode       = 0,
    .acfar_pwindow    = 0,
    .cluster_radius   = 0.25f,
    .min_cluster_size = 8,
    .cluster_xmin     = -3.0f,
    .cluster_xmax     = 3.0f,
    .cluster_ymin     = 0.0f,
    .cluster_ymax     = 6.0f,
    .cluster_zmin     = -3.0f,
    .cluster_zmax     = 3.0f,
    .location         = 0,
    .wall_stand_1m    = -0.1f,
    .wall_seated_1m   = -0.4f,
    .wall_stand_2m    = -0.1f,
    .wall_seated_2m   = -0.4f,
    .wall_stand_3m    = -0.1f,
    .wall_seated_3m   = -0.4f,
    .ceiling_height   = 2.7f,
    .ceiling_upper    = 1.5f,
    .ceiling_lower    = 0.5f,

    .posture_rise_sensitivity = 0.8f,
    .posture_fall_sensitivity = 0.4f,
    .degree_pitch     = 0,
    .degree_yaw       = 0,
    .trig_freq        = 50,
    .n_sftfrm         = 4,
//
    .graph_mode       = 2,
    .developer_mode   = 0,
};
mcu_setting_t mcu_setting = default_mcu_setting;
// *****************************************************************************
// RFIC Function
// *****************************************************************************
rfic_setting_t rfic_setting = default_rfic_setting;
void RFIC_Initialize(void) {
    ESP_LOGI(TAG_UTIL, "RFIC initialization");
//20Msps
    rfic_setting.rad_rate       = v20Msps;
    rfic_setting.dfilbyps       = true;
    rfic_setting.rhpf1_fc       = v400kHz;
    rfic_setting.rhpf2_fc       = v400kHz;
    rfic_setting.stm1a_us       = 15.1875;
    rfic_setting.sfsweepa_GHz   = -4.125;

//53.3Msps
    // rfic_setting.rad_rate       = v53Msps;
    // rfic_setting.dfilbyps       = false;
    // rfic_setting.rhpf1_fc       = v1MHz;
    // rfic_setting.rhpf2_fc       = v1MHz;
    // rfic_setting.stm1a_us       = 7.1875;
    // rfic_setting.sfsweepa_GHz   = -5.2;

    rfic_setting.csi2_smpls_a   = v256;
    // rfic_setting.sfcwa_GHz      = 63.8;
    rfic_setting.sfcwa_GHz      = 62.2;
    rfic_setting.swait1a_us     =  2.7875;
    rfic_setting.swait2a_us     =  0.0125;
    rfic_setting.stm2a_us       =  0.0125;
    rfic_setting.txgcal_tgt_dBm =  6.0;
    rfic_setting.incr_cal_enables.svco = false;
    rfic_setting.incr_cal_enables.stdc = false;
    rfic_setting.incr_cal_enables.slin = false;
    rfic_setting.incr_cal_enables.txg  = false;
    SET_ALL_CODES(&rfic_setting);
    ESP_LOGI(TAG_UTIL, "RFIC initialization DONE");
}

void Cal_SLIN_limits(void) {
    float freq1_MHz, freq2_MHz;
    float limitl_MHz, limith_MHz;
    uint16_t slincal_limitl, slincal_limith;
    uint8_t write_val[4] = {0, 0, 0, 0};

    freq1_MHz = (float)(rfic_setting.sfcwa_code) + 50000.0f;
    int16_t s_sfsweepa_code = (rfic_setting.sfsweepa_code > 255)? rfic_setting.sfsweepa_code - 512 : rfic_setting.sfsweepa_code;
    freq2_MHz = freq1_MHz + (float)(s_sfsweepa_code) * 40.0f;
    ESP_LOGI(TAG_UTIL, "sfcwa_code:%d, sfsweepa_code:%d", rfic_setting.sfcwa_code, rfic_setting.sfsweepa_code);
    ESP_LOGI(TAG_UTIL, "freq1_MHz:%f, freq2_MHz:%f", freq1_MHz, freq2_MHz);

    limitl_MHz = fminf(freq1_MHz, freq2_MHz);
    limith_MHz = fmaxf(freq1_MHz, freq2_MHz);
    ESP_LOGI(TAG_UTIL, "limitl_MHz:%f, limith_MHz:%f", limitl_MHz, limith_MHz);

    slincal_limitl = (uint16_t)floorf((limitl_MHz / 80.0f / 64.0f - 8.0f) * 2048.0f);
    slincal_limith = (uint16_t)ceilf((limith_MHz / 80.0f / 64.0f - 8.0f) * 2048.0f);
    ESP_LOGI(TAG_UTIL, "slincal_limitl:%d, slincal_limith:%d", slincal_limitl, slincal_limith);

    get_writeval2byte(slincal_limith, write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD6A], write_val);
    get_writeval2byte(slincal_limitl, write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD6E], write_val);
}

void Cal_RXG_Man(void) {
    uint8_t write_val[4] = {0, 0, 0, 0};
    uint8_t read_val[4] = {0, 0, 0, 0};
    uint16_t rfpow_code = 0;
    float rfpow_dBm = 0.0;
    uint16_t bbpow_code = 0;
    float bbpow_dBm = 0.0;
    float rxgdev_dB = 0.0;
    int rxg_rmx_adj = 0.0;
    int rxg_rpga_adj = 0.0;

    write_val[0] = 0x5A;
    RFIC_write(&rfic_registers[PAGEB_ADD04], write_val);
    RFIC_read(&rfic_registers[PAGEB_ADD03], read_val);
// CTCHK_E = 0
    write_val[0] = (read_val[0] & 0xFD);
    RFIC_write(&rfic_registers[PAGEB_ADD03], write_val);
// RINTSG_RF0HPF1 = 0
    RFIC_read(&rfic_registers[PAGE1_ADD3D], read_val);
    write_val[0] = (read_val[0] & 0xDF);
    RFIC_write(&rfic_registers[PAGE1_ADD3D], write_val);

    RFIC_read(&rfic_registers[PAGE1_ADD20], read_val);
    if ( ((read_val[0] >> RXGCAL_TGT_CH) & 0x1) != 0 ) {
        write_val[0] = 0x10;
        RFIC_write(&rfic_registers[PAGE1_ADD1E], write_val);
        RFIC_read(&rfic_registers[PAGE1_ADD20], read_val);
        if ( ((read_val[0] >> RXGCAL_TGT_CH) & 0x1) != 0 ) {
            ESP_LOGW(TAG_UTIL, "Not Finish RX Power level mesurement.");
            return;
        }
    }
// Select PWMEAS_R*_E
    write_val[0] = 0x01 << RXGCAL_TGT_CH;
    RFIC_write(&rfic_registers[PAGE1_ADD1F], write_val);

// T_PWMEAS_STIL_WAIT
    write_val[0] = 0xC4;
    RFIC_write(&rfic_registers[PAGE10_ADD13], write_val);
// T_RXGCAL_WAIT_IF
    write_val[0] = 0x72;
    RFIC_write(&rfic_registers[PAGE10_ADD67], write_val);

//------------------------
// Start Measurement
//------------------------
// RINTSG_MEAS
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE1_ADD3E], write_val);
// PWMEAS_RX_RUN
    RFIC_write(&rfic_registers[PAGE1_ADD1E], write_val);
    GPT_DelayMs(1);
    RFIC_read(&rfic_registers[PAGE1_ADD20], read_val);
    if ( ((read_val[0] >> RXGCAL_TGT_CH) & 0x1) == 1 ) {
        write_val[0] = 0x10;
        RFIC_write(&rfic_registers[PAGE1_ADD1E], write_val);
    } else {
        ESP_LOGW(TAG_UTIL, "Not Finish RX Power level mesurement.");
        return;
    }

//------------------------
// Read BIST RF Power
//------------------------
    switch (RXGCAL_TGT_CH) {
        case 0:
            RFIC_read(&rfic_registers[PAGE1_ADD21], read_val);
            break;
        case 1:
            RFIC_read(&rfic_registers[PAGE1_ADD23], read_val);
            break;
        case 2:
            RFIC_read(&rfic_registers[PAGE1_ADD25], read_val);
            break;
        case 3:
            RFIC_read(&rfic_registers[PAGE1_ADD27], read_val);
            break;
        default:
            break;
    }
    rfpow_code = read_val[0] << 8 | read_val[1];
//------------------------
// Calculate BIST RF Power
//------------------------
    rfpow_dBm = 10 * log10f(rfpow_code) - 85.86;

//------------------------
// BB Power Measurement
//------------------------
// RX_CHSEL
    write_val[0] = 0x4F | (RXGCAL_TGT_CH << 4);
    RFIC_write(&rfic_registers[PAGE0_ADD12], write_val);
// HPF fc=200kHz
    write_val[0] = 0x00;
    RFIC_write(&rfic_registers[PAGE0_ADD13], write_val);
// RMX Low, RPGA 0dB
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD14], write_val);
// RINTSG_F = 3 (1.67 MHz)
    write_val[0] = 0x03;
    RFIC_write(&rfic_registers[PAGE1_ADD3D], write_val);
// T_GPAD0_DDFS1
    write_val[0] = 0x00;
    RFIC_write(&rfic_registers[PAGE11_ADD25], write_val);
//------------------------
// Start Measurement
//------------------------
// RINTSG_MEAS
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE1_ADD3E], write_val);
    GPT_DelayMs(1);
    RFIC_read(&rfic_registers[PAGE1_ADD3E], read_val);
    if ((read_val[0] & 0x01) != 0) {
        ESP_LOGW(TAG_UTIL, "Not Finish RINTSG.");
        return;
    }
//------------------------
// Read BB Power
//------------------------
// R_RINTLV
    RFIC_read(&rfic_registers[PAGE1_ADD3F], read_val);
    bbpow_code = (read_val[0] << 8) | read_val[1];
//------------------------
// Calculate BB Power
//------------------------
    bbpow_dBm = 20 * log10f(bbpow_code) - 92.35;
//------------------------
// Calculate calibratioon codes
//------------------------
    rxgdev_dB = 34.0 - (bbpow_dBm - rfpow_dBm);
    rxg_rmx_adj = (int)roundf(rxgdev_dB / 1.5) + 2;
    // limit to 0 ~ 4
    if (rxg_rmx_adj < 0) {
        rxg_rmx_adj = 0;
    } else if (rxg_rmx_adj > 4){
        rxg_rmx_adj = 4;
    }
    rxg_rpga_adj = (int)roundf((rxgdev_dB - (rxg_rmx_adj - 2) * 1.5) / 0.3) + 17;
    // limit to 0 ~ 45
    if (rxg_rpga_adj < 0) {
        rxg_rpga_adj = 0;
    } else if (rxg_rpga_adj > 45){
        rxg_rpga_adj = 45;
    }
//------------------------
// Write calibration result
//------------------------
// RXGCAL_RPGA0~3_ADJ
    write_val[0] = (uint8_t)rxg_rpga_adj & 0x3F;
    RFIC_write(&rfic_registers[PAGE6_ADD60], write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD61], write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD62], write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD63], write_val);
// RXGCAL_RMX0~3_ADJ
    write_val[0] = (((uint8_t)rxg_rmx_adj & 0x07) << 4) | (rxg_rmx_adj & 0x07);
    RFIC_write(&rfic_registers[PAGE6_ADD65], write_val);
    RFIC_write(&rfic_registers[PAGE6_ADD66], write_val);
//------------------------
// Post process
//------------------------
    // Page 0
    write_val[0] = ((uint8_t)rfic_setting.rhpf1_fc << 4) | (uint8_t)rfic_setting.rhpf2_fc;
    RFIC_write(&rfic_registers[PAGE0_ADD13], write_val);
    write_val[0] = ((uint8_t)rfic_setting.rmx_gain << 3) | rfic_setting.rpga_gain;
    RFIC_write(&rfic_registers[PAGE0_ADD14], write_val);
    RFIC_read(&rfic_registers[PAGEB_ADD03], read_val);
// CTCHK_E = 1
    write_val[0] = read_val[0] | 0x02;
    RFIC_write(&rfic_registers[PAGEB_ADD03], write_val);
    write_val[0] = 0x00;
    RFIC_write(&rfic_registers[PAGEB_ADD04], write_val);
    ESP_LOGI(TAG_UTIL, "RXGCAL Done.");
    return;
}

void Read_Error(void) {
    uint8_t read_val[4] = {0, 0, 0, 0};
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD07], read_val);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGE4_ADD20], read_val);
}

int RFIC_Startup(void) {
    uint8_t write_val[4] = {0, 0, 0, 0};
    uint8_t read_val[4] = {0, 0, 0, 0};

    //PDN = 0
    GPIO_PdnCtrl(0);

    //power on LDO
    GPIO_SetLevel(LDO_EN, 1);
    GPT_DelayMs(200);

    ESP_LOGI(TAG_UTIL, "AK5816 IC Reset & Startup");
    GPIO_PdnCtrl(1);
    GPT_DelayMs(1);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD01], read_val);
    if (read_val[0] != AK5816_CHIP_ID){
        ESP_LOGW(TAG_UTIL, "Chip ID is incorrect. IC is not AK5816(0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00){
        ESP_LOGW(TAG_UTIL, "Error detected after PDN released. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD03], read_val);
// waiting for more than 24ms
    GPT_DelayMs(24);

    GPIO_RstnCtrl(1);
    GPT_DelayMs(1);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00){
        ESP_LOGW(TAG_UTIL, "Error detected after RSTN released. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_LP){
        ESP_LOGW(TAG_UTIL, "IC is not in LP state(0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }

//RPU setting: Disable
    write_val[0] = 0x60;
    RFIC_write(&rfic_registers[PAGE2_ADD0A], write_val);
//Trigger type: Pin input, TRXREJECT_DIS=1
    write_val[0] = 0x34;
    // write_val[0] = 0x30;
    RFIC_write(&rfic_registers[PAGE0_ADD0B], write_val);
//Calibration autorun setting
    write_val[0] = (((uint8_t)rfic_setting.init_cal_enables.autorun) << 1) | (uint8_t)rfic_setting.incr_cal_enables.autorun;
    // write_val[0] = 0x04 | (((uint8_t)rfic_setting.init_cal_enables.autorun) << 1) | (uint8_t)rfic_setting.incr_cal_enables.autorun;
    RFIC_write(&rfic_registers[PAGE0_ADD0C], write_val);
//Internal trigger interval setting
    write_val[0] = rfic_setting.exec_loop_dur_code;
    RFIC_write(&rfic_registers[PAGE0_ADD0D], write_val);

// CSI-2 DCLK P/N swap
    write_val[0] = 0x40;
    RFIC_write(&rfic_registers[PAGE0_ADD0E], write_val);
//Clock lane output setting: Non-Continuous
    write_val[0] = 0x00;
    RFIC_write(&rfic_registers[PAGE0_ADD10], write_val);
//Rx channel setting
    write_val[0] = 0x4F;
    RFIC_write(&rfic_registers[PAGE0_ADD12], write_val);
    write_val[0] = ((uint8_t)rfic_setting.rhpf1_fc << 4) | (uint8_t)rfic_setting.rhpf2_fc;
    RFIC_write(&rfic_registers[PAGE0_ADD13], write_val);
    write_val[0] = ((uint8_t)rfic_setting.rmx_gain << 3) | rfic_setting.rpga_gain;
    RFIC_write(&rfic_registers[PAGE0_ADD14], write_val);
//ADC Sampling Freq
    write_val[0] = 0x20 | (uint8_t)rfic_setting.rad_rate;
    RFIC_write(&rfic_registers[PAGE0_ADD15], write_val);
//Tx setting: All Tx ON
    write_val[0] = 0x0F;
    RFIC_write(&rfic_registers[PAGE0_ADD17], write_val);
//Set A/B pattern setting
    write_val[0] = (rfic_setting.smodconfig << 4) | 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD18], write_val);
//SFCWA frequency setting
    get_writeval2byte(rfic_setting.sfcwa_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD1A], write_val);
//SFCWB frequency setting
    get_writeval2byte(rfic_setting.sfcwb_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD1C], write_val);
//Update sfcwa/b
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE0_ADD19], write_val);
//Time of SWAIT0: Minimum
    write_val[0] = rfic_setting.swait0_code;
    RFIC_write(&rfic_registers[PAGE0_ADD1E], write_val);
    get_writeval2byte(rfic_setting.swait1a_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD1F], write_val);
    get_writeval2byte(rfic_setting.swait1b_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD21], write_val);
    get_writeval2byte(rfic_setting.swait2a_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD23], write_val);
    get_writeval2byte(rfic_setting.swait2b_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD25], write_val);
//Time of STM1
    get_writeval2byte(rfic_setting.stm1a_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD27], write_val);
    get_writeval2byte(rfic_setting.stm1b_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD29], write_val);
//Time of STM2
    get_writeval2byte(rfic_setting.stm2a_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD2B], write_val);
    get_writeval2byte(rfic_setting.stm2b_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD2D], write_val);
//SFSWEEP frequency setting
    get_writeval2byte(rfic_setting.sfsweepa_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD2F], write_val);
    get_writeval2byte(rfic_setting.sfsweepb_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD31], write_val);
//SPAT setting
    write_val[0] = rfic_setting.spatcnt_code;
    RFIC_write(&rfic_registers[PAGE0_ADD33], write_val);
    write_val[0] = rfic_setting.spatwait_code;
    RFIC_write(&rfic_registers[PAGE0_ADD34], write_val);
//SSET setting
    write_val[0] = rfic_setting.ssetcnta_code;
    RFIC_write(&rfic_registers[PAGE0_ADD35], write_val);
    write_val[0] = rfic_setting.ssetcntb_code;
    RFIC_write(&rfic_registers[PAGE0_ADD36], write_val);
    write_val[0] = rfic_setting.ssetwait_code;
    RFIC_write(&rfic_registers[PAGE0_ADD37], write_val);
//CWAITA time setting
    get_writeval2byte(rfic_setting.cwaita_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD38], write_val);
//CWAITB time setting
    get_writeval2byte(rfic_setting.cwaitb_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD3A], write_val);
//Saturated input detection invalid interval
    get_writeval2byte(rfic_setting.afemsk_tm1_code, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD73], write_val);
//Saturated input detection invalid function setting
    write_val[0] = (uint8_t)rfic_setting.afemsk_e;
    RFIC_write(&rfic_registers[PAGE0_ADD72], write_val);

    get_writeval2byte(rfic_setting.sfcw_trxg_code, write_val);
    RFIC_write(&rfic_registers[PAGE1_ADD12], write_val);
    write_val[0] = 0x63 | ((uint8_t)rfic_setting.dfilbyps << 3);
    RFIC_write(&rfic_registers[PAGE2_ADD12], write_val);
//ADC data output setting: Enable (RXBB_OUT_E)
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE2_ADD31], write_val);
//TXGCAL_TGT setting
    get_writeval2byte(rfic_setting.txgcal_tgt_code, write_val);
    RFIC_write(&rfic_registers[PAGE5_ADD24], write_val);
    get_writeval2byte(rfic_setting.txgcal_rfpow_ref_code, write_val);
    RFIC_write(&rfic_registers[PAGE5_ADD26], write_val);
//Caluculate SLIN Limit
    Cal_SLIN_limits();
//Reduce the waiting time for SLINCAL
    write_val[0] = 0x5A;
    RFIC_write(&rfic_registers[PAGEB_ADD04], write_val);
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE10_ADD3A], write_val);
//INITCAL ENABLE
    write_val[0] = (rfic_setting.init_cal_enables.cvco << 6)
        | (rfic_setting.init_cal_enables.rpwd << 5)
        | (rfic_setting.init_cal_enables.tpwd << 4)
        | (rfic_setting.init_cal_enables.radq << 3)
        | (rfic_setting.init_cal_enables.rad << 2)
        | (rfic_setting.init_cal_enables.rpga << 1)
        | (rfic_setting.init_cal_enables.rrc << 0);
    RFIC_write(&rfic_registers[PAGE1_ADD0E], write_val);
    write_val[0] = (rfic_setting.init_cal_enables.svco << 5)
        | (rfic_setting.init_cal_enables.stdc << 3)
        | (rfic_setting.init_cal_enables.slin << 2)
        | (rfic_setting.init_cal_enables.txg << 1);
    RFIC_write(&rfic_registers[PAGE1_ADD0F], write_val);
//INCREMENTALCAL ENABLE
    write_val[0] = (rfic_setting.incr_cal_enables.rpwd << 5)
        | (rfic_setting.incr_cal_enables.tpwd << 4)
        | (rfic_setting.incr_cal_enables.radq << 3)
        | (rfic_setting.incr_cal_enables.rad << 2)
        | (rfic_setting.incr_cal_enables.rpga << 1);
    RFIC_write(&rfic_registers[PAGE1_ADD10], write_val);
    write_val[0] = (rfic_setting.incr_cal_enables.svco << 5)
        + (rfic_setting.incr_cal_enables.stdc << 3)
        + (rfic_setting.incr_cal_enables.slin << 2)
        + (rfic_setting.incr_cal_enables.txg << 1);
    RFIC_write(&rfic_registers[PAGE1_ADD11], write_val);
//CSI2 SAMPLE NUM
    write_val[0] = (rfic_setting.csi2_smpls_b << 4) | rfic_setting.csi2_smpls_a;
    RFIC_write(&rfic_registers[PAGE0_ADD0F], write_val);
//Trig Setting(Use TRIGI)
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGE0_ADD0B], read_val);
    write_val[0] = (read_val[0] | (1 << 2));
    RFIC_write(&rfic_registers[PAGE0_ADD0B], write_val);
//CSI2 CLK Non-continuous
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGE0_ADD10], read_val);
    write_val[0] = read_val[0] & 0xEF;
    RFIC_write(&rfic_registers[PAGE0_ADD10], write_val);
//For Debug
#ifdef PN9_EN
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGE0_ADD10], read_val);
    write_val[0] = read_val[0] | 0x40;
    RFIC_write(&rfic_registers[PAGE0_ADD10], write_val);
#endif
//SWAIT2A time setting 10.6us
    get_writeval2byte(0x034F, write_val);
    RFIC_write(&rfic_registers[PAGE0_ADD23], write_val);
//SSETCNTA Setting
    write_val[0] = (N_CHIRP - 1);
    RFIC_write(&rfic_registers[PAGE0_ADD35], write_val);
//Check LPCAL Error & Execute LPCAL
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00) {
        ESP_LOGW(TAG_UTIL, "Error detected before LPCAL. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    write_val[0] = 0x03;
    RFIC_write(&rfic_registers[PAGE1_ADD0A], write_val);
    GPT_DelayMs(1);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00) {
        ESP_LOGW(TAG_UTIL, "Error detected after LPCAL. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }

//Go Standby state
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayMs(2);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_STBY) {
        ESP_LOGW(TAG_UTIL, "IC is not in STB state(0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
//InitialCAL
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00) {
        ESP_LOGW(TAG_UTIL, "Error detected before Initial CAL. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    write_val[0] = 0x05;
    RFIC_write(&rfic_registers[PAGE1_ADD0B], write_val);
    GPT_DelayMs(14);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGE1_ADD0B], read_val);
    if ((read_val[0] & 0x11) != 0x10) {
        ESP_LOGW(TAG_UTIL, "Initial CAL hasn't been completed. Read-back data is (0x%02x).", read_val[0]);
        read_val[0] = 0xFF;
        RFIC_read(&rfic_registers[PAGE4_ADD0C], read_val);
        RFIC_read(&rfic_registers[PAGE4_ADD0D], read_val);
        RFIC_read(&rfic_registers[PAGE4_ADD1D], read_val);
        return RFIC_FAILURE;
    }
    read_val[0] = 0xff;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00) {
        ESP_LOGW(TAG_UTIL, "Error detected after Initial CAL. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
//Manual RXGainCAL
    Cal_RXG_Man();
//CSI-2 output enable
    write_val[0] = 0xF1;
    RFIC_write(&rfic_registers[PAGE0_ADD11], write_val);
    read_val[0] = 0xff;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00) {
        ESP_LOGW(TAG_UTIL, "Error detected after CSI-2 output enable. Address 0x02 is (0x%02x).", read_val[0]);
        read_val[0] = 0xff;
        RFIC_read(&rfic_registers[PAGEB_ADD06], read_val);
        ESP_LOGW(TAG_UTIL, "Address 0x06 is (0x%02x).", read_val[0]);
        RFIC_read(&rfic_registers[PAGEB_ADD07], read_val);
        ESP_LOGW(TAG_UTIL, "Address 0x07 is (0x%02x).", read_val[0]);
        write_val[0] = 0x20;
        RFIC_set_page((write_val[0] & 0x0F));
        RFIC_write(&rfic_registers[PAGEB_ADD02], write_val);
        read_val[0] = 0xff;
        RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
        return RFIC_FAILURE;
    }
//Go Sleep State
    write_val[0] = 0x04;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayMs(2);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00){
        ESP_LOGW(TAG_UTIL, "Error detected after transition to sleep state. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_SLP) {
        ESP_LOGW(TAG_UTIL, "IC is not in SLP state(0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }

    ESP_LOGI(TAG_UTIL, "---AK5816 IC reset & start up End----");
    return RFIC_SUCCESS;
}
int SLP2TRX(void) {
    uint8_t write_val[4] = {0, 0, 0, 0};
    uint8_t read_val[4] = {0, 0, 0, 0};

    // -----------------------------------------
    // Go to standby state
    // -----------------------------------------
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(500);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_STBY) {
        ESP_LOGW(TAG_UTIL, "IC is not in STB state(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Go to TRX state
    // -----------------------------------------
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(100);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_TRX) {
        ESP_LOGW(TAG_UTIL, "IC is not in TRX state(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    return RFIC_SUCCESS;
}
int TRX2SLP(void) {
    uint8_t write_val[4] = {0, 0, 0, 0};
    uint8_t read_val[4] = {0, 0, 0, 0};

    // -----------------------------------------
    // Go to standby state
    // -----------------------------------------
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(500);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_STBY) {
        ESP_LOGW(TAG_UTIL, "IC is not in STB state after Trig(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Clear ONESHOT error (RPU error) 
    // -----------------------------------------
    write_val[0] = 0x11;
    RFIC_set_page((write_val[0] & 0x0F));
    RFIC_write(&rfic_registers[PAGEB_ADD02], write_val);

    // -----------------------------------------
    // Go SLEEP state
    // -----------------------------------------
    write_val[0] = 0x04;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayMs(2);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00){
        ESP_LOGW(TAG_UTIL, "Error detected after transition to sleep state. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Clear RPU error
    // -----------------------------------------
    write_val[0] = 0x71;
    RFIC_set_page((write_val[0] & 0x0F));
    RFIC_write(&rfic_registers[PAGEB_ADD02], write_val);

    return RFIC_SUCCESS;
}
int Run_Chirp(void) {
    uint8_t write_val[4] = {0, 0, 0, 0};
    uint8_t read_val[4] = {0, 0, 0, 0};
    uint8_t NextBurstIsEven = 0;

    // -----------------------------------------
    // Go to standby state
    // -----------------------------------------
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(500);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_STBY) {
        ESP_LOGW(TAG_UTIL, "IC is not in STB state(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Go to TRX state
    // -----------------------------------------
    write_val[0] = 0x01;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(100);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_TRX) {
        ESP_LOGW(TAG_UTIL, "IC is not in TRX state(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Trigger
    // -----------------------------------------
    printf("Trig\n");
    PWM_TrigLoop();
    // -----------------------------------------
    // Go to standby state
    // -----------------------------------------
    write_val[0] = 0x02;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayUs(500);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD08], read_val);
    if ((read_val[0] & 0x3F) != AK5816_STATE_STBY) {
        ESP_LOGW(TAG_UTIL, "IC is not in STB state after Trig(0x%02x)", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Clear ONESHOT error (RPU error) 
    // -----------------------------------------
    write_val[0] = 0x11;
    RFIC_set_page((write_val[0] & 0x0F));
    RFIC_write(&rfic_registers[PAGEB_ADD02], write_val);
// Execute STBCHK
    // write_val[0] = 0x07;
    // RFIC_write(&rfic_registers[PAGE1_ADD0B], write_val);
    // GPT_DelayMs(2); //RPWD/TPWD/RADQ/RAD/RPGA Incr Cal(Total 1770us)
    // -----------------------------------------
    // Check STBCHK_DONE
    // -----------------------------------------
    // read_val[0] = 0xFF;
    // RFIC_read(&rfic_registers[PAGE1_ADD0B], read_val);
    // if ((read_val[0] & 0x20) != 0x20) {
    //     ESP_LOGW(TAG_UTIL, "Error: STBCHK_DONE(0x%02x)", read_val[0]);
    //     return RFIC_FAILURE;
    // }
    // -----------------------------------------
    // Go SLEEP state
    // -----------------------------------------
    write_val[0] = 0x04;
    RFIC_write(&rfic_registers[PAGE0_ADD0A], write_val);
    GPT_DelayMs(2);
    read_val[0] = 0xFF;
    RFIC_read(&rfic_registers[PAGEB_ADD02], read_val);
    if ((read_val[0] & 0x70) != 0x00){
        ESP_LOGW(TAG_UTIL, "Error detected after transition to sleep state. Address 0x02 is (0x%02x).", read_val[0]);
        return RFIC_FAILURE;
    }
    // -----------------------------------------
    // Clear RPU error
    // -----------------------------------------
    write_val[0] = 0x71;
    RFIC_set_page((write_val[0] & 0x0F));
    RFIC_write(&rfic_registers[PAGEB_ADD02], write_val);
    if (NextBurstIsEven == 1){
        // Update calibration items : RPWD/TPWD/RADQ/RAD/RPGA/RXG
        // write_val[0] = 0x3E;
        write_val[0] = 0x00;
        RFIC_write(&rfic_registers[PAGE1_ADD10], write_val);
        write_val[0] = 0x00;
        RFIC_write(&rfic_registers[PAGE1_ADD11], write_val);
        NextBurstIsEven = 0;
    }
    else if (NextBurstIsEven == 0){
        // Update calibration items : SVCO/STDC/SLIN
        write_val[0] = 0x00;
        RFIC_write(&rfic_registers[PAGE1_ADD10], write_val);
        RFIC_write(&rfic_registers[PAGE1_ADD11], write_val);
        NextBurstIsEven = 1;
    }


    return RFIC_SUCCESS;
}

// *****************************************************************************
// MCU Function
// *****************************************************************************
void updateRegMcu(uint16_t address, uint16_t value) {
    switch (address) {
        case ADRS_LPTIME:
            mcu_setting.frame_rate = value;
            printf("Write frame_rate:%d\n", mcu_setting.frame_rate);
            break;
        case ADRS_MTI:
            mcu_setting.mti_cutoff = value;
            printf("Write mti_cuttoff:%d\n", mcu_setting.mti_cutoff);
            break;
        case ADRS_RCFARGUARD:
            mcu_setting.rcfar_guard = value;
            printf("Write rcfar_guard:%d\n", mcu_setting.rcfar_guard);
            break;
        case ADRS_RCFARTRAIN:
            mcu_setting.rcfar_ntrain = value;
            printf("Write rcfar_ntrain:%d\n", mcu_setting.rcfar_ntrain);
            break;
        case ADRS_RCFARTH:
            mcu_setting.rcfar_th_factor = ((float)value / 256);
            printf("Write rcfar_th_factor:%f\n", mcu_setting.rcfar_th_factor);
            break;
        case ADRS_RCFARMODE:
            mcu_setting.rcfar_mode = (uint8_t)value;
            printf("Write rcfar_mode:%d\n", mcu_setting.rcfar_mode);
            break;
        case ADRS_RCFAR_MIN:
            mcu_setting.rcfar_min_r = (uint8_t)value;
            printf("Write rcfar_min_r:%d\n", mcu_setting.rcfar_min_r);
            break;
        case ADRS_RCFAR_MAX:
            mcu_setting.rcfar_max_r = (uint8_t)value;
            printf("Write rcfar_max_r:%d\n", mcu_setting.rcfar_max_r);
            break;
        case ADRS_RCFAR_PWIN:
            mcu_setting.rcfar_pwindow = (uint8_t)value;
            printf("Write rcfar_pwindow:%d\n", mcu_setting.rcfar_pwindow);
            break;
        case ADRS_ACFARGUARD:
            mcu_setting.acfar_guard = (uint8_t)value;
            printf("Write acfar_guard:%d\n", mcu_setting.acfar_guard);
            break;
        case ADRS_ACFARTRAIN:
            mcu_setting.acfar_ntrain = (uint8_t)value;
            printf("Write acfar_ntrain:%d\n", mcu_setting.acfar_ntrain);
            break;
        case ADRS_ACFARTH:
            mcu_setting.acfar_th_factor = ((float)value / 256);
            printf("Write acfar_th_factor:%f\n", mcu_setting.acfar_th_factor);
            break;
        case ADRS_ACFARMODE:
            mcu_setting.acfar_mode = (uint8_t)value;
            printf("Write acfar_mode:%d\n", mcu_setting.acfar_mode);
            break;
        case ADRS_ACFAR_PWIN:
            mcu_setting.acfar_pwindow = (uint8_t)value;
            printf("Write acfar_pwindow:%d\n", mcu_setting.acfar_pwindow);
            break;
        case ADRS_CLST_RAD:
            mcu_setting.cluster_radius = ((float)value / 256);
            printf("Write cluster_radius:%f\n", mcu_setting.cluster_radius);
            break;
        case ADRS_MIN_CLSTSZ:
            mcu_setting.min_cluster_size = value;
            printf("Write min_cluster_count:%d\n", mcu_setting.min_cluster_size);
            break;
        case ADRS_CLS_XMIN:
            mcu_setting.cluster_xmin = ((float)(int16_t)value / 256);
            printf("Write cluster_xmin:%f\n", mcu_setting.cluster_xmin);
            break;
        case ADRS_CLS_XMAX:
            mcu_setting.cluster_xmax = ((float)(int16_t)value / 256);
            printf("Write cluster_xmax:%f\n", mcu_setting.cluster_xmax);
            break;
        case ADRS_CLS_YMIN:
            mcu_setting.cluster_ymin = ((float)(int16_t)value / 256);
            printf("Write cluster_ymin:%f\n", mcu_setting.cluster_ymin);
            break;
        case ADRS_CLS_YMAX:
            mcu_setting.cluster_ymax = ((float)(int16_t)value / 256);
            printf("Write cluster_ymax:%f\n", mcu_setting.cluster_ymax);
            break;
        case ADRS_CLS_ZMIN:
            mcu_setting.cluster_zmin = ((float)(int16_t)value / 256);
            printf("Write cluster_zmin:%f\n", mcu_setting.cluster_zmin);
            break;
        case ADRS_CLS_ZMAX:
            mcu_setting.cluster_zmax = ((float)(int16_t)value / 256);
            printf("Write cluster_zmax:%f\n", mcu_setting.cluster_zmax);
            break;
        case ADRS_LOCATION:
            mcu_setting.location = (uint8_t)value;
            printf("Write location:%d\n", mcu_setting.location);
            break;
        case ADRS_STND_1M:
            mcu_setting.wall_stand_1m = ((float)(int16_t)value / 256);
            printf("Write wall_stand_1m:%f\n", mcu_setting.wall_stand_1m);
            break;
        case ADRS_SEATED_1M:
            mcu_setting.wall_seated_1m = ((float)(int16_t)value / 256);
            printf("Write wall_seated_1m:%f\n", mcu_setting.wall_seated_1m);
            break;
        case ADRS_STND_2M:
            mcu_setting.wall_stand_2m = ((float)(int16_t)value / 256);
            printf("Write wall_stand_2m:%f\n", mcu_setting.wall_stand_2m);
            break;
        case ADRS_SEATED_2M:
            mcu_setting.wall_seated_2m = ((float)(int16_t)value / 256);
            printf("Write wall_seated_2m:%f\n", mcu_setting.wall_seated_2m);
            break;
        case ADRS_STND_3M:
            mcu_setting.wall_stand_3m = ((float)(int16_t)value / 256);
            printf("Write wall_stand_3m:%f\n", mcu_setting.wall_stand_3m);
            break;
        case ADRS_SEATED_3M:
            mcu_setting.wall_seated_3m = ((float)(int16_t)value / 256);
            printf("Write wall_seated_3m:%f\n", mcu_setting.wall_seated_3m);
            break;
        case ADRS_CEILHGT:
            mcu_setting.ceiling_height = ((float)value / 256);
            printf("Write ceiling_height:%f\n", mcu_setting.ceiling_height);
            break;
        case ADRS_CEILUP:
            mcu_setting.ceiling_upper = ((float)value / 256);
            printf("Write ceiling_upper:%f\n", mcu_setting.ceiling_upper);
            break;
        case ADRS_CEILLOW:
            mcu_setting.ceiling_lower = ((float)value / 256);
            printf("Write ceiling_lower:%f\n", mcu_setting.ceiling_lower);
            break;
        case ADRS_POST_RSENSE:
            mcu_setting.posture_rise_sensitivity = ((float)value / 256);
            printf("Write posture_rise_sensitivity:%f\n", mcu_setting.posture_rise_sensitivity);
            break;
        case ADRS_POST_FSENSE:
            mcu_setting.posture_fall_sensitivity = ((float)value / 256);
            printf("Write posture_fall_sensitivity:%f\n", mcu_setting.posture_fall_sensitivity);
            break;
        case ADRS_DEG_PITCH:
            mcu_setting.degree_pitch = (int8_t)(uint8_t)value;
            mcu_setting.degree_pitch = (mcu_setting.degree_pitch < -90)? -90 : (mcu_setting.degree_pitch > 90)? 90 : mcu_setting.degree_pitch;
            printf("Write degree_pitch:%d\n", mcu_setting.degree_pitch);
            break;
        case ADRS_DEG_YAW:
            mcu_setting.degree_yaw = (int8_t)(uint8_t)value;
            mcu_setting.degree_yaw = (mcu_setting.degree_yaw < -90)? -90 : (mcu_setting.degree_yaw > 90)? 90 : mcu_setting.degree_yaw;
            printf("Write degree_yaw:%d\n", mcu_setting.degree_yaw);
            break;
        case ADRS_TRIGFREQ:
            mcu_setting.trig_freq = value;
            PWM_SetSlowFreq((uint32_t)mcu_setting.trig_freq);
            printf("Write trig_freq:%d\n", mcu_setting.trig_freq);
            break;
        case ADRS_NSFTFRM:
            mcu_setting.n_sftfrm = value;
            printf("Write n_sftfrm:%d\n", mcu_setting.n_sftfrm);
            break;
        //
        case ADRS_GRAPH_MODE:
            mcu_setting.graph_mode = (uint8_t)value;
            break;
        default:
            break;
    }
}

void readRegMcu(uint16_t address, uint8_t* rd) {
    uint16_t tmp;
    rd[0] = 0x00;
    rd[1] = 0x00;
    switch (address) {
        case ADRS_LPTIME:
            rd[0] = mcu_setting.frame_rate & 0x00FF;
            rd[1] = (mcu_setting.frame_rate >> 8) & 0x00FF;
            printf("Read frame_rate:%d\n", mcu_setting.frame_rate);
            break;
        case ADRS_MTI:
            rd[0] = mcu_setting.mti_cutoff & 0xFF;
            rd[1] = (mcu_setting.mti_cutoff >> 8) & 0xFF;
            printf("Read mti_cuttoff:%d\n", mcu_setting.mti_cutoff);
            break;
        case ADRS_RCFARGUARD:
            rd[0] = mcu_setting.rcfar_guard & 0x00FF;
            rd[1] = (mcu_setting.rcfar_guard >> 8) & 0x00FF;
            printf("Read rcfar_guard:%d\n", mcu_setting.rcfar_guard);
            break;
        case ADRS_RCFARTRAIN:
            rd[0] = mcu_setting.rcfar_ntrain & 0x00FF;
            rd[1] = (mcu_setting.rcfar_ntrain >> 8) & 0x00FF;
            printf("Read rcfar_ntrain:%d\n", mcu_setting.rcfar_ntrain);
            break;
        case ADRS_RCFARTH:
            tmp = (uint16_t)(mcu_setting.rcfar_th_factor * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read rcfar_th_factor:%f\n", mcu_setting.rcfar_th_factor);
            break;
        case ADRS_RCFARMODE:
            rd[0] = mcu_setting.rcfar_mode & 0xFF;
            printf("Read rcfar_mode:%d\n", mcu_setting.rcfar_mode);
            break;
        case ADRS_RCFAR_MIN:
            rd[0] = mcu_setting.rcfar_min_r & 0xFF;
            printf("Read rcfar_min_r:%d\n", mcu_setting.rcfar_min_r);
            break;
        case ADRS_RCFAR_MAX:
            rd[0] = mcu_setting.rcfar_max_r & 0xFF;
            printf("Read rcfar_max_r:%d\n", mcu_setting.rcfar_max_r);
            break;
        case ADRS_RCFAR_PWIN:
            rd[0] = mcu_setting.rcfar_pwindow & 0xFF;
            printf("Read rcfar_pwindow:%d\n", mcu_setting.rcfar_pwindow);
            break;
        case ADRS_ACFARGUARD:
            rd[0] = mcu_setting.acfar_guard & 0xFF;
            printf("Read acfar_guard:%d\n", mcu_setting.acfar_guard);
            break;
        case ADRS_ACFARTRAIN:
            rd[0] = mcu_setting.acfar_ntrain & 0xFF;
            printf("Read acfar_ntrain:%d\n", mcu_setting.acfar_ntrain);
            break;
        case ADRS_ACFARTH:
            tmp = (uint16_t)(mcu_setting.acfar_th_factor * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read acfar_th_factor:%f\n", mcu_setting.acfar_th_factor);
            break;
        case ADRS_ACFARMODE:
            rd[0] = mcu_setting.acfar_mode & 0xFF;
            printf("Read acfar_mode:%d\n", mcu_setting.acfar_mode);
            break;
        case ADRS_ACFAR_PWIN:
            rd[0] = mcu_setting.acfar_pwindow & 0xFF;
            printf("Read acfar_pwindow:%d\n", mcu_setting.acfar_pwindow);
            break;
        case ADRS_CLST_RAD:
            tmp = (uint16_t)(mcu_setting.cluster_radius * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_radius:%f\n", mcu_setting.cluster_radius);
            break;
        case ADRS_MIN_CLSTSZ:
            rd[0] = mcu_setting.min_cluster_size & 0x00FF;
            rd[1] = (mcu_setting.min_cluster_size >> 8) & 0x00FF;
            printf("Read min_cluster_count:%d\n", mcu_setting.min_cluster_size);
            break;
        case ADRS_CLS_XMIN:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_xmin * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_xmin:%f\n", mcu_setting.cluster_xmin);
            break;
        case ADRS_CLS_XMAX:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_xmax * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_xmax:%f\n", mcu_setting.cluster_xmax);
            break;
        case ADRS_CLS_YMIN:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_ymin * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_ymin:%f\n", mcu_setting.cluster_ymin);
            break;
        case ADRS_CLS_YMAX:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_ymax * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_ymax:%f\n", mcu_setting.cluster_ymax);
            break;
        case ADRS_CLS_ZMIN:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_zmin * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_zmin:%f\n", mcu_setting.cluster_zmin);
            break;
        case ADRS_CLS_ZMAX:
            tmp = (uint16_t)((int16_t)(mcu_setting.cluster_zmax * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read cluster_zmax:%f\n", mcu_setting.cluster_zmax);
            break;
        case ADRS_LOCATION:
            rd[0] = mcu_setting.location & 0xFF;
            printf("Read location:%d\n", mcu_setting.location);
            break;
        case ADRS_STND_1M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_stand_1m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_stand_1m:%f\n", mcu_setting.wall_stand_1m);
            break;
        case ADRS_SEATED_1M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_seated_1m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_seated_1m:%f\n", mcu_setting.wall_seated_1m);
            break;
        case ADRS_STND_2M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_stand_2m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_stand_2m:%f\n", mcu_setting.wall_stand_2m);
            break;
        case ADRS_SEATED_2M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_seated_2m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_seated_2m:%f\n", mcu_setting.wall_seated_2m);
            break;
        case ADRS_STND_3M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_stand_3m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_stand_3m:%f\n", mcu_setting.wall_stand_3m);
            break;
        case ADRS_SEATED_3M:
            tmp = (uint16_t)((int16_t)(mcu_setting.wall_seated_3m * 256));
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read wall_seated_3m:%f\n", mcu_setting.wall_seated_3m);
            break;
        case ADRS_CEILHGT:
            tmp = (uint16_t)(mcu_setting.ceiling_height * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read ceiling_height:%f\n", mcu_setting.ceiling_height);
            break;
        case ADRS_CEILUP:
            tmp = (uint16_t)(mcu_setting.ceiling_upper * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read ceiling_upper:%f\n", mcu_setting.ceiling_upper);
            break;
        case ADRS_CEILLOW:
            tmp = (uint16_t)(mcu_setting.ceiling_lower * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read ceiling_lower:%f\n", mcu_setting.ceiling_lower);
            break;
        case ADRS_POST_RSENSE:
            tmp = (uint16_t)(mcu_setting.posture_rise_sensitivity * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read posture_rise_sensitivity:%f\n", mcu_setting.posture_rise_sensitivity);
            break;
        case ADRS_POST_FSENSE:
            tmp = (uint16_t)(mcu_setting.posture_fall_sensitivity * 256);
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read posture_fall_sensitivity:%f\n", mcu_setting.posture_fall_sensitivity);
            break;
        case ADRS_DEG_PITCH:
            tmp = (uint16_t)(uint8_t)mcu_setting.degree_pitch;
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read degree_pitch:%d\n", mcu_setting.degree_pitch);
            break;
        case ADRS_DEG_YAW:
            tmp = (uint16_t)(uint8_t)mcu_setting.degree_yaw;
            rd[0] = tmp & 0x00FF;
            rd[1] = (tmp >> 8) & 0x00FF;
            printf("Read degree_yaw:%d\n", mcu_setting.degree_yaw);
            break;
        case ADRS_TRIGFREQ:
            rd[0] = mcu_setting.trig_freq & 0x00FF;
            rd[1] = (mcu_setting.trig_freq >> 8) & 0x00FF;
            printf("Read trig_freq:%d\n", mcu_setting.trig_freq);
            break;
        case ADRS_NSFTFRM:
            rd[0] = mcu_setting.n_sftfrm & 0x00FF;
            rd[1] = (mcu_setting.n_sftfrm >> 8) & 0x00FF;
            printf("Read n_sftfrm:%d\n", mcu_setting.n_sftfrm);
            break;
        //
        case ADRS_GRAPH_MODE:
            rd[0] = mcu_setting.graph_mode & 0xFF;
            break;
        default:
            break;
    }
}


void UpdateChecksum32(uint32_t* checksum, const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        *checksum += data[i];
    }
}
