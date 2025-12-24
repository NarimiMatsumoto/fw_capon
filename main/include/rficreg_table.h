/******************************************************************************
 * File: rficreg_table.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_RFIC_TABLE_H
#define INCLUDE_RFIC_TABLE_H
// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "func_common.h"

// *****************************************************************************
// Parameter
// *****************************************************************************
typedef struct {
    uint8_t page;
    uint8_t address;
    uint8_t bytenum;
} RFIC_Register;

enum {
    PAGEB_ADD00,
    PAGEB_ADD01,
    PAGEB_ADD02,
    PAGEB_ADD03,
    PAGEB_ADD04,
    PAGEB_ADD05,
    PAGEB_ADD06,
    PAGEB_ADD07,
    PAGEB_ADD08,
    PAGEB_ADD09,
    PAGE0_ADD0A,
    PAGE0_ADD0B,
    PAGE0_ADD0C,
    PAGE0_ADD0D,
    PAGE0_ADD0E,
    PAGE0_ADD0F,
    PAGE0_ADD10,
    PAGE0_ADD11,
    PAGE0_ADD12,
    PAGE0_ADD13,
    PAGE0_ADD14,
    PAGE0_ADD15,
    PAGE0_ADD16,
    PAGE0_ADD17,
    PAGE0_ADD18,
    PAGE0_ADD19,
    PAGE0_ADD1A,
    PAGE0_ADD1B,
    PAGE0_ADD1C,
    PAGE0_ADD1D,
    PAGE0_ADD1E,
    PAGE0_ADD1F,
    PAGE0_ADD20,
    PAGE0_ADD21,
    PAGE0_ADD22,
    PAGE0_ADD23,
    PAGE0_ADD24,
    PAGE0_ADD25,
    PAGE0_ADD26,
    PAGE0_ADD27,
    PAGE0_ADD28,
    PAGE0_ADD29,
    PAGE0_ADD2A,
    PAGE0_ADD2B,
    PAGE0_ADD2C,
    PAGE0_ADD2D,
    PAGE0_ADD2E,
    PAGE0_ADD2F,
    PAGE0_ADD30,
    PAGE0_ADD31,
    PAGE0_ADD32,
    PAGE0_ADD33,
    PAGE0_ADD34,
    PAGE0_ADD35,
    PAGE0_ADD36,
    PAGE0_ADD37,
    PAGE0_ADD38,
    PAGE0_ADD39,
    PAGE0_ADD3A,
    PAGE0_ADD3B,
    PAGE0_ADD3C,
    PAGE0_ADD3D,
    PAGE0_ADD3E,
    PAGE0_ADD3F,
    PAGE0_ADD40,
    PAGE0_ADD41,
    PAGE0_ADD42,
    PAGE0_ADD43,
    PAGE0_ADD44,
    PAGE0_ADD45,
    PAGE0_ADD46,
    PAGE0_ADD47,
    PAGE0_ADD48,
    PAGE0_ADD49,
    PAGE0_ADD4A,
    PAGE0_ADD4B,
    PAGE0_ADD4C,
    PAGE0_ADD4D,
    PAGE0_ADD4E,
    PAGE0_ADD4F,
    PAGE0_ADD50,
    PAGE0_ADD51,
    PAGE0_ADD52,
    PAGE0_ADD53,
    PAGE0_ADD54,
    PAGE0_ADD55,
    PAGE0_ADD56,
    PAGE0_ADD57,
    PAGE0_ADD58,
    PAGE0_ADD59,
    PAGE0_ADD5A,
    PAGE0_ADD5B,
    PAGE0_ADD5C,
    PAGE0_ADD5D,
    PAGE0_ADD5E,
    PAGE0_ADD5F,
    PAGE0_ADD60,
    PAGE0_ADD61,
    PAGE0_ADD62,
    PAGE0_ADD63,
    PAGE0_ADD64,
    PAGE0_ADD65,
    PAGE0_ADD66,
    PAGE0_ADD67,
    PAGE0_ADD68,
    PAGE0_ADD69,
    PAGE0_ADD6A,
    PAGE0_ADD6B,
    PAGE0_ADD6C,
    PAGE0_ADD6D,
    PAGE0_ADD6E,
    PAGE0_ADD6F,
    PAGE0_ADD70,
    PAGE0_ADD71,
    PAGE0_ADD72,
    PAGE0_ADD73,
    PAGE0_ADD74,
    PAGE0_ADD75,
    PAGE0_ADD76,
    PAGE0_ADD77,
    PAGE0_ADD78,
    PAGE1_ADD0A,
    PAGE1_ADD0B,
    PAGE1_ADD0C,
    PAGE1_ADD0D,
    PAGE1_ADD0E,
    PAGE1_ADD0F,
    PAGE1_ADD10,
    PAGE1_ADD11,
    PAGE1_ADD12,
    PAGE1_ADD13,
    PAGE1_ADD14,
    PAGE1_ADD15,
    PAGE1_ADD16,
    PAGE1_ADD17,
    PAGE1_ADD18,
    PAGE1_ADD19,
    PAGE1_ADD1A,
    PAGE1_ADD1B,
    PAGE1_ADD1C,
    PAGE1_ADD1D,
    PAGE1_ADD1E,
    PAGE1_ADD1F,
    PAGE1_ADD20,
    PAGE1_ADD21,
    PAGE1_ADD22,
    PAGE1_ADD23,
    PAGE1_ADD24,
    PAGE1_ADD25,
    PAGE1_ADD26,
    PAGE1_ADD27,
    PAGE1_ADD28,
    PAGE1_ADD29,
    PAGE1_ADD2A,
    PAGE1_ADD2B,
    PAGE1_ADD2C,
    PAGE1_ADD2D,
    PAGE1_ADD2E,
    PAGE1_ADD2F,
    PAGE1_ADD30,
    PAGE1_ADD31,
    PAGE1_ADD32,
    PAGE1_ADD33,
    PAGE1_ADD34,
    PAGE1_ADD35,
    PAGE1_ADD36,
    PAGE1_ADD37,
    PAGE1_ADD38,
    PAGE1_ADD39,
    PAGE1_ADD3A,
    PAGE1_ADD3B,
    PAGE1_ADD3C,
    PAGE1_ADD3D,
    PAGE1_ADD3E,
    PAGE1_ADD3F,
    PAGE1_ADD40,
    PAGE1_ADD41,
    PAGE1_ADD42,
    PAGE1_ADD43,
    PAGE1_ADD44,
    PAGE1_ADD45,
    PAGE1_ADD46,
    PAGE1_ADD47,
    PAGE1_ADD48,
    PAGE1_ADD49,
    PAGE1_ADD4A,
    PAGE1_ADD4B,
    PAGE1_ADD4C,
    PAGE1_ADD4D,
    PAGE1_ADD4E,
    PAGE1_ADD4F,
    PAGE1_ADD50,
    PAGE1_ADD51,
    PAGE1_ADD52,
    PAGE1_ADD53,
    PAGE1_ADD54,
    PAGE1_ADD55,
    PAGE1_ADD56,
    PAGE1_ADD57,
    PAGE1_ADD58,
    PAGE1_ADD59,
    PAGE2_ADD0A,
    PAGE2_ADD0B,
    PAGE2_ADD0C,
    PAGE2_ADD0D,
    PAGE2_ADD0E,
    PAGE2_ADD0F,
    PAGE2_ADD10,
    PAGE2_ADD11,
    PAGE2_ADD12,
    PAGE2_ADD13,
    PAGE2_ADD14,
    PAGE2_ADD15,
    PAGE2_ADD16,
    PAGE2_ADD17,
    PAGE2_ADD18,
    PAGE2_ADD19,
    PAGE2_ADD1A,
    PAGE2_ADD1B,
    PAGE2_ADD1C,
    PAGE2_ADD1D,
    PAGE2_ADD1E,
    PAGE2_ADD1F,
    PAGE2_ADD20,
    PAGE2_ADD21,
    PAGE2_ADD22,
    PAGE2_ADD23,
    PAGE2_ADD24,
    PAGE2_ADD25,
    PAGE2_ADD26,
    PAGE2_ADD27,
    PAGE2_ADD28,
    PAGE2_ADD29,
    PAGE2_ADD2A,
    PAGE2_ADD2B,
    PAGE2_ADD2C,
    PAGE2_ADD2D,
    PAGE2_ADD2E,
    PAGE2_ADD2F,
    PAGE2_ADD30,
    PAGE2_ADD31,
    PAGE2_ADD32,
    PAGE2_ADD33,
    PAGE2_ADD34,
    PAGE2_ADD35,
    PAGE2_ADD36,
    PAGE2_ADD37,
    PAGE2_ADD38,
    PAGE2_ADD39,
    PAGE2_ADD3A,
    PAGE2_ADD3B,
    PAGE2_ADD3C,
    PAGE2_ADD3D,
    PAGE2_ADD3E,
    PAGE2_ADD3F,
    PAGE2_ADD40,
    PAGE2_ADD41,
    PAGE2_ADD42,
    PAGE2_ADD43,
    PAGE2_ADD44,
    PAGE2_ADD45,
    PAGE2_ADD46,
    PAGE2_ADD47,
    PAGE2_ADD48,
    PAGE2_ADD49,
    PAGE2_ADD4A,
    PAGE2_ADD4B,
    PAGE2_ADD4C,
    PAGE2_ADD4D,
    PAGE2_ADD4E,
    PAGE2_ADD4F,
    PAGE2_ADD50,
    PAGE2_ADD51,
    PAGE2_ADD52,
    PAGE2_ADD53,
    PAGE2_ADD54,
    PAGE2_ADD55,
    PAGE2_ADD56,
    PAGE2_ADD57,
    PAGE2_ADD58,
    PAGE2_ADD59,
    PAGE2_ADD5A,
    PAGE2_ADD5B,
    PAGE2_ADD5C,
    PAGE2_ADD5D,
    PAGE2_ADD5E,
    PAGE2_ADD5F,
    PAGE2_ADD60,
    PAGE2_ADD61,
    PAGE2_ADD62,
    PAGE2_ADD63,
    PAGE2_ADD64,
    PAGE3_ADD0A,
    PAGE3_ADD0B,
    PAGE3_ADD0C,
    PAGE3_ADD0D,
    PAGE3_ADD0E,
    PAGE3_ADD0F,
    PAGE3_ADD10,
    PAGE3_ADD11,
    PAGE3_ADD12,
    PAGE3_ADD13,
    PAGE3_ADD14,
    PAGE3_ADD15,
    PAGE3_ADD16,
    PAGE3_ADD17,
    PAGE3_ADD18,
    PAGE3_ADD19,
    PAGE3_ADD1A,
    PAGE3_ADD1B,
    PAGE3_ADD1C,
    PAGE3_ADD1D,
    PAGE3_ADD1E,
    PAGE3_ADD1F,
    PAGE3_ADD20,
    PAGE3_ADD21,
    PAGE3_ADD22,
    PAGE3_ADD23,
    PAGE3_ADD24,
    PAGE4_ADD0A,
    PAGE4_ADD0B,
    PAGE4_ADD0C,
    PAGE4_ADD0D,
    PAGE4_ADD0E,
    PAGE4_ADD0F,
    PAGE4_ADD10,
    PAGE4_ADD11,
    PAGE4_ADD12,
    PAGE4_ADD13,
    PAGE4_ADD14,
    PAGE4_ADD15,
    PAGE4_ADD16,
    PAGE4_ADD17,
    PAGE4_ADD18,
    PAGE4_ADD19,
    PAGE4_ADD1A,
    PAGE4_ADD1B,
    PAGE4_ADD1C,
    PAGE4_ADD1D,
    PAGE4_ADD1E,
    PAGE4_ADD1F,
    PAGE4_ADD20,
    PAGE4_ADD21,
    PAGE4_ADD22,
    PAGE4_ADD23,
    PAGE4_ADD24,
    PAGE4_ADD25,
    PAGE4_ADD26,
    PAGE4_ADD27,
    PAGE4_ADD28,
    PAGE4_ADD29,
    PAGE5_ADD0A,
    PAGE5_ADD0B,
    PAGE5_ADD0C,
    PAGE5_ADD0D,
    PAGE5_ADD0E,
    PAGE5_ADD0F,
    PAGE5_ADD10,
    PAGE5_ADD11,
    PAGE5_ADD12,
    PAGE5_ADD13,
    PAGE5_ADD14,
    PAGE5_ADD15,
    PAGE5_ADD16,
    PAGE5_ADD17,
    PAGE5_ADD18,
    PAGE5_ADD19,
    PAGE5_ADD1A,
    PAGE5_ADD1B,
    PAGE5_ADD1C,
    PAGE5_ADD1D,
    PAGE5_ADD1E,
    PAGE5_ADD1F,
    PAGE5_ADD20,
    PAGE5_ADD21,
    PAGE5_ADD22,
    PAGE5_ADD23,
    PAGE5_ADD24,
    PAGE5_ADD25,
    PAGE5_ADD26,
    PAGE5_ADD27,
    PAGE5_ADD28,
    PAGE5_ADD29,
    PAGE5_ADD2A,
    PAGE5_ADD2B,
    PAGE5_ADD2C,
    PAGE5_ADD2D,
    PAGE5_ADD2E,
    PAGE5_ADD2F,
    PAGE5_ADD30,
    PAGE5_ADD31,
    PAGE5_ADD32,
    PAGE5_ADD33,
    PAGE5_ADD34,
    PAGE5_ADD35,
    PAGE5_ADD36,
    PAGE5_ADD37,
    PAGE5_ADD38,
    PAGE5_ADD39,
    PAGE5_ADD3A,
    PAGE5_ADD3B,
    PAGE5_ADD3C,
    PAGE5_ADD3D,
    PAGE5_ADD3E,
    PAGE5_ADD3F,
    PAGE5_ADD40,
    PAGE5_ADD41,
    PAGE5_ADD42,
    PAGE5_ADD43,
    PAGE5_ADD44,
    PAGE5_ADD45,
    PAGE5_ADD46,
    PAGE5_ADD47,
    PAGE5_ADD48,
    PAGE5_ADD49,
    PAGE5_ADD4A,
    PAGE5_ADD4B,
    PAGE5_ADD4C,
    PAGE5_ADD4D,
    PAGE5_ADD4E,
    PAGE5_ADD4F,
    PAGE5_ADD50,
    PAGE5_ADD51,
    PAGE6_ADD0A,
    PAGE6_ADD0B,
    PAGE6_ADD0C,
    PAGE6_ADD0D,
    PAGE6_ADD0E,
    PAGE6_ADD0F,
    PAGE6_ADD10,
    PAGE6_ADD11,
    PAGE6_ADD12,
    PAGE6_ADD13,
    PAGE6_ADD14,
    PAGE6_ADD15,
    PAGE6_ADD16,
    PAGE6_ADD17,
    PAGE6_ADD18,
    PAGE6_ADD19,
    PAGE6_ADD1A,
    PAGE6_ADD1B,
    PAGE6_ADD1C,
    PAGE6_ADD1D,
    PAGE6_ADD1E,
    PAGE6_ADD1F,
    PAGE6_ADD20,
    PAGE6_ADD21,
    PAGE6_ADD22,
    PAGE6_ADD23,
    PAGE6_ADD24,
    PAGE6_ADD25,
    PAGE6_ADD26,
    PAGE6_ADD27,
    PAGE6_ADD28,
    PAGE6_ADD29,
    PAGE6_ADD2A,
    PAGE6_ADD2B,
    PAGE6_ADD2C,
    PAGE6_ADD2D,
    PAGE6_ADD2E,
    PAGE6_ADD2F,
    PAGE6_ADD30,
    PAGE6_ADD31,
    PAGE6_ADD32,
    PAGE6_ADD33,
    PAGE6_ADD34,
    PAGE6_ADD35,
    PAGE6_ADD36,
    PAGE6_ADD37,
    PAGE6_ADD38,
    PAGE6_ADD39,
    PAGE6_ADD3A,
    PAGE6_ADD3B,
    PAGE6_ADD3C,
    PAGE6_ADD3D,
    PAGE6_ADD3E,
    PAGE6_ADD3F,
    PAGE6_ADD40,
    PAGE6_ADD41,
    PAGE6_ADD42,
    PAGE6_ADD43,
    PAGE6_ADD44,
    PAGE6_ADD45,
    PAGE6_ADD46,
    PAGE6_ADD47,
    PAGE6_ADD48,
    PAGE6_ADD49,
    PAGE6_ADD4A,
    PAGE6_ADD4B,
    PAGE6_ADD4C,
    PAGE6_ADD4D,
    PAGE6_ADD4E,
    PAGE6_ADD4F,
    PAGE6_ADD50,
    PAGE6_ADD51,
    PAGE6_ADD52,
    PAGE6_ADD53,
    PAGE6_ADD54,
    PAGE6_ADD55,
    PAGE6_ADD56,
    PAGE6_ADD57,
    PAGE6_ADD58,
    PAGE6_ADD59,
    PAGE6_ADD5A,
    PAGE6_ADD5B,
    PAGE6_ADD5C,
    PAGE6_ADD5D,
    PAGE6_ADD5E,
    PAGE6_ADD5F,
    PAGE6_ADD60,
    PAGE6_ADD61,
    PAGE6_ADD62,
    PAGE6_ADD63,
    PAGE6_ADD64,
    PAGE6_ADD65,
    PAGE6_ADD66,
    PAGE6_ADD67,
    PAGE6_ADD68,
    PAGE6_ADD69,
    PAGE6_ADD6A,
    PAGE6_ADD6B,
    PAGE6_ADD6C,
    PAGE6_ADD6D,
    PAGE6_ADD6E,
    PAGE6_ADD6F,
    PAGE6_ADD70,
    PAGE6_ADD71,
    PAGE6_ADD72,
    PAGE6_ADD73,
    PAGE6_ADD74,
    PAGE6_ADD75,
    PAGE6_ADD76,
    PAGE6_ADD77,
    PAGE6_ADD78,
    PAGE8_ADD0A,
    PAGE8_ADD0B,
    PAGE8_ADD0C,
    PAGE8_ADD0D,
    PAGE8_ADD0E,
    PAGE8_ADD0F,
    PAGE8_ADD10,
    PAGE8_ADD11,
    PAGE8_ADD12,
    PAGE8_ADD13,
    PAGE8_ADD14,
    PAGE8_ADD15,
    PAGE8_ADD16,
    PAGE8_ADD17,
    PAGE8_ADD18,
    PAGE8_ADD19,
    PAGE8_ADD1A,
    PAGE8_ADD1B,
    PAGE8_ADD1C,
    PAGE8_ADD1D,
    PAGE8_ADD1E,
    PAGE8_ADD1F,
    PAGE8_ADD20,
    PAGE8_ADD21,
    PAGE8_ADD22,
    PAGE8_ADD23,
    PAGE8_ADD24,
    PAGE8_ADD25,
    PAGE8_ADD26,
    PAGE8_ADD27,
    PAGE8_ADD28,
    PAGE8_ADD29,
    PAGE8_ADD2A,
    PAGE8_ADD2B,
    PAGE8_ADD2C,
    PAGE8_ADD2D,
    PAGE8_ADD2E,
    PAGE8_ADD2F,
    PAGE8_ADD30,
    PAGE8_ADD31,
    PAGE8_ADD32,
    PAGE8_ADD33,
    PAGE8_ADD34,
    PAGE8_ADD35,
    PAGE8_ADD36,
    PAGE8_ADD37,
    PAGE8_ADD38,
    PAGE8_ADD39,
    PAGE8_ADD3A,
    PAGE8_ADD3B,
    PAGE8_ADD3C,
    PAGE8_ADD3D,
    PAGE8_ADD3E,
    PAGE8_ADD3F,
    PAGE8_ADD40,
    PAGE8_ADD41,
    PAGE8_ADD42,
    PAGE9_ADD0A,
    PAGE9_ADD0B,
    PAGE9_ADD0C,
    PAGE9_ADD0D,
    PAGE9_ADD0E,
    PAGE9_ADD0F,
    PAGE9_ADD10,
    PAGE9_ADD11,
    PAGE9_ADD12,
    PAGE9_ADD13,
    PAGE9_ADD14,
    PAGE9_ADD15,
    PAGE9_ADD16,
    PAGE9_ADD17,
    PAGE9_ADD18,
    PAGE9_ADD19,
    PAGE9_ADD1A,
    PAGE9_ADD1B,
    PAGE9_ADD1C,
    PAGE9_ADD1D,
    PAGE9_ADD1E,
    PAGE9_ADD1F,
    PAGE9_ADD20,
    PAGE9_ADD21,
    PAGE9_ADD22,
    PAGE9_ADD23,
    PAGE9_ADD24,
    PAGE9_ADD25,
    PAGE9_ADD26,
    PAGE9_ADD27,
    PAGE9_ADD28,
    PAGE9_ADD29,
    PAGE9_ADD2A,
    PAGE9_ADD2B,
    PAGE9_ADD2C,
    PAGE9_ADD2D,
    PAGE9_ADD2E,
    PAGE9_ADD2F,
    PAGE10_ADD00,
    PAGE10_ADD01,
    PAGE10_ADD02,
    PAGE10_ADD03,
    PAGE10_ADD04,
    PAGE10_ADD05,
    PAGE10_ADD06,
    PAGE10_ADD07,
    PAGE10_ADD08,
    PAGE10_ADD09,
    PAGE10_ADD0A,
    PAGE10_ADD0B,
    PAGE10_ADD0C,
    PAGE10_ADD0D,
    PAGE10_ADD0E,
    PAGE10_ADD0F,
    PAGE10_ADD10,
    PAGE10_ADD11,
    PAGE10_ADD12,
    PAGE10_ADD13,
    PAGE10_ADD14,
    PAGE10_ADD15,
    PAGE10_ADD16,
    PAGE10_ADD17,
    PAGE10_ADD18,
    PAGE10_ADD19,
    PAGE10_ADD1A,
    PAGE10_ADD1B,
    PAGE10_ADD1C,
    PAGE10_ADD1D,
    PAGE10_ADD1E,
    PAGE10_ADD1F,
    PAGE10_ADD20,
    PAGE10_ADD21,
    PAGE10_ADD22,
    PAGE10_ADD23,
    PAGE10_ADD24,
    PAGE10_ADD25,
    PAGE10_ADD26,
    PAGE10_ADD27,
    PAGE10_ADD28,
    PAGE10_ADD29,
    PAGE10_ADD2A,
    PAGE10_ADD2B,
    PAGE10_ADD2C,
    PAGE10_ADD2D,
    PAGE10_ADD2E,
    PAGE10_ADD2F,
    PAGE10_ADD30,
    PAGE10_ADD31,
    PAGE10_ADD32,
    PAGE10_ADD33,
    PAGE10_ADD34,
    PAGE10_ADD35,
    PAGE10_ADD36,
    PAGE10_ADD37,
    PAGE10_ADD38,
    PAGE10_ADD39,
    PAGE10_ADD3A,
    PAGE10_ADD3B,
    PAGE10_ADD3C,
    PAGE10_ADD3D,
    PAGE10_ADD3E,
    PAGE10_ADD3F,
    PAGE10_ADD40,
    PAGE10_ADD41,
    PAGE10_ADD42,
    PAGE10_ADD43,
    PAGE10_ADD44,
    PAGE10_ADD45,
    PAGE10_ADD46,
    PAGE10_ADD47,
    PAGE10_ADD48,
    PAGE10_ADD49,
    PAGE10_ADD4A,
    PAGE10_ADD4B,
    PAGE10_ADD4C,
    PAGE10_ADD4D,
    PAGE10_ADD4E,
    PAGE10_ADD4F,
    PAGE10_ADD50,
    PAGE10_ADD51,
    PAGE10_ADD52,
    PAGE10_ADD53,
    PAGE10_ADD54,
    PAGE10_ADD55,
    PAGE10_ADD56,
    PAGE10_ADD57,
    PAGE10_ADD58,
    PAGE10_ADD59,
    PAGE10_ADD5A,
    PAGE10_ADD5B,
    PAGE10_ADD5C,
    PAGE10_ADD5D,
    PAGE10_ADD5E,
    PAGE10_ADD5F,
    PAGE10_ADD60,
    PAGE10_ADD61,
    PAGE10_ADD62,
    PAGE10_ADD63,
    PAGE10_ADD64,
    PAGE10_ADD65,
    PAGE10_ADD66,
    PAGE10_ADD67,
    PAGE10_ADD68,
    PAGE10_ADD69,
    PAGE10_ADD6A,
    PAGE10_ADD6B,
    PAGE10_ADD6C,
    PAGE10_ADD6D,
    PAGE10_ADD6E,
    PAGE10_ADD6F,
    PAGE10_ADD70,
    PAGE10_ADD71,
    PAGE10_ADD72,
    PAGE11_ADD0A,
    PAGE11_ADD0B,
    PAGE11_ADD0C,
    PAGE11_ADD0D,
    PAGE11_ADD0E,
    PAGE11_ADD0F,
    PAGE11_ADD10,
    PAGE11_ADD11,
    PAGE11_ADD12,
    PAGE11_ADD13,
    PAGE11_ADD14,
    PAGE11_ADD15,
    PAGE11_ADD16,
    PAGE11_ADD17,
    PAGE11_ADD18,
    PAGE11_ADD19,
    PAGE11_ADD1A,
    PAGE11_ADD1B,
    PAGE11_ADD1C,
    PAGE11_ADD1D,
    PAGE11_ADD1E,
    PAGE11_ADD1F,
    PAGE11_ADD20,
    PAGE11_ADD21,
    PAGE11_ADD22,
    PAGE11_ADD23,
    PAGE11_ADD24,
    PAGE11_ADD25,
    PAGE11_ADD26,
    PAGE11_ADD27,
    PAGE11_ADD28,
    PAGE11_ADD29,
    PAGE11_ADD2A,
    PAGE11_ADD2B,
    PAGE11_ADD2C,
    PAGE11_ADD2D,
    PAGE11_ADD2E,
    PAGE11_ADD2F,
    PAGE11_ADD30,
    PAGE11_ADD31,
    PAGE11_ADD32,
    PAGE11_ADD33,
    PAGE11_ADD34,
    PAGE11_ADD35,
    PAGE11_ADD36,
    PAGE11_ADD37,
    PAGE11_ADD38,
    PAGE11_ADD39,
    PAGE11_ADD3A,
    PAGE11_ADD3B,
    PAGE11_ADD3C,
    PAGE11_ADD3D,
    PAGE11_ADD3E,
    PAGE11_ADD3F,
    PAGE11_ADD40,
    PAGE11_ADD41,
    PAGE11_ADD42,
    PAGE11_ADD43,
    PAGE11_ADD44,
    PAGE11_ADD45,
    PAGE11_ADD46,
    PAGE11_ADD47,
    PAGE11_ADD48,
    PAGE11_ADD49,
    PAGE11_ADD4A,
    PAGE11_ADD4B,
    PAGE12_ADD0A,
    PAGE12_ADD0B,
    PAGE12_ADD0C,
    PAGE12_ADD0D,
    PAGE12_ADD0E,
    PAGE12_ADD0F,
    PAGE12_ADD10,
    PAGE12_ADD11,
    PAGE12_ADD12,
    PAGE12_ADD13,
    PAGE12_ADD14,
    PAGE12_ADD15,
    PAGE12_ADD16,
    PAGE12_ADD17,
    PAGE12_ADD18,
    PAGE12_ADD19,
    PAGE12_ADD1A,
    PAGE12_ADD1B,
    PAGE12_ADD1C,
    PAGE13_ADD0A,
    PAGE13_ADD0B,
    PAGE13_ADD0C,
    PAGE13_ADD0D,
    PAGE13_ADD0E,
    PAGE13_ADD0F,
    PAGE13_ADD10,
    PAGE13_ADD11,
    PAGE13_ADD12,
    PAGE13_ADD13,
    PAGE13_ADD14,
    PAGE13_ADD15,
    PAGE13_ADD16,
    PAGE13_ADD17,
    PAGE13_ADD18,
    PAGE13_ADD19,
    PAGE13_ADD1A,
    PAGE13_ADD1B,
    PAGE13_ADD1C,
    PAGE13_ADD1D,
    PAGE13_ADD1E,
    PAGE13_ADD1F,
    PAGE13_ADD20,
    PAGE13_ADD21,
    PAGE13_ADD22,
    PAGE13_ADD23,
    PAGE13_ADD24,
    PAGE13_ADD25,
    PAGE13_ADD26,
    PAGE13_ADD27,
    PAGE13_ADD28,
    PAGE13_ADD29,
    PAGE13_ADD2A,
    PAGE13_ADD2B,
    PAGE13_ADD2C,
    PAGE13_ADD2D,
    PAGE13_ADD2E,
    PAGE13_ADD2F,
    PAGE13_ADD30,
    PAGE13_ADD31,
    PAGE13_ADD32,
    PAGE13_ADD33,
    PAGE13_ADD34,
    PAGE13_ADD35,
    PAGE13_ADD36,
    PAGE13_ADD37,
    PAGE13_ADD38,
    PAGE13_ADD39,
    PAGE13_ADD3A,
    PAGE13_ADD3B,
    PAGE13_ADD3C,
    PAGE13_ADD3D,
    PAGE13_ADD3E,
    PAGE13_ADD3F,
    PAGE13_ADD40,
    PAGE13_ADD41,
    PAGE13_ADD42,
    PAGE13_ADD43,
    PAGE13_ADD44,
    PAGE13_ADD45,
    PAGE13_ADD46,
    PAGE13_ADD47,
    PAGE13_ADD48,
    PAGE13_ADD49,
    PAGE13_ADD4A,
    PAGE13_ADD4B,
    PAGE13_ADD4C,
    PAGE13_ADD4D,
    PAGE13_ADD4E,
    PAGE13_ADD4F,
    PAGE13_ADD50,
    PAGE13_ADD51,
    PAGE13_ADD52,
    PAGE13_ADD53,
    PAGE13_ADD54,
    PAGE13_ADD55,
    PAGE13_ADD56,
    PAGE13_ADD57,
    PAGE13_ADD58,
    PAGE13_ADD59,
    PAGE13_ADD5A,
    PAGE13_ADD5B,
    PAGE13_ADD5C,
    PAGE13_ADD5D,
    PAGE13_ADD5E,
    PAGE13_ADD5F,
    PAGE13_ADD60,
    PAGE13_ADD61,
    PAGE13_ADD62,
    PAGE13_ADD63,
    PAGE13_ADD64,
    PAGE13_ADD65,
    PAGE13_ADD66,
    PAGE13_ADD67,
    PAGE13_ADD68,
    PAGE13_ADD69,
    PAGE13_ADD6A,
    REG_NUM
};

#define RFIC_REG_TABLE \
    [PAGEB_ADD00]  = {255, 0x00, 1}, \
    [PAGEB_ADD01]  = {255, 0x01, 1}, \
    [PAGEB_ADD02]  = {255, 0x02, 1}, \
    [PAGEB_ADD03]  = {255, 0x03, 1}, \
    [PAGEB_ADD04]  = {255, 0x04, 1}, \
    [PAGEB_ADD05]  = {255, 0x05, 1}, \
    [PAGEB_ADD06]  = {255, 0x06, 1}, \
    [PAGEB_ADD07]  = {255, 0x07, 1}, \
    [PAGEB_ADD08]  = {255, 0x08, 1}, \
    [PAGEB_ADD09]  = {255, 0x09, 1}, \
    [PAGE0_ADD0A]  = {  0, 0x0A, 1}, \
    [PAGE0_ADD0B]  = {  0, 0x0B, 1}, \
    [PAGE0_ADD0C]  = {  0, 0x0C, 1}, \
    [PAGE0_ADD0D]  = {  0, 0x0D, 1}, \
    [PAGE0_ADD0E]  = {  0, 0x0E, 1}, \
    [PAGE0_ADD0F]  = {  0, 0x0F, 1}, \
    [PAGE0_ADD10]  = {  0, 0x10, 1}, \
    [PAGE0_ADD11]  = {  0, 0x11, 1}, \
    [PAGE0_ADD12]  = {  0, 0x12, 1}, \
    [PAGE0_ADD13]  = {  0, 0x13, 1}, \
    [PAGE0_ADD14]  = {  0, 0x14, 1}, \
    [PAGE0_ADD15]  = {  0, 0x15, 1}, \
    [PAGE0_ADD16]  = {  0, 0x16, 1}, \
    [PAGE0_ADD17]  = {  0, 0x17, 1}, \
    [PAGE0_ADD18]  = {  0, 0x18, 1}, \
    [PAGE0_ADD19]  = {  0, 0x19, 1}, \
    [PAGE0_ADD1A]  = {  0, 0x1A, 2}, \
    [PAGE0_ADD1B]  = {  0, 0x1B, 2}, \
    [PAGE0_ADD1C]  = {  0, 0x1C, 2}, \
    [PAGE0_ADD1D]  = {  0, 0x1D, 2}, \
    [PAGE0_ADD1E]  = {  0, 0x1E, 1}, \
    [PAGE0_ADD1F]  = {  0, 0x1F, 2}, \
    [PAGE0_ADD20]  = {  0, 0x20, 2}, \
    [PAGE0_ADD21]  = {  0, 0x21, 2}, \
    [PAGE0_ADD22]  = {  0, 0x22, 2}, \
    [PAGE0_ADD23]  = {  0, 0x23, 2}, \
    [PAGE0_ADD24]  = {  0, 0x24, 2}, \
    [PAGE0_ADD25]  = {  0, 0x25, 2}, \
    [PAGE0_ADD26]  = {  0, 0x26, 2}, \
    [PAGE0_ADD27]  = {  0, 0x27, 2}, \
    [PAGE0_ADD28]  = {  0, 0x28, 2}, \
    [PAGE0_ADD29]  = {  0, 0x29, 2}, \
    [PAGE0_ADD2A]  = {  0, 0x2A, 2}, \
    [PAGE0_ADD2B]  = {  0, 0x2B, 2}, \
    [PAGE0_ADD2C]  = {  0, 0x2C, 2}, \
    [PAGE0_ADD2D]  = {  0, 0x2D, 2}, \
    [PAGE0_ADD2E]  = {  0, 0x2E, 2}, \
    [PAGE0_ADD2F]  = {  0, 0x2F, 2}, \
    [PAGE0_ADD30]  = {  0, 0x30, 2}, \
    [PAGE0_ADD31]  = {  0, 0x31, 2}, \
    [PAGE0_ADD32]  = {  0, 0x32, 2}, \
    [PAGE0_ADD33]  = {  0, 0x33, 1}, \
    [PAGE0_ADD34]  = {  0, 0x34, 1}, \
    [PAGE0_ADD35]  = {  0, 0x35, 1}, \
    [PAGE0_ADD36]  = {  0, 0x36, 1}, \
    [PAGE0_ADD37]  = {  0, 0x37, 1}, \
    [PAGE0_ADD38]  = {  0, 0x38, 2}, \
    [PAGE0_ADD39]  = {  0, 0x39, 2}, \
    [PAGE0_ADD3A]  = {  0, 0x3A, 2}, \
    [PAGE0_ADD3B]  = {  0, 0x3B, 2}, \
    [PAGE0_ADD3C]  = {  0, 0x3C, 1}, \
    [PAGE0_ADD3D]  = {  0, 0x3D, 1}, \
    [PAGE0_ADD3E]  = {  0, 0x3E, 2}, \
    [PAGE0_ADD3F]  = {  0, 0x3F, 2}, \
    [PAGE0_ADD40]  = {  0, 0x40, 1}, \
    [PAGE0_ADD41]  = {  0, 0x41, 1}, \
    [PAGE0_ADD42]  = {  0, 0x42, 2}, \
    [PAGE0_ADD43]  = {  0, 0x43, 2}, \
    [PAGE0_ADD44]  = {  0, 0x44, 2}, \
    [PAGE0_ADD45]  = {  0, 0x45, 2}, \
    [PAGE0_ADD46]  = {  0, 0x46, 2}, \
    [PAGE0_ADD47]  = {  0, 0x47, 2}, \
    [PAGE0_ADD48]  = {  0, 0x48, 2}, \
    [PAGE0_ADD49]  = {  0, 0x49, 2}, \
    [PAGE0_ADD4A]  = {  0, 0x4A, 2}, \
    [PAGE0_ADD4B]  = {  0, 0x4B, 2}, \
    [PAGE0_ADD4C]  = {  0, 0x4C, 2}, \
    [PAGE0_ADD4D]  = {  0, 0x4D, 2}, \
    [PAGE0_ADD4E]  = {  0, 0x4E, 2}, \
    [PAGE0_ADD4F]  = {  0, 0x4F, 2}, \
    [PAGE0_ADD50]  = {  0, 0x50, 2}, \
    [PAGE0_ADD51]  = {  0, 0x51, 2}, \
    [PAGE0_ADD52]  = {  0, 0x52, 2}, \
    [PAGE0_ADD53]  = {  0, 0x53, 2}, \
    [PAGE0_ADD54]  = {  0, 0x54, 2}, \
    [PAGE0_ADD55]  = {  0, 0x55, 2}, \
    [PAGE0_ADD56]  = {  0, 0x56, 2}, \
    [PAGE0_ADD57]  = {  0, 0x57, 2}, \
    [PAGE0_ADD58]  = {  0, 0x58, 2}, \
    [PAGE0_ADD59]  = {  0, 0x59, 2}, \
    [PAGE0_ADD5A]  = {  0, 0x5A, 2}, \
    [PAGE0_ADD5B]  = {  0, 0x5B, 2}, \
    [PAGE0_ADD5C]  = {  0, 0x5C, 2}, \
    [PAGE0_ADD5D]  = {  0, 0x5D, 2}, \
    [PAGE0_ADD5E]  = {  0, 0x5E, 2}, \
    [PAGE0_ADD5F]  = {  0, 0x5F, 2}, \
    [PAGE0_ADD60]  = {  0, 0x60, 2}, \
    [PAGE0_ADD61]  = {  0, 0x61, 2}, \
    [PAGE0_ADD62]  = {  0, 0x62, 2}, \
    [PAGE0_ADD63]  = {  0, 0x63, 2}, \
    [PAGE0_ADD64]  = {  0, 0x64, 2}, \
    [PAGE0_ADD65]  = {  0, 0x65, 2}, \
    [PAGE0_ADD66]  = {  0, 0x66, 2}, \
    [PAGE0_ADD67]  = {  0, 0x67, 2}, \
    [PAGE0_ADD68]  = {  0, 0x68, 2}, \
    [PAGE0_ADD69]  = {  0, 0x69, 2}, \
    [PAGE0_ADD6A]  = {  0, 0x6A, 2}, \
    [PAGE0_ADD6B]  = {  0, 0x6B, 2}, \
    [PAGE0_ADD6C]  = {  0, 0x6C, 2}, \
    [PAGE0_ADD6D]  = {  0, 0x6D, 2}, \
    [PAGE0_ADD6E]  = {  0, 0x6E, 2}, \
    [PAGE0_ADD6F]  = {  0, 0x6F, 2}, \
    [PAGE0_ADD70]  = {  0, 0x70, 2}, \
    [PAGE0_ADD71]  = {  0, 0x71, 2}, \
    [PAGE0_ADD72]  = {  0, 0x72, 2}, \
    [PAGE0_ADD73]  = {  0, 0x73, 2}, \
    [PAGE0_ADD74]  = {  0, 0x74, 2}, \
    [PAGE0_ADD75]  = {  0, 0x75, 2}, \
    [PAGE0_ADD76]  = {  0, 0x76, 2}, \
    [PAGE0_ADD77]  = {  0, 0x77, 2}, \
    [PAGE0_ADD78]  = {  0, 0x78, 2}, \
    [PAGE1_ADD0A]  = {  1, 0x0A, 1}, \
    [PAGE1_ADD0B]  = {  1, 0x0B, 1}, \
    [PAGE1_ADD0C]  = {  1, 0x0C, 1}, \
    [PAGE1_ADD0D]  = {  1, 0x0D, 1}, \
    [PAGE1_ADD0E]  = {  1, 0x0E, 1}, \
    [PAGE1_ADD0F]  = {  1, 0x0F, 1}, \
    [PAGE1_ADD10]  = {  1, 0x10, 1}, \
    [PAGE1_ADD11]  = {  1, 0x11, 1}, \
    [PAGE1_ADD12]  = {  1, 0x12, 2}, \
    [PAGE1_ADD13]  = {  1, 0x13, 2}, \
    [PAGE1_ADD14]  = {  1, 0x14, 1}, \
    [PAGE1_ADD15]  = {  1, 0x15, 4}, \
    [PAGE1_ADD16]  = {  1, 0x16, 4}, \
    [PAGE1_ADD17]  = {  1, 0x17, 4}, \
    [PAGE1_ADD18]  = {  1, 0x18, 4}, \
    [PAGE1_ADD19]  = {  1, 0x19, 4}, \
    [PAGE1_ADD1A]  = {  1, 0x1A, 4}, \
    [PAGE1_ADD1B]  = {  1, 0x1B, 4}, \
    [PAGE1_ADD1C]  = {  1, 0x1C, 4}, \
    [PAGE1_ADD1D]  = {  1, 0x1D, 1}, \
    [PAGE1_ADD1E]  = {  1, 0x1E, 1}, \
    [PAGE1_ADD1F]  = {  1, 0x1F, 1}, \
    [PAGE1_ADD20]  = {  1, 0x20, 1}, \
    [PAGE1_ADD21]  = {  1, 0x21, 2}, \
    [PAGE1_ADD22]  = {  1, 0x22, 2}, \
    [PAGE1_ADD23]  = {  1, 0x23, 2}, \
    [PAGE1_ADD24]  = {  1, 0x24, 2}, \
    [PAGE1_ADD25]  = {  1, 0x25, 2}, \
    [PAGE1_ADD26]  = {  1, 0x26, 2}, \
    [PAGE1_ADD27]  = {  1, 0x27, 2}, \
    [PAGE1_ADD28]  = {  1, 0x28, 2}, \
    [PAGE1_ADD29]  = {  1, 0x29, 1}, \
    [PAGE1_ADD2A]  = {  1, 0x2A, 1}, \
    [PAGE1_ADD2B]  = {  1, 0x2B, 1}, \
    [PAGE1_ADD2C]  = {  1, 0x2C, 2}, \
    [PAGE1_ADD2D]  = {  1, 0x2D, 2}, \
    [PAGE1_ADD2E]  = {  1, 0x2E, 2}, \
    [PAGE1_ADD2F]  = {  1, 0x2F, 2}, \
    [PAGE1_ADD30]  = {  1, 0x30, 2}, \
    [PAGE1_ADD31]  = {  1, 0x31, 2}, \
    [PAGE1_ADD32]  = {  1, 0x32, 2}, \
    [PAGE1_ADD33]  = {  1, 0x33, 2}, \
    [PAGE1_ADD34]  = {  1, 0x34, 2}, \
    [PAGE1_ADD35]  = {  1, 0x35, 2}, \
    [PAGE1_ADD36]  = {  1, 0x36, 2}, \
    [PAGE1_ADD37]  = {  1, 0x37, 2}, \
    [PAGE1_ADD38]  = {  1, 0x38, 2}, \
    [PAGE1_ADD39]  = {  1, 0x39, 2}, \
    [PAGE1_ADD3A]  = {  1, 0x3A, 2}, \
    [PAGE1_ADD3B]  = {  1, 0x3B, 2}, \
    [PAGE1_ADD3C]  = {  1, 0x3C, 1}, \
    [PAGE1_ADD3D]  = {  1, 0x3D, 1}, \
    [PAGE1_ADD3E]  = {  1, 0x3E, 2}, \
    [PAGE1_ADD3F]  = {  1, 0x3F, 2}, \
    [PAGE1_ADD40]  = {  1, 0x40, 2}, \
    [PAGE1_ADD41]  = {  1, 0x41, 2}, \
    [PAGE1_ADD42]  = {  1, 0x42, 2}, \
    [PAGE1_ADD43]  = {  1, 0x43, 1}, \
    [PAGE1_ADD44]  = {  1, 0x44, 1}, \
    [PAGE1_ADD45]  = {  1, 0x45, 1}, \
    [PAGE1_ADD46]  = {  1, 0x46, 1}, \
    [PAGE1_ADD47]  = {  1, 0x47, 1}, \
    [PAGE1_ADD48]  = {  1, 0x48, 1}, \
    [PAGE1_ADD49]  = {  1, 0x49, 1}, \
    [PAGE1_ADD4A]  = {  1, 0x4A, 2}, \
    [PAGE1_ADD4B]  = {  1, 0x4B, 2}, \
    [PAGE1_ADD4C]  = {  1, 0x4C, 4}, \
    [PAGE1_ADD4D]  = {  1, 0x4D, 4}, \
    [PAGE1_ADD4E]  = {  1, 0x4E, 4}, \
    [PAGE1_ADD4F]  = {  1, 0x4F, 4}, \
    [PAGE1_ADD50]  = {  1, 0x50, 4}, \
    [PAGE1_ADD51]  = {  1, 0x51, 4}, \
    [PAGE1_ADD52]  = {  1, 0x52, 4}, \
    [PAGE1_ADD53]  = {  1, 0x53, 4}, \
    [PAGE1_ADD54]  = {  1, 0x54, 1}, \
    [PAGE1_ADD55]  = {  1, 0x55, 1}, \
    [PAGE1_ADD56]  = {  1, 0x56, 2}, \
    [PAGE1_ADD57]  = {  1, 0x57, 2}, \
    [PAGE1_ADD58]  = {  1, 0x58, 2}, \
    [PAGE1_ADD59]  = {  1, 0x59, 2}, \
    [PAGE2_ADD0A]  = {  2, 0x0A, 1}, \
    [PAGE2_ADD0B]  = {  2, 0x0B, 1}, \
    [PAGE2_ADD0C]  = {  2, 0x0C, 1}, \
    [PAGE2_ADD0D]  = {  2, 0x0D, 1}, \
    [PAGE2_ADD0E]  = {  2, 0x0E, 1}, \
    [PAGE2_ADD0F]  = {  2, 0x0F, 1}, \
    [PAGE2_ADD10]  = {  2, 0x10, 2}, \
    [PAGE2_ADD11]  = {  2, 0x11, 2}, \
    [PAGE2_ADD12]  = {  2, 0x12, 1}, \
    [PAGE2_ADD13]  = {  2, 0x13, 1}, \
    [PAGE2_ADD14]  = {  2, 0x14, 1}, \
    [PAGE2_ADD15]  = {  2, 0x15, 1}, \
    [PAGE2_ADD16]  = {  2, 0x16, 1}, \
    [PAGE2_ADD17]  = {  2, 0x17, 1}, \
    [PAGE2_ADD18]  = {  2, 0x18, 1}, \
    [PAGE2_ADD19]  = {  2, 0x19, 1}, \
    [PAGE2_ADD1A]  = {  2, 0x1A, 1}, \
    [PAGE2_ADD1B]  = {  2, 0x1B, 1}, \
    [PAGE2_ADD1C]  = {  2, 0x1C, 1}, \
    [PAGE2_ADD1D]  = {  2, 0x1D, 1}, \
    [PAGE2_ADD1E]  = {  2, 0x1E, 1}, \
    [PAGE2_ADD1F]  = {  2, 0x1F, 1}, \
    [PAGE2_ADD20]  = {  2, 0x20, 1}, \
    [PAGE2_ADD21]  = {  2, 0x21, 1}, \
    [PAGE2_ADD22]  = {  2, 0x22, 1}, \
    [PAGE2_ADD23]  = {  2, 0x23, 1}, \
    [PAGE2_ADD24]  = {  2, 0x24, 1}, \
    [PAGE2_ADD25]  = {  2, 0x25, 1}, \
    [PAGE2_ADD26]  = {  2, 0x26, 1}, \
    [PAGE2_ADD27]  = {  2, 0x27, 1}, \
    [PAGE2_ADD28]  = {  2, 0x28, 1}, \
    [PAGE2_ADD29]  = {  2, 0x29, 1}, \
    [PAGE2_ADD2A]  = {  2, 0x2A, 1}, \
    [PAGE2_ADD2B]  = {  2, 0x2B, 1}, \
    [PAGE2_ADD2C]  = {  2, 0x2C, 1}, \
    [PAGE2_ADD2D]  = {  2, 0x2D, 1}, \
    [PAGE2_ADD2E]  = {  2, 0x2E, 1}, \
    [PAGE2_ADD2F]  = {  2, 0x2F, 1}, \
    [PAGE2_ADD30]  = {  2, 0x30, 1}, \
    [PAGE2_ADD31]  = {  2, 0x31, 1}, \
    [PAGE2_ADD32]  = {  2, 0x32, 2}, \
    [PAGE2_ADD33]  = {  2, 0x33, 2}, \
    [PAGE2_ADD34]  = {  2, 0x34, 2}, \
    [PAGE2_ADD35]  = {  2, 0x35, 2}, \
    [PAGE2_ADD36]  = {  2, 0x36, 2}, \
    [PAGE2_ADD37]  = {  2, 0x37, 2}, \
    [PAGE2_ADD38]  = {  2, 0x38, 2}, \
    [PAGE2_ADD39]  = {  2, 0x39, 2}, \
    [PAGE2_ADD3A]  = {  2, 0x3A, 2}, \
    [PAGE2_ADD3B]  = {  2, 0x3B, 2}, \
    [PAGE2_ADD3C]  = {  2, 0x3C, 2}, \
    [PAGE2_ADD3D]  = {  2, 0x3D, 2}, \
    [PAGE2_ADD3E]  = {  2, 0x3E, 2}, \
    [PAGE2_ADD3F]  = {  2, 0x3F, 2}, \
    [PAGE2_ADD40]  = {  2, 0x40, 2}, \
    [PAGE2_ADD41]  = {  2, 0x41, 2}, \
    [PAGE2_ADD42]  = {  2, 0x42, 2}, \
    [PAGE2_ADD43]  = {  2, 0x43, 2}, \
    [PAGE2_ADD44]  = {  2, 0x44, 2}, \
    [PAGE2_ADD45]  = {  2, 0x45, 2}, \
    [PAGE2_ADD46]  = {  2, 0x46, 2}, \
    [PAGE2_ADD47]  = {  2, 0x47, 2}, \
    [PAGE2_ADD48]  = {  2, 0x48, 2}, \
    [PAGE2_ADD49]  = {  2, 0x49, 2}, \
    [PAGE2_ADD4A]  = {  2, 0x4A, 2}, \
    [PAGE2_ADD4B]  = {  2, 0x4B, 2}, \
    [PAGE2_ADD4C]  = {  2, 0x4C, 2}, \
    [PAGE2_ADD4D]  = {  2, 0x4D, 2}, \
    [PAGE2_ADD4E]  = {  2, 0x4E, 2}, \
    [PAGE2_ADD4F]  = {  2, 0x4F, 2}, \
    [PAGE2_ADD50]  = {  2, 0x50, 2}, \
    [PAGE2_ADD51]  = {  2, 0x51, 2}, \
    [PAGE2_ADD52]  = {  2, 0x52, 2}, \
    [PAGE2_ADD53]  = {  2, 0x53, 2}, \
    [PAGE2_ADD54]  = {  2, 0x54, 2}, \
    [PAGE2_ADD55]  = {  2, 0x55, 2}, \
    [PAGE2_ADD56]  = {  2, 0x56, 2}, \
    [PAGE2_ADD57]  = {  2, 0x57, 2}, \
    [PAGE2_ADD58]  = {  2, 0x58, 2}, \
    [PAGE2_ADD59]  = {  2, 0x59, 2}, \
    [PAGE2_ADD5A]  = {  2, 0x5A, 2}, \
    [PAGE2_ADD5B]  = {  2, 0x5B, 2}, \
    [PAGE2_ADD5C]  = {  2, 0x5C, 2}, \
    [PAGE2_ADD5D]  = {  2, 0x5D, 2}, \
    [PAGE2_ADD5E]  = {  2, 0x5E, 2}, \
    [PAGE2_ADD5F]  = {  2, 0x5F, 2}, \
    [PAGE2_ADD60]  = {  2, 0x60, 2}, \
    [PAGE2_ADD61]  = {  2, 0x61, 2}, \
    [PAGE2_ADD62]  = {  2, 0x62, 2}, \
    [PAGE2_ADD63]  = {  2, 0x63, 2}, \
    [PAGE2_ADD64]  = {  2, 0x64, 2}, \
    [PAGE3_ADD0A]  = {  3, 0x0A, 1}, \
    [PAGE3_ADD0B]  = {  3, 0x0B, 1}, \
    [PAGE3_ADD0C]  = {  3, 0x0C, 1}, \
    [PAGE3_ADD0D]  = {  3, 0x0D, 1}, \
    [PAGE3_ADD0E]  = {  3, 0x0E, 1}, \
    [PAGE3_ADD0F]  = {  3, 0x0F, 1}, \
    [PAGE3_ADD10]  = {  3, 0x10, 1}, \
    [PAGE3_ADD11]  = {  3, 0x11, 1}, \
    [PAGE3_ADD12]  = {  3, 0x12, 3}, \
    [PAGE3_ADD13]  = {  3, 0x13, 3}, \
    [PAGE3_ADD14]  = {  3, 0x14, 3}, \
    [PAGE3_ADD15]  = {  3, 0x15, 3}, \
    [PAGE3_ADD16]  = {  3, 0x16, 3}, \
    [PAGE3_ADD17]  = {  3, 0x17, 3}, \
    [PAGE3_ADD18]  = {  3, 0x18, 3}, \
    [PAGE3_ADD19]  = {  3, 0x19, 3}, \
    [PAGE3_ADD1A]  = {  3, 0x1A, 3}, \
    [PAGE3_ADD1B]  = {  3, 0x1B, 3}, \
    [PAGE3_ADD1C]  = {  3, 0x1C, 3}, \
    [PAGE3_ADD1D]  = {  3, 0x1D, 3}, \
    [PAGE3_ADD1E]  = {  3, 0x1E, 3}, \
    [PAGE3_ADD1F]  = {  3, 0x1F, 3}, \
    [PAGE3_ADD20]  = {  3, 0x20, 3}, \
    [PAGE3_ADD21]  = {  3, 0x21, 3}, \
    [PAGE3_ADD22]  = {  3, 0x22, 3}, \
    [PAGE3_ADD23]  = {  3, 0x23, 3}, \
    [PAGE3_ADD24]  = {  3, 0x24, 3}, \
    [PAGE4_ADD0A]  = {  4, 0x0A, 1}, \
    [PAGE4_ADD0B]  = {  4, 0x0B, 1}, \
    [PAGE4_ADD0C]  = {  4, 0x0C, 1}, \
    [PAGE4_ADD0D]  = {  4, 0x0D, 1}, \
    [PAGE4_ADD0E]  = {  4, 0x0E, 1}, \
    [PAGE4_ADD0F]  = {  4, 0x0F, 1}, \
    [PAGE4_ADD10]  = {  4, 0x10, 1}, \
    [PAGE4_ADD11]  = {  4, 0x11, 1}, \
    [PAGE4_ADD12]  = {  4, 0x12, 1}, \
    [PAGE4_ADD13]  = {  4, 0x13, 1}, \
    [PAGE4_ADD14]  = {  4, 0x14, 1}, \
    [PAGE4_ADD15]  = {  4, 0x15, 1}, \
    [PAGE4_ADD16]  = {  4, 0x16, 1}, \
    [PAGE4_ADD17]  = {  4, 0x17, 1}, \
    [PAGE4_ADD18]  = {  4, 0x18, 1}, \
    [PAGE4_ADD19]  = {  4, 0x19, 1}, \
    [PAGE4_ADD1A]  = {  4, 0x1A, 1}, \
    [PAGE4_ADD1B]  = {  4, 0x1B, 1}, \
    [PAGE4_ADD1C]  = {  4, 0x1C, 1}, \
    [PAGE4_ADD1D]  = {  4, 0x1D, 1}, \
    [PAGE4_ADD1E]  = {  4, 0x1E, 1}, \
    [PAGE4_ADD1F]  = {  4, 0x1F, 1}, \
    [PAGE4_ADD20]  = {  4, 0x20, 1}, \
    [PAGE4_ADD21]  = {  4, 0x21, 1}, \
    [PAGE4_ADD22]  = {  4, 0x22, 1}, \
    [PAGE4_ADD23]  = {  4, 0x23, 1}, \
    [PAGE4_ADD24]  = {  4, 0x24, 1}, \
    [PAGE4_ADD25]  = {  4, 0x25, 1}, \
    [PAGE4_ADD26]  = {  4, 0x26, 1}, \
    [PAGE4_ADD27]  = {  4, 0x27, 1}, \
    [PAGE4_ADD28]  = {  4, 0x28, 2}, \
    [PAGE4_ADD29]  = {  4, 0x29, 2}, \
    [PAGE5_ADD0A]  = {  5, 0x0A, 2}, \
    [PAGE5_ADD0B]  = {  5, 0x0B, 2}, \
    [PAGE5_ADD0C]  = {  5, 0x0C, 2}, \
    [PAGE5_ADD0D]  = {  5, 0x0D, 2}, \
    [PAGE5_ADD0E]  = {  5, 0x0E, 1}, \
    [PAGE5_ADD0F]  = {  5, 0x0F, 1}, \
    [PAGE5_ADD10]  = {  5, 0x10, 1}, \
    [PAGE5_ADD11]  = {  5, 0x11, 2}, \
    [PAGE5_ADD12]  = {  5, 0x12, 2}, \
    [PAGE5_ADD13]  = {  5, 0x13, 2}, \
    [PAGE5_ADD14]  = {  5, 0x14, 2}, \
    [PAGE5_ADD15]  = {  5, 0x15, 1}, \
    [PAGE5_ADD16]  = {  5, 0x16, 2}, \
    [PAGE5_ADD17]  = {  5, 0x17, 2}, \
    [PAGE5_ADD18]  = {  5, 0x18, 1}, \
    [PAGE5_ADD19]  = {  5, 0x19, 1}, \
    [PAGE5_ADD1A]  = {  5, 0x1A, 1}, \
    [PAGE5_ADD1B]  = {  5, 0x1B, 2}, \
    [PAGE5_ADD1C]  = {  5, 0x1C, 2}, \
    [PAGE5_ADD1D]  = {  5, 0x1D, 2}, \
    [PAGE5_ADD1E]  = {  5, 0x1E, 2}, \
    [PAGE5_ADD1F]  = {  5, 0x1F, 2}, \
    [PAGE5_ADD20]  = {  5, 0x20, 2}, \
    [PAGE5_ADD21]  = {  5, 0x21, 2}, \
    [PAGE5_ADD22]  = {  5, 0x22, 2}, \
    [PAGE5_ADD23]  = {  5, 0x23, 1}, \
    [PAGE5_ADD24]  = {  5, 0x24, 2}, \
    [PAGE5_ADD25]  = {  5, 0x25, 2}, \
    [PAGE5_ADD26]  = {  5, 0x26, 2}, \
    [PAGE5_ADD27]  = {  5, 0x27, 2}, \
    [PAGE5_ADD28]  = {  5, 0x28, 1}, \
    [PAGE5_ADD29]  = {  5, 0x29, 1}, \
    [PAGE5_ADD2A]  = {  5, 0x2A, 2}, \
    [PAGE5_ADD2B]  = {  5, 0x2B, 2}, \
    [PAGE5_ADD2C]  = {  5, 0x2C, 2}, \
    [PAGE5_ADD2D]  = {  5, 0x2D, 2}, \
    [PAGE5_ADD2E]  = {  5, 0x2E, 1}, \
    [PAGE5_ADD2F]  = {  5, 0x2F, 2}, \
    [PAGE5_ADD30]  = {  5, 0x30, 2}, \
    [PAGE5_ADD31]  = {  5, 0x31, 2}, \
    [PAGE5_ADD32]  = {  5, 0x32, 2}, \
    [PAGE5_ADD33]  = {  5, 0x33, 1}, \
    [PAGE5_ADD34]  = {  5, 0x34, 1}, \
    [PAGE5_ADD35]  = {  5, 0x35, 1}, \
    [PAGE5_ADD36]  = {  5, 0x36, 1}, \
    [PAGE5_ADD37]  = {  5, 0x37, 1}, \
    [PAGE5_ADD38]  = {  5, 0x38, 2}, \
    [PAGE5_ADD39]  = {  5, 0x39, 2}, \
    [PAGE5_ADD3A]  = {  5, 0x3A, 1}, \
    [PAGE5_ADD3B]  = {  5, 0x3B, 1}, \
    [PAGE5_ADD3C]  = {  5, 0x3C, 1}, \
    [PAGE5_ADD3D]  = {  5, 0x3D, 1}, \
    [PAGE5_ADD3E]  = {  5, 0x3E, 1}, \
    [PAGE5_ADD3F]  = {  5, 0x3F, 1}, \
    [PAGE5_ADD40]  = {  5, 0x40, 1}, \
    [PAGE5_ADD41]  = {  5, 0x41, 1}, \
    [PAGE5_ADD42]  = {  5, 0x42, 2}, \
    [PAGE5_ADD43]  = {  5, 0x43, 2}, \
    [PAGE5_ADD44]  = {  5, 0x44, 2}, \
    [PAGE5_ADD45]  = {  5, 0x45, 2}, \
    [PAGE5_ADD46]  = {  5, 0x46, 2}, \
    [PAGE5_ADD47]  = {  5, 0x47, 2}, \
    [PAGE5_ADD48]  = {  5, 0x48, 2}, \
    [PAGE5_ADD49]  = {  5, 0x49, 2}, \
    [PAGE5_ADD4A]  = {  5, 0x4A, 2}, \
    [PAGE5_ADD4B]  = {  5, 0x4B, 2}, \
    [PAGE5_ADD4C]  = {  5, 0x4C, 2}, \
    [PAGE5_ADD4D]  = {  5, 0x4D, 2}, \
    [PAGE5_ADD4E]  = {  5, 0x4E, 2}, \
    [PAGE5_ADD4F]  = {  5, 0x4F, 2}, \
    [PAGE5_ADD50]  = {  5, 0x50, 2}, \
    [PAGE5_ADD51]  = {  5, 0x51, 2}, \
    [PAGE6_ADD0A]  = {  6, 0x0A, 1}, \
    [PAGE6_ADD0B]  = {  6, 0x0B, 1}, \
    [PAGE6_ADD0C]  = {  6, 0x0C, 1}, \
    [PAGE6_ADD0D]  = {  6, 0x0D, 1}, \
    [PAGE6_ADD0E]  = {  6, 0x0E, 1}, \
    [PAGE6_ADD0F]  = {  6, 0x0F, 1}, \
    [PAGE6_ADD10]  = {  6, 0x10, 1}, \
    [PAGE6_ADD11]  = {  6, 0x11, 1}, \
    [PAGE6_ADD12]  = {  6, 0x12, 1}, \
    [PAGE6_ADD13]  = {  6, 0x13, 1}, \
    [PAGE6_ADD14]  = {  6, 0x14, 1}, \
    [PAGE6_ADD15]  = {  6, 0x15, 1}, \
    [PAGE6_ADD16]  = {  6, 0x16, 1}, \
    [PAGE6_ADD17]  = {  6, 0x17, 1}, \
    [PAGE6_ADD18]  = {  6, 0x18, 1}, \
    [PAGE6_ADD19]  = {  6, 0x19, 1}, \
    [PAGE6_ADD1A]  = {  6, 0x1A, 2}, \
    [PAGE6_ADD1B]  = {  6, 0x1B, 2}, \
    [PAGE6_ADD1C]  = {  6, 0x1C, 2}, \
    [PAGE6_ADD1D]  = {  6, 0x1D, 2}, \
    [PAGE6_ADD1E]  = {  6, 0x1E, 2}, \
    [PAGE6_ADD1F]  = {  6, 0x1F, 2}, \
    [PAGE6_ADD20]  = {  6, 0x20, 2}, \
    [PAGE6_ADD21]  = {  6, 0x21, 2}, \
    [PAGE6_ADD22]  = {  6, 0x22, 2}, \
    [PAGE6_ADD23]  = {  6, 0x23, 2}, \
    [PAGE6_ADD24]  = {  6, 0x24, 2}, \
    [PAGE6_ADD25]  = {  6, 0x25, 2}, \
    [PAGE6_ADD26]  = {  6, 0x26, 2}, \
    [PAGE6_ADD27]  = {  6, 0x27, 2}, \
    [PAGE6_ADD28]  = {  6, 0x28, 2}, \
    [PAGE6_ADD29]  = {  6, 0x29, 2}, \
    [PAGE6_ADD2A]  = {  6, 0x2A, 2}, \
    [PAGE6_ADD2B]  = {  6, 0x2B, 2}, \
    [PAGE6_ADD2C]  = {  6, 0x2C, 2}, \
    [PAGE6_ADD2D]  = {  6, 0x2D, 2}, \
    [PAGE6_ADD2E]  = {  6, 0x2E, 2}, \
    [PAGE6_ADD2F]  = {  6, 0x2F, 2}, \
    [PAGE6_ADD30]  = {  6, 0x30, 2}, \
    [PAGE6_ADD31]  = {  6, 0x31, 2}, \
    [PAGE6_ADD32]  = {  6, 0x32, 2}, \
    [PAGE6_ADD33]  = {  6, 0x33, 2}, \
    [PAGE6_ADD34]  = {  6, 0x34, 2}, \
    [PAGE6_ADD35]  = {  6, 0x35, 2}, \
    [PAGE6_ADD36]  = {  6, 0x36, 2}, \
    [PAGE6_ADD37]  = {  6, 0x37, 2}, \
    [PAGE6_ADD38]  = {  6, 0x38, 2}, \
    [PAGE6_ADD39]  = {  6, 0x39, 2}, \
    [PAGE6_ADD3A]  = {  6, 0x3A, 2}, \
    [PAGE6_ADD3B]  = {  6, 0x3B, 2}, \
    [PAGE6_ADD3C]  = {  6, 0x3C, 2}, \
    [PAGE6_ADD3D]  = {  6, 0x3D, 2}, \
    [PAGE6_ADD3E]  = {  6, 0x3E, 1}, \
    [PAGE6_ADD3F]  = {  6, 0x3F, 1}, \
    [PAGE6_ADD40]  = {  6, 0x40, 1}, \
    [PAGE6_ADD41]  = {  6, 0x41, 1}, \
    [PAGE6_ADD42]  = {  6, 0x42, 1}, \
    [PAGE6_ADD43]  = {  6, 0x43, 2}, \
    [PAGE6_ADD44]  = {  6, 0x44, 2}, \
    [PAGE6_ADD45]  = {  6, 0x45, 1}, \
    [PAGE6_ADD46]  = {  6, 0x46, 1}, \
    [PAGE6_ADD47]  = {  6, 0x47, 2}, \
    [PAGE6_ADD48]  = {  6, 0x48, 2}, \
    [PAGE6_ADD49]  = {  6, 0x49, 1}, \
    [PAGE6_ADD4A]  = {  6, 0x4A, 1}, \
    [PAGE6_ADD4B]  = {  6, 0x4B, 2}, \
    [PAGE6_ADD4C]  = {  6, 0x4C, 2}, \
    [PAGE6_ADD4D]  = {  6, 0x4D, 2}, \
    [PAGE6_ADD4E]  = {  6, 0x4E, 2}, \
    [PAGE6_ADD4F]  = {  6, 0x4F, 2}, \
    [PAGE6_ADD50]  = {  6, 0x50, 2}, \
    [PAGE6_ADD51]  = {  6, 0x51, 2}, \
    [PAGE6_ADD52]  = {  6, 0x52, 2}, \
    [PAGE6_ADD53]  = {  6, 0x53, 2}, \
    [PAGE6_ADD54]  = {  6, 0x54, 2}, \
    [PAGE6_ADD55]  = {  6, 0x55, 2}, \
    [PAGE6_ADD56]  = {  6, 0x56, 2}, \
    [PAGE6_ADD57]  = {  6, 0x57, 1}, \
    [PAGE6_ADD58]  = {  6, 0x58, 1}, \
    [PAGE6_ADD59]  = {  6, 0x59, 1}, \
    [PAGE6_ADD5A]  = {  6, 0x5A, 1}, \
    [PAGE6_ADD5B]  = {  6, 0x5B, 1}, \
    [PAGE6_ADD5C]  = {  6, 0x5C, 2}, \
    [PAGE6_ADD5D]  = {  6, 0x5D, 2}, \
    [PAGE6_ADD5E]  = {  6, 0x5E, 2}, \
    [PAGE6_ADD5F]  = {  6, 0x5F, 2}, \
    [PAGE6_ADD60]  = {  6, 0x60, 1}, \
    [PAGE6_ADD61]  = {  6, 0x61, 1}, \
    [PAGE6_ADD62]  = {  6, 0x62, 1}, \
    [PAGE6_ADD63]  = {  6, 0x63, 1}, \
    [PAGE6_ADD64]  = {  6, 0x64, 1}, \
    [PAGE6_ADD65]  = {  6, 0x65, 1}, \
    [PAGE6_ADD66]  = {  6, 0x66, 1}, \
    [PAGE6_ADD67]  = {  6, 0x67, 1}, \
    [PAGE6_ADD68]  = {  6, 0x68, 2}, \
    [PAGE6_ADD69]  = {  6, 0x69, 2}, \
    [PAGE6_ADD6A]  = {  6, 0x6A, 2}, \
    [PAGE6_ADD6B]  = {  6, 0x6B, 2}, \
    [PAGE6_ADD6C]  = {  6, 0x6C, 2}, \
    [PAGE6_ADD6D]  = {  6, 0x6D, 2}, \
    [PAGE6_ADD6E]  = {  6, 0x6E, 2}, \
    [PAGE6_ADD6F]  = {  6, 0x6F, 2}, \
    [PAGE6_ADD70]  = {  6, 0x70, 2}, \
    [PAGE6_ADD71]  = {  6, 0x71, 2}, \
    [PAGE6_ADD72]  = {  6, 0x72, 1}, \
    [PAGE6_ADD73]  = {  6, 0x73, 1}, \
    [PAGE6_ADD74]  = {  6, 0x74, 1}, \
    [PAGE6_ADD75]  = {  6, 0x75, 1}, \
    [PAGE6_ADD76]  = {  6, 0x76, 1}, \
    [PAGE6_ADD77]  = {  6, 0x77, 1}, \
    [PAGE6_ADD78]  = {  6, 0x78, 1}, \
    [PAGE8_ADD0A]  = {  8, 0x0A, 1}, \
    [PAGE8_ADD0B]  = {  8, 0x0B, 1}, \
    [PAGE8_ADD0C]  = {  8, 0x0C, 1}, \
    [PAGE8_ADD0D]  = {  8, 0x0D, 2}, \
    [PAGE8_ADD0E]  = {  8, 0x0E, 2}, \
    [PAGE8_ADD0F]  = {  8, 0x0F, 2}, \
    [PAGE8_ADD10]  = {  8, 0x10, 2}, \
    [PAGE8_ADD11]  = {  8, 0x11, 2}, \
    [PAGE8_ADD12]  = {  8, 0x12, 2}, \
    [PAGE8_ADD13]  = {  8, 0x13, 1}, \
    [PAGE8_ADD14]  = {  8, 0x14, 2}, \
    [PAGE8_ADD15]  = {  8, 0x15, 2}, \
    [PAGE8_ADD16]  = {  8, 0x16, 1}, \
    [PAGE8_ADD17]  = {  8, 0x17, 2}, \
    [PAGE8_ADD18]  = {  8, 0x18, 2}, \
    [PAGE8_ADD19]  = {  8, 0x19, 1}, \
    [PAGE8_ADD1A]  = {  8, 0x1A, 3}, \
    [PAGE8_ADD1B]  = {  8, 0x1B, 3}, \
    [PAGE8_ADD1C]  = {  8, 0x1C, 3}, \
    [PAGE8_ADD1D]  = {  8, 0x1D, 1}, \
    [PAGE8_ADD1E]  = {  8, 0x1E, 1}, \
    [PAGE8_ADD1F]  = {  8, 0x1F, 1}, \
    [PAGE8_ADD20]  = {  8, 0x20, 1}, \
    [PAGE8_ADD21]  = {  8, 0x21, 2}, \
    [PAGE8_ADD22]  = {  8, 0x22, 2}, \
    [PAGE8_ADD23]  = {  8, 0x23, 1}, \
    [PAGE8_ADD24]  = {  8, 0x24, 1}, \
    [PAGE8_ADD25]  = {  8, 0x25, 1}, \
    [PAGE8_ADD26]  = {  8, 0x26, 2}, \
    [PAGE8_ADD27]  = {  8, 0x27, 2}, \
    [PAGE8_ADD28]  = {  8, 0x28, 2}, \
    [PAGE8_ADD29]  = {  8, 0x29, 2}, \
    [PAGE8_ADD2A]  = {  8, 0x2A, 1}, \
    [PAGE8_ADD2B]  = {  8, 0x2B, 1}, \
    [PAGE8_ADD2C]  = {  8, 0x2C, 1}, \
    [PAGE8_ADD2D]  = {  8, 0x2D, 1}, \
    [PAGE8_ADD2E]  = {  8, 0x2E, 2}, \
    [PAGE8_ADD2F]  = {  8, 0x2F, 2}, \
    [PAGE8_ADD30]  = {  8, 0x30, 1}, \
    [PAGE8_ADD31]  = {  8, 0x31, 3}, \
    [PAGE8_ADD32]  = {  8, 0x32, 3}, \
    [PAGE8_ADD33]  = {  8, 0x33, 3}, \
    [PAGE8_ADD34]  = {  8, 0x34, 3}, \
    [PAGE8_ADD35]  = {  8, 0x35, 3}, \
    [PAGE8_ADD36]  = {  8, 0x36, 3}, \
    [PAGE8_ADD37]  = {  8, 0x37, 3}, \
    [PAGE8_ADD38]  = {  8, 0x38, 3}, \
    [PAGE8_ADD39]  = {  8, 0x39, 3}, \
    [PAGE8_ADD3A]  = {  8, 0x3A, 3}, \
    [PAGE8_ADD3B]  = {  8, 0x3B, 3}, \
    [PAGE8_ADD3C]  = {  8, 0x3C, 3}, \
    [PAGE8_ADD3D]  = {  8, 0x3D, 3}, \
    [PAGE8_ADD3E]  = {  8, 0x3E, 3}, \
    [PAGE8_ADD3F]  = {  8, 0x3F, 3}, \
    [PAGE8_ADD40]  = {  8, 0x40, 3}, \
    [PAGE8_ADD41]  = {  8, 0x41, 3}, \
    [PAGE8_ADD42]  = {  8, 0x42, 3}, \
    [PAGE9_ADD0A]  = {  9, 0x0A, 1}, \
    [PAGE9_ADD0B]  = {  9, 0x0B, 1}, \
    [PAGE9_ADD0C]  = {  9, 0x0C, 1}, \
    [PAGE9_ADD0D]  = {  9, 0x0D, 1}, \
    [PAGE9_ADD0E]  = {  9, 0x0E, 1}, \
    [PAGE9_ADD0F]  = {  9, 0x0F, 3}, \
    [PAGE9_ADD10]  = {  9, 0x10, 3}, \
    [PAGE9_ADD11]  = {  9, 0x11, 3}, \
    [PAGE9_ADD12]  = {  9, 0x12, 1}, \
    [PAGE9_ADD13]  = {  9, 0x13, 1}, \
    [PAGE9_ADD14]  = {  9, 0x14, 2}, \
    [PAGE9_ADD15]  = {  9, 0x15, 2}, \
    [PAGE9_ADD16]  = {  9, 0x16, 1}, \
    [PAGE9_ADD17]  = {  9, 0x17, 4}, \
    [PAGE9_ADD18]  = {  9, 0x18, 4}, \
    [PAGE9_ADD19]  = {  9, 0x19, 4}, \
    [PAGE9_ADD1A]  = {  9, 0x1A, 4}, \
    [PAGE9_ADD1B]  = {  9, 0x1B, 4}, \
    [PAGE9_ADD1C]  = {  9, 0x1C, 4}, \
    [PAGE9_ADD1D]  = {  9, 0x1D, 4}, \
    [PAGE9_ADD1E]  = {  9, 0x1E, 4}, \
    [PAGE9_ADD1F]  = {  9, 0x1F, 1}, \
    [PAGE9_ADD20]  = {  9, 0x20, 2}, \
    [PAGE9_ADD21]  = {  9, 0x21, 2}, \
    [PAGE9_ADD22]  = {  9, 0x22, 1}, \
    [PAGE9_ADD23]  = {  9, 0x23, 1}, \
    [PAGE9_ADD24]  = {  9, 0x24, 1}, \
    [PAGE9_ADD25]  = {  9, 0x25, 1}, \
    [PAGE9_ADD26]  = {  9, 0x26, 1}, \
    [PAGE9_ADD27]  = {  9, 0x27, 1}, \
    [PAGE9_ADD28]  = {  9, 0x28, 1}, \
    [PAGE9_ADD29]  = {  9, 0x29, 1}, \
    [PAGE9_ADD2A]  = {  9, 0x2A, 1}, \
    [PAGE9_ADD2B]  = {  9, 0x2B, 1}, \
    [PAGE9_ADD2C]  = {  9, 0x2C, 1}, \
    [PAGE9_ADD2D]  = {  9, 0x2D, 1}, \
    [PAGE9_ADD2E]  = {  9, 0x2E, 1}, \
    [PAGE9_ADD2F]  = {  9, 0x2F, 1}, \
    [PAGE10_ADD0A] = { 10, 0x0A, 1}, \
    [PAGE10_ADD0B] = { 10, 0x0B, 1}, \
    [PAGE10_ADD0C] = { 10, 0x0C, 1}, \
    [PAGE10_ADD0D] = { 10, 0x0D, 1}, \
    [PAGE10_ADD0E] = { 10, 0x0E, 1}, \
    [PAGE10_ADD0F] = { 10, 0x0F, 2}, \
    [PAGE10_ADD10] = { 10, 0x10, 2}, \
    [PAGE10_ADD11] = { 10, 0x11, 2}, \
    [PAGE10_ADD12] = { 10, 0x12, 2}, \
    [PAGE10_ADD13] = { 10, 0x13, 1}, \
    [PAGE10_ADD14] = { 10, 0x14, 1}, \
    [PAGE10_ADD15] = { 10, 0x15, 1}, \
    [PAGE10_ADD16] = { 10, 0x16, 1}, \
    [PAGE10_ADD17] = { 10, 0x17, 1}, \
    [PAGE10_ADD18] = { 10, 0x18, 1}, \
    [PAGE10_ADD19] = { 10, 0x19, 1}, \
    [PAGE10_ADD1A] = { 10, 0x1A, 1}, \
    [PAGE10_ADD1B] = { 10, 0x1B, 1}, \
    [PAGE10_ADD1C] = { 10, 0x1C, 1}, \
    [PAGE10_ADD1D] = { 10, 0x1D, 1}, \
    [PAGE10_ADD1E] = { 10, 0x1E, 1}, \
    [PAGE10_ADD1F] = { 10, 0x1F, 1}, \
    [PAGE10_ADD20] = { 10, 0x20, 1}, \
    [PAGE10_ADD21] = { 10, 0x21, 1}, \
    [PAGE10_ADD22] = { 10, 0x22, 1}, \
    [PAGE10_ADD23] = { 10, 0x23, 1}, \
    [PAGE10_ADD24] = { 10, 0x24, 1}, \
    [PAGE10_ADD25] = { 10, 0x25, 2}, \
    [PAGE10_ADD26] = { 10, 0x26, 2}, \
    [PAGE10_ADD27] = { 10, 0x27, 1}, \
    [PAGE10_ADD28] = { 10, 0x28, 2}, \
    [PAGE10_ADD29] = { 10, 0x29, 2}, \
    [PAGE10_ADD2A] = { 10, 0x2A, 2}, \
    [PAGE10_ADD2B] = { 10, 0x2B, 2}, \
    [PAGE10_ADD2C] = { 10, 0x2C, 1}, \
    [PAGE10_ADD2D] = { 10, 0x2D, 2}, \
    [PAGE10_ADD2E] = { 10, 0x2E, 2}, \
    [PAGE10_ADD2F] = { 10, 0x2F, 2}, \
    [PAGE10_ADD30] = { 10, 0x30, 2}, \
    [PAGE10_ADD31] = { 10, 0x31, 1}, \
    [PAGE10_ADD32] = { 10, 0x32, 1}, \
    [PAGE10_ADD33] = { 10, 0x33, 2}, \
    [PAGE10_ADD34] = { 10, 0x34, 2}, \
    [PAGE10_ADD35] = { 10, 0x35, 2}, \
    [PAGE10_ADD36] = { 10, 0x36, 2}, \
    [PAGE10_ADD37] = { 10, 0x37, 2}, \
    [PAGE10_ADD38] = { 10, 0x38, 2}, \
    [PAGE10_ADD39] = { 10, 0x39, 1}, \
    [PAGE10_ADD3A] = { 10, 0x3A, 1}, \
    [PAGE10_ADD3B] = { 10, 0x3B, 1}, \
    [PAGE10_ADD3C] = { 10, 0x3C, 1}, \
    [PAGE10_ADD3D] = { 10, 0x3D, 1}, \
    [PAGE10_ADD3E] = { 10, 0x3E, 1}, \
    [PAGE10_ADD3F] = { 10, 0x3F, 1}, \
    [PAGE10_ADD40] = { 10, 0x40, 1}, \
    [PAGE10_ADD41] = { 10, 0x41, 1}, \
    [PAGE10_ADD42] = { 10, 0x42, 1}, \
    [PAGE10_ADD43] = { 10, 0x43, 1}, \
    [PAGE10_ADD44] = { 10, 0x44, 1}, \
    [PAGE10_ADD45] = { 10, 0x45, 1}, \
    [PAGE10_ADD46] = { 10, 0x46, 1}, \
    [PAGE10_ADD47] = { 10, 0x47, 1}, \
    [PAGE10_ADD48] = { 10, 0x48, 1}, \
    [PAGE10_ADD49] = { 10, 0x49, 1}, \
    [PAGE10_ADD4A] = { 10, 0x4A, 1}, \
    [PAGE10_ADD4B] = { 10, 0x4B, 3}, \
    [PAGE10_ADD4C] = { 10, 0x4C, 3}, \
    [PAGE10_ADD4D] = { 10, 0x4D, 3}, \
    [PAGE10_ADD4E] = { 10, 0x4E, 3}, \
    [PAGE10_ADD4F] = { 10, 0x4F, 3}, \
    [PAGE10_ADD50] = { 10, 0x50, 3}, \
    [PAGE10_ADD51] = { 10, 0x51, 1}, \
    [PAGE10_ADD52] = { 10, 0x52, 1}, \
    [PAGE10_ADD53] = { 10, 0x53, 2}, \
    [PAGE10_ADD54] = { 10, 0x54, 2}, \
    [PAGE10_ADD55] = { 10, 0x55, 1}, \
    [PAGE10_ADD56] = { 10, 0x56, 1}, \
    [PAGE10_ADD57] = { 10, 0x57, 3}, \
    [PAGE10_ADD58] = { 10, 0x58, 3}, \
    [PAGE10_ADD59] = { 10, 0x59, 3}, \
    [PAGE10_ADD5A] = { 10, 0x5A, 3}, \
    [PAGE10_ADD5B] = { 10, 0x5B, 3}, \
    [PAGE10_ADD5C] = { 10, 0x5C, 3}, \
    [PAGE10_ADD5D] = { 10, 0x5D, 3}, \
    [PAGE10_ADD5E] = { 10, 0x5E, 3}, \
    [PAGE10_ADD5F] = { 10, 0x5F, 3}, \
    [PAGE10_ADD60] = { 10, 0x60, 3}, \
    [PAGE10_ADD61] = { 10, 0x61, 3}, \
    [PAGE10_ADD62] = { 10, 0x62, 3}, \
    [PAGE10_ADD63] = { 10, 0x63, 1}, \
    [PAGE10_ADD64] = { 10, 0x64, 1}, \
    [PAGE10_ADD65] = { 10, 0x65, 2}, \
    [PAGE10_ADD66] = { 10, 0x66, 2}, \
    [PAGE10_ADD67] = { 10, 0x67, 1}, \
    [PAGE10_ADD68] = { 10, 0x68, 1}, \
    [PAGE10_ADD69] = { 10, 0x69, 1}, \
    [PAGE10_ADD6A] = { 10, 0x6A, 2}, \
    [PAGE10_ADD6B] = { 10, 0x6B, 2}, \
    [PAGE10_ADD6C] = { 10, 0x6C, 2}, \
    [PAGE10_ADD6D] = { 10, 0x6D, 2}, \
    [PAGE10_ADD6E] = { 10, 0x6E, 2}, \
    [PAGE10_ADD6F] = { 10, 0x6F, 2}, \
    [PAGE10_ADD70] = { 10, 0x70, 2}, \
    [PAGE10_ADD71] = { 10, 0x71, 2}, \
    [PAGE10_ADD72] = { 10, 0x72, 1}, \
    [PAGE11_ADD0A] = { 11, 0x0A, 1}, \
    [PAGE11_ADD0B] = { 11, 0x0B, 1}, \
    [PAGE11_ADD0C] = { 11, 0x0C, 1}, \
    [PAGE11_ADD0D] = { 11, 0x0D, 1}, \
    [PAGE11_ADD0E] = { 11, 0x0E, 1}, \
    [PAGE11_ADD0F] = { 11, 0x0F, 1}, \
    [PAGE11_ADD10] = { 11, 0x10, 1}, \
    [PAGE11_ADD11] = { 11, 0x11, 1}, \
    [PAGE11_ADD12] = { 11, 0x12, 1}, \
    [PAGE11_ADD13] = { 11, 0x13, 1}, \
    [PAGE11_ADD14] = { 11, 0x14, 1}, \
    [PAGE11_ADD15] = { 11, 0x15, 1}, \
    [PAGE11_ADD16] = { 11, 0x16, 1}, \
    [PAGE11_ADD17] = { 11, 0x17, 1}, \
    [PAGE11_ADD18] = { 11, 0x18, 1}, \
    [PAGE11_ADD19] = { 11, 0x19, 1}, \
    [PAGE11_ADD1A] = { 11, 0x1A, 1}, \
    [PAGE11_ADD1B] = { 11, 0x1B, 1}, \
    [PAGE11_ADD1C] = { 11, 0x1C, 1}, \
    [PAGE11_ADD1D] = { 11, 0x1D, 1}, \
    [PAGE11_ADD1E] = { 11, 0x1E, 1}, \
    [PAGE11_ADD1F] = { 11, 0x1F, 1}, \
    [PAGE11_ADD20] = { 11, 0x20, 1}, \
    [PAGE11_ADD21] = { 11, 0x21, 1}, \
    [PAGE11_ADD22] = { 11, 0x22, 1}, \
    [PAGE11_ADD23] = { 11, 0x23, 1}, \
    [PAGE11_ADD24] = { 11, 0x24, 1}, \
    [PAGE11_ADD25] = { 11, 0x25, 1}, \
    [PAGE11_ADD26] = { 11, 0x26, 2}, \
    [PAGE11_ADD27] = { 11, 0x27, 2}, \
    [PAGE11_ADD28] = { 11, 0x28, 1}, \
    [PAGE11_ADD29] = { 11, 0x29, 1}, \
    [PAGE11_ADD2A] = { 11, 0x2A, 2}, \
    [PAGE11_ADD2B] = { 11, 0x2B, 2}, \
    [PAGE11_ADD2C] = { 11, 0x2C, 1}, \
    [PAGE11_ADD2D] = { 11, 0x2D, 1}, \
    [PAGE11_ADD2E] = { 11, 0x2E, 1}, \
    [PAGE11_ADD2F] = { 11, 0x2F, 1}, \
    [PAGE11_ADD30] = { 11, 0x30, 1}, \
    [PAGE11_ADD31] = { 11, 0x31, 2}, \
    [PAGE11_ADD32] = { 11, 0x32, 2}, \
    [PAGE11_ADD33] = { 11, 0x33, 1}, \
    [PAGE11_ADD34] = { 11, 0x34, 1}, \
    [PAGE11_ADD35] = { 11, 0x35, 1}, \
    [PAGE11_ADD36] = { 11, 0x36, 1}, \
    [PAGE11_ADD37] = { 11, 0x37, 1}, \
    [PAGE11_ADD38] = { 11, 0x38, 1}, \
    [PAGE11_ADD39] = { 11, 0x39, 1}, \
    [PAGE11_ADD3A] = { 11, 0x3A, 1}, \
    [PAGE11_ADD3B] = { 11, 0x3B, 1}, \
    [PAGE11_ADD3C] = { 11, 0x3C, 1}, \
    [PAGE11_ADD3D] = { 11, 0x3D, 1}, \
    [PAGE11_ADD3E] = { 11, 0x3E, 1}, \
    [PAGE11_ADD3F] = { 11, 0x3F, 1}, \
    [PAGE11_ADD40] = { 11, 0x40, 1}, \
    [PAGE11_ADD41] = { 11, 0x41, 1}, \
    [PAGE11_ADD42] = { 11, 0x42, 1}, \
    [PAGE11_ADD43] = { 11, 0x43, 1}, \
    [PAGE11_ADD44] = { 11, 0x44, 1}, \
    [PAGE11_ADD45] = { 11, 0x45, 1}, \
    [PAGE11_ADD46] = { 11, 0x46, 1}, \
    [PAGE11_ADD47] = { 11, 0x47, 1}, \
    [PAGE11_ADD48] = { 11, 0x48, 1}, \
    [PAGE11_ADD49] = { 11, 0x49, 2}, \
    [PAGE11_ADD4A] = { 11, 0x4A, 2}, \
    [PAGE11_ADD4B] = { 11, 0x4B, 1}, \
    [PAGE12_ADD0A] = { 12, 0x0A, 1}, \
    [PAGE12_ADD0B] = { 12, 0x0B, 1}, \
    [PAGE12_ADD0C] = { 12, 0x0C, 1}, \
    [PAGE12_ADD0D] = { 12, 0x0D, 1}, \
    [PAGE12_ADD0E] = { 12, 0x0E, 1}, \
    [PAGE12_ADD0F] = { 12, 0x0F, 1}, \
    [PAGE12_ADD10] = { 12, 0x10, 1}, \
    [PAGE12_ADD11] = { 12, 0x11, 1}, \
    [PAGE12_ADD12] = { 12, 0x12, 1}, \
    [PAGE12_ADD13] = { 12, 0x13, 1}, \
    [PAGE12_ADD14] = { 12, 0x14, 1}, \
    [PAGE12_ADD15] = { 12, 0x15, 1}, \
    [PAGE12_ADD16] = { 12, 0x16, 1}, \
    [PAGE12_ADD17] = { 12, 0x17, 1}, \
    [PAGE12_ADD18] = { 12, 0x18, 1}, \
    [PAGE12_ADD19] = { 12, 0x19, 1}, \
    [PAGE12_ADD1A] = { 12, 0x1A, 1}, \
    [PAGE12_ADD1B] = { 12, 0x1B, 1}, \
    [PAGE12_ADD1C] = { 12, 0x1C, 1}, \
    [PAGE13_ADD0A] = { 13, 0x0A, 1}, \
    [PAGE13_ADD0B] = { 13, 0x0B, 3}, \
    [PAGE13_ADD0C] = { 13, 0x0C, 3}, \
    [PAGE13_ADD0D] = { 13, 0x0D, 3}, \
    [PAGE13_ADD0E] = { 13, 0x0E, 3}, \
    [PAGE13_ADD0F] = { 13, 0x0F, 3}, \
    [PAGE13_ADD10] = { 13, 0x10, 3}, \
    [PAGE13_ADD11] = { 13, 0x11, 3}, \
    [PAGE13_ADD12] = { 13, 0x12, 3}, \
    [PAGE13_ADD13] = { 13, 0x13, 3}, \
    [PAGE13_ADD14] = { 13, 0x14, 3}, \
    [PAGE13_ADD15] = { 13, 0x15, 3}, \
    [PAGE13_ADD16] = { 13, 0x16, 3}, \
    [PAGE13_ADD17] = { 13, 0x17, 3}, \
    [PAGE13_ADD18] = { 13, 0x18, 3}, \
    [PAGE13_ADD19] = { 13, 0x19, 3}, \
    [PAGE13_ADD1A] = { 13, 0x1A, 3}, \
    [PAGE13_ADD1B] = { 13, 0x1B, 3}, \
    [PAGE13_ADD1C] = { 13, 0x1C, 3}, \
    [PAGE13_ADD1D] = { 13, 0x1D, 3}, \
    [PAGE13_ADD1E] = { 13, 0x1E, 3}, \
    [PAGE13_ADD1F] = { 13, 0x1F, 3}, \
    [PAGE13_ADD20] = { 13, 0x20, 3}, \
    [PAGE13_ADD21] = { 13, 0x21, 3}, \
    [PAGE13_ADD22] = { 13, 0x22, 3}, \
    [PAGE13_ADD23] = { 13, 0x23, 3}, \
    [PAGE13_ADD24] = { 13, 0x24, 3}, \
    [PAGE13_ADD25] = { 13, 0x25, 3}, \
    [PAGE13_ADD26] = { 13, 0x26, 3}, \
    [PAGE13_ADD27] = { 13, 0x27, 3}, \
    [PAGE13_ADD28] = { 13, 0x28, 3}, \
    [PAGE13_ADD29] = { 13, 0x29, 3}, \
    [PAGE13_ADD2A] = { 13, 0x2A, 3}, \
    [PAGE13_ADD2B] = { 13, 0x2B, 3}, \
    [PAGE13_ADD2C] = { 13, 0x2C, 3}, \
    [PAGE13_ADD2D] = { 13, 0x2D, 3}, \
    [PAGE13_ADD2E] = { 13, 0x2E, 3}, \
    [PAGE13_ADD2F] = { 13, 0x2F, 3}, \
    [PAGE13_ADD30] = { 13, 0x30, 3}, \
    [PAGE13_ADD31] = { 13, 0x31, 3}, \
    [PAGE13_ADD32] = { 13, 0x32, 3}, \
    [PAGE13_ADD33] = { 13, 0x33, 3}, \
    [PAGE13_ADD34] = { 13, 0x34, 3}, \
    [PAGE13_ADD35] = { 13, 0x35, 3}, \
    [PAGE13_ADD36] = { 13, 0x36, 3}, \
    [PAGE13_ADD37] = { 13, 0x37, 3}, \
    [PAGE13_ADD38] = { 13, 0x38, 3}, \
    [PAGE13_ADD39] = { 13, 0x39, 3}, \
    [PAGE13_ADD3A] = { 13, 0x3A, 3}, \
    [PAGE13_ADD3B] = { 13, 0x3B, 3}, \
    [PAGE13_ADD3C] = { 13, 0x3C, 3}, \
    [PAGE13_ADD3D] = { 13, 0x3D, 3}, \
    [PAGE13_ADD3E] = { 13, 0x3E, 3}, \
    [PAGE13_ADD3F] = { 13, 0x3F, 3}, \
    [PAGE13_ADD40] = { 13, 0x40, 3}, \
    [PAGE13_ADD41] = { 13, 0x41, 3}, \
    [PAGE13_ADD42] = { 13, 0x42, 3}, \
    [PAGE13_ADD43] = { 13, 0x43, 3}, \
    [PAGE13_ADD44] = { 13, 0x44, 3}, \
    [PAGE13_ADD45] = { 13, 0x45, 3}, \
    [PAGE13_ADD46] = { 13, 0x46, 3}, \
    [PAGE13_ADD47] = { 13, 0x47, 3}, \
    [PAGE13_ADD48] = { 13, 0x48, 3}, \
    [PAGE13_ADD49] = { 13, 0x49, 3}, \
    [PAGE13_ADD4A] = { 13, 0x4A, 3}, \
    [PAGE13_ADD4B] = { 13, 0x4B, 3}, \
    [PAGE13_ADD4C] = { 13, 0x4C, 3}, \
    [PAGE13_ADD4D] = { 13, 0x4D, 3}, \
    [PAGE13_ADD4E] = { 13, 0x4E, 3}, \
    [PAGE13_ADD4F] = { 13, 0x4F, 3}, \
    [PAGE13_ADD50] = { 13, 0x50, 3}, \
    [PAGE13_ADD51] = { 13, 0x51, 3}, \
    [PAGE13_ADD52] = { 13, 0x52, 3}, \
    [PAGE13_ADD53] = { 13, 0x53, 3}, \
    [PAGE13_ADD54] = { 13, 0x54, 3}, \
    [PAGE13_ADD55] = { 13, 0x55, 3}, \
    [PAGE13_ADD56] = { 13, 0x56, 3}, \
    [PAGE13_ADD57] = { 13, 0x57, 3}, \
    [PAGE13_ADD58] = { 13, 0x58, 3}, \
    [PAGE13_ADD59] = { 13, 0x59, 3}, \
    [PAGE13_ADD5A] = { 13, 0x5A, 3}, \
    [PAGE13_ADD5B] = { 13, 0x5B, 3}, \
    [PAGE13_ADD5C] = { 13, 0x5C, 3}, \
    [PAGE13_ADD5D] = { 13, 0x5D, 3}, \
    [PAGE13_ADD5E] = { 13, 0x5E, 3}, \
    [PAGE13_ADD5F] = { 13, 0x5F, 3}, \
    [PAGE13_ADD60] = { 13, 0x60, 3}, \
    [PAGE13_ADD61] = { 13, 0x61, 3}, \
    [PAGE13_ADD62] = { 13, 0x62, 3}, \
    [PAGE13_ADD63] = { 13, 0x63, 3}, \
    [PAGE13_ADD64] = { 13, 0x64, 3}, \
    [PAGE13_ADD65] = { 13, 0x65, 3}, \
    [PAGE13_ADD66] = { 13, 0x66, 3}, \
    [PAGE13_ADD67] = { 13, 0x67, 3}, \
    [PAGE13_ADD68] = { 13, 0x68, 3}, \
    [PAGE13_ADD69] = { 13, 0x69, 3}, \
    [PAGE13_ADD6A] = { 13, 0x6A, 3}





#endif // INCLUDE_RFIC_TABLE_H