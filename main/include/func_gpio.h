/******************************************************************************
 * File: func_gpio.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_FUNC_GPIO_H
#define INCLUDE_FUNC_GPIO_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "func_common.h"
// *****************************************************************************
// Parameter
// *****************************************************************************
static const char *TAG_GPIO = "GPIO";

#define IRQ    GPIO_NUM_31 //Input
#define LDO_EN GPIO_NUM_21 //Output
#define TRIGI  GPIO_NUM_26 //Output
#define EXEC   GPIO_NUM_32 //Output
#define RSTN   GPIO_NUM_33 //Output
#define PDN    GPIO_NUM_34 //Output
#define DBGMON GPIO_NUM_36 //Output
#define C6_EN  GPIO_NUM_54 //Output

#define GPIO_OUTPUT_PIN_SEL ((1ULL<<LDO_EN) | (1ULL<<TRIGI) | (1ULL<<EXEC) | (1ULL<<RSTN) | (1ULL<<PDN) | (1ULL<<DBGMON) | (1ULL<<C6_EN))
#define GPIO_INPUT_PIN_SEL  (1ULL<<IRQ)

//Use Pullup
#define CSN       GPIO_NUM_27
//Not Use Pullup
#define C6_CLK    GPIO_NUM_15
#define NO_CONN   GPIO_NUM_43
#define RMII_RXDV GPIO_NUM_45
#define RMII_RXD0 GPIO_NUM_46
#define RMII_RXD1 GPIO_NUM_47
#define RMII_MDC  GPIO_NUM_48
#define GPIO_PULLUP_PIN_SEL ((1ULL<<CSN) | (1ULL<<C6_CLK) | (1ULL<<NO_CONN) | (1ULL<<RMII_RXDV) | (1ULL<<RMII_RXD0) | (1ULL<<RMII_RXD1) | (1ULL<<RMII_MDC))


// *****************************************************************************
// Prototypes
// *****************************************************************************
void GPIO_Initialize(void);
void GPIO_SetLevel(gpio_num_t gpio_num, uint32_t level);
void GPIO_ChkLevel(gpio_num_t gpio_num);
void GPIO_PdnCtrl(uint32_t state);
void GPIO_RstnCtrl(uint32_t state);

#endif // INCLUDE_FUNC_GPIO_H