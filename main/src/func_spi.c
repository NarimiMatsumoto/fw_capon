/******************************************************************************
 * File: func_spi.c
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#include "func_spi.h"

void SPI_Initialize(void) {
    ESP_LOGI(TAG_SPI, "SPI initialization");

    spi_bus_config_t buscfg = {
        .mosi_io_num = CDTI,
        .miso_io_num = CDTO,
        .sclk_io_num = CCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 16
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_DISABLED));

    spi_device_interface_config_t devcfg = {
        .command_bits = 0,
        .address_bits = 0,
        .dummy_bits = 0,
        .mode = 0,
        .clock_speed_hz = SPI_MASTER_FREQ_20M,
        .duty_cycle_pos = 0,
        .cs_ena_pretrans = 0,
        .cs_ena_posttrans = 0,
        .input_delay_ns = 0,
        .spics_io_num = CSN,
        .flags = 0,
        .queue_size = 1,
    };
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &devcfg, &spi_device_handle));

    t.flags = SPI_TRANS_USE_RXDATA | SPI_TRANS_USE_TXDATA;
    t.length = 16;
    t.rxlength = 16;

    ESP_LOGI(TAG_SPI, "SPI initialization DONE");
    return;
}

static void w_spi(uint8_t add, uint8_t data) {
    t.tx_data[0] = add;
    t.tx_data[1] = data;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_device_handle, &t));
    return;
}

static uint8_t r_spi(uint8_t add) {
    t.tx_data[0] = (add | 0x80);
    t.tx_data[1] = 0x00;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_device_handle, &t));
    return t.rx_data[1];
}

static uint8_t current_page = 0xFF;
void RFIC_set_page(uint8_t page) {
    if (page == 0xFF) {return;}
    else if (page != current_page) {
        if( page != current_page) {
            w_spi(0x02, page);
            // ESP_LOGI(TAG_SPI, "Page changed: %d -> %d", current_page, page);
            current_page = page;
        }
    }
    return;
}

//Single byte
void RFIC_w_spi(uint8_t add, uint8_t data) {
    w_spi(add, data);
    // ESP_LOGI(TAG_SPI, "Write: 0x%x, 0x%x:", add, data);
    return;
}

//Single byte
uint8_t RFIC_r_spi(uint8_t add, uint8_t data, bool chk) {
    uint8_t rd_buf;
    rd_buf = r_spi(add);
    // ESP_LOGI(TAG_SPI, "Read: 0x%x, 0x%x:", add, rd_buf);

    if(chk) {
        if(rd_buf != data) {
            ESP_LOGI(TAG_SPI, "Read error Exp: 0x%x:", data);
        }
    }
    return rd_buf;
}


RFIC_Register rfic_registers[REG_NUM] = {
    RFIC_REG_TABLE
};
//Multi byte
void RFIC_write(const RFIC_Register *reg, const uint8_t *data) {
    RFIC_set_page(reg->page);
    for (int i = 0; i < reg->bytenum; i++) {
        RFIC_w_spi(reg->address + i, data[i]);
    }
}
//Multi byte
void RFIC_read(const RFIC_Register *reg, uint8_t *buf) {
    RFIC_set_page(reg->page);
    for (int i = 0; i < reg->bytenum; i++) {
        buf[i] = RFIC_r_spi(reg->address + i, 0x00, false);
    }
}



