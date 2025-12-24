/******************************************************************************
 * File: rfic_util.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_RFIC_UTISL_H
#define INCLUDE_RFIC_UTISL_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "func_common.h"
#include "func_spi.h"
#include "func_gpio.h"
#include "func_gptimer.h"
#include "func_pcnt.h"
#include "func_pwm.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_UTIL  = "UTILS";
typedef enum {
    BYTE_LOW,
    BYTE_HIGH
} ByteSelect;
extern RFIC_Register rfic_registers[REG_NUM];
#define RXGCAL_TGT_CH 0
#define MAX_SAMPL_PTS 1024
#define MAX_SAMPL_BYTES MAX_SAMPL_PTS * 2 //16bit data
#define MAX_CH 16

//RFIC Parameter
#define AK5816_CHIP_ID            0x61
#define AK5816_STATE_PDN          0x00
#define AK5816_STATE_LP           0x01
#define AK5816_STATE_STBY         0x03
#define AK5816_STATE_TRX          0x04
#define AK5816_STATE_SLP          0x08
#define AK5816_CORE_CHIP_INFO     PAGEB_ADD01 /* Chip ID and Chip Version    ID */
#define AK5816_CORE_PAGE_SETTING  PAGEB_ADD02 /* Register page setting    */
#define AK5816_CORE_BASIC_SETTING PAGEB_ADD03 /* Basic settings */
#define AK5816_CORE_MAGIC         PAGEB_ADD04 /* T_MAGIC */
#define AK5816_CORE_SPI_ERR       PAGEB_ADD05 /* SPI Error indication */
#define AK5816_CORE_CONT_ERR      PAGEB_ADD06 /* Continuous Error indication  */
#define AK5816_CORE_ONESHOT_ERR   PAGEB_ADD07 /* One-shot Error indication */
#define AK5816_CORE_STATE         PAGEB_ADD08 /* State indication */
#define AK5816_CORE_RPUSTATE      PAGEB_ADD09 /* RPU State indication */
// *****************************************************************************
// Prototypes
// *****************************************************************************
int  stringToIntValues(const uint8_t* buffer, uint16_t* int_array);
void get_writeval2byte(uint16_t code, uint8_t *write_val);
void RFIC_Initialize(void);
void Cal_SLIN_limits(void);
void Cal_RXG_Man(void);
void Read_Error(void);
int  RFIC_Startup(void);
int  Run_Chirp(void);
void updateRegMcu(uint16_t address, uint16_t value);
void readRegMcu(uint16_t address, uint8_t* rd);
void UpdateChecksum32(uint32_t* checksum, const uint8_t* data, size_t len);
int SLP2TRX(void);
int TRX2SLP(void);
#endif // INCLUDE_RFIC_UTILS_H