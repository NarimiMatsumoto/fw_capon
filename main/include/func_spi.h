/******************************************************************************
 * File: func_spi.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_SPI_H
#define INCLUDE_FUNC_SPI_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "func_common.h"
#include "rficreg_table.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_SPI = "SPI";
#define CSN  GPIO_NUM_27 //Output
#define CDTO GPIO_NUM_28 //Input
#define CDTI GPIO_NUM_29 //Output
#define CCLK GPIO_NUM_30 //Output
static spi_device_handle_t spi_device_handle;
static spi_transaction_t t;

// *****************************************************************************
// Prototypes
// *****************************************************************************
void SPI_Initialize(void);
void RFIC_set_page(uint8_t page);
void RFIC_w_spi(uint8_t add, uint8_t data);
uint8_t RFIC_r_spi(uint8_t add, uint8_t data, bool chk);
void RFIC_write(const RFIC_Register *reg, const uint8_t *data);
void RFIC_read(const RFIC_Register *reg, uint8_t *buf);
// *****************************************************************************
// Macro
// *****************************************************************************

#endif // INCLUDE_FUNC_SPI_H