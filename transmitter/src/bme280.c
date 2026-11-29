/*
 * bme280.c
 *
 *  Created on: Nov 28, 2026
 *      Author: ht200
 */
/*
 * bme280.c -- doc nhiet do BME280 qua LPI2C0 (chi nhiet do)
 *
 *  I2C: LPI2C0 (PTA2 = SCL, PTA3 = SDA), 100 kHz, slave 0x76
 *       (0x76 = SDO keo xuong, dung voi cau hinh lpi2c0_MasterConfig0)
 *
 *  Thu tu doc theo datasheet BME280:
 *    1. doc chip id 0xD0 (phai = 0x60)
 *    2. reset 0xE0 = 0xB6, cho im_update xong
 *    3. doc calibration T1/T2/T3 tai 0x88..0x8D (6 byte, little endian)
 *    4. cau hinh: ctrl_hum, config (phai truoc khi ra khoi sleep),
 *       roi ctrl_meas = osrs_t x2 + normal mode
 *    5. doc 0xFA..0xFC -> 20 bit -> boi suat theo cong thuc datasheet
 */
#include <stdbool.h>
#include "bme280.h"
#include "sdk_project_config.h"     /* INST_LPI2C0 + lpi2c0_MasterConfig0 */
#include "lpi2c_driver.h"
#include "osif.h"

#define BME280_ADDR              (0x76u)
#define BME280_CHIP_ID           (0x60u)

#define BME280_REG_CALIB_T1      (0x88u)   /* T1(2) T2(2) T3(2)          */
#define BME280_REG_ID            (0xD0u)
#define BME280_REG_RESET         (0xE0u)
#define BME280_REG_CTRL_HUM      (0xF2u)
#define BME280_REG_STATUS        (0xF3u)
#define BME280_REG_CTRL_MEAS     (0xF4u)
#define BME280_REG_CONFIG        (0xF5u)
#define BME280_REG_TEMP_MSB      (0xFAu)   /* 0xFA 0xFB 0xFC             */

#define BME280_RESET_CMD         (0xB6u)
#define BME280_TIMEOUT_MS        (20u)

/* ctrl_meas: osrs_t = x2 (0b010 << 5) | mode = normal (0b011) = 0x43 */
#define BME280_CTRL_MEAS_VAL     (0x43u)

static lpi2c_master_state_t Bme280_I2cState;
static uint16 Bme280_dig_T1;
static int32_t Bme280_dig_T2;
static int32_t Bme280_dig_T3;

/* ------------------------------------------------------------------------ */
static Std_ReturnType BME280_WriteReg(uint8 reg, uint8 val)
{
    uint8 tx[2];

    tx[0] = reg;
    tx[1] = val;

    if (LPI2C_DRV_MasterSendDataBlocking(INST_LPI2C0, tx, 2u, true,
                                         BME280_TIMEOUT_MS) != STATUS_SUCCESS)
    {
        return E_NOT_OK;
    }
    return E_OK;
}

/* doc n byte tu reg: gui dia chi thanh ghi (khong stop) -> repeated start -> doc */
static Std_ReturnType BME280_ReadRegs(uint8 reg, uint8 *buf, uint32 len)
{
    if (LPI2C_DRV_MasterSendDataBlocking(INST_LPI2C0, &reg, 1u, false,
                                         BME280_TIMEOUT_MS) != STATUS_SUCCESS)
    {
        return E_NOT_OK;
    }
    if (LPI2C_DRV_MasterReceiveDataBlocking(INST_LPI2C0, buf, len, true,
                                            BME280_TIMEOUT_MS) != STATUS_SUCCESS)
    {
        return E_NOT_OK;
    }
    return E_OK;
}

/* ------------------------------------------------------------------------ */
Std_ReturnType BME280_Init(void)
{
    uint8 id;
    uint8 cal[6];
    uint8 status;
    uint8 wait;

    if (LPI2C_DRV_MasterInit(INST_LPI2C0, &lpi2c0_MasterConfig0,
                             &Bme280_I2cState) != STATUS_SUCCESS)
    {
        return E_NOT_OK;
    }
    LPI2C_DRV_MasterSetSlaveAddr(INST_LPI2C0, BME280_ADDR, false);

    /* --- 1. xac nhan co sensor ------------------------------------------ */
    id = 0u;
    if (BME280_ReadRegs(BME280_REG_ID, &id, 1u) != E_OK)
    {
        return E_NOT_OK;
    }
    if (id != BME280_CHIP_ID)
    {
        return E_NOT_OK;                 /* khong phai BME280 (0x60)       */
    }

    /* --- 2. reset -------------------------------------------------------- */
    if (BME280_WriteReg(BME280_REG_RESET, BME280_RESET_CMD) != E_OK)
    {
        return E_NOT_OK;
    }
    OSIF_TimeDelay(10u);

    /* cho im_update (bit0 cua status) = 0: dang copy calibration           */
    wait = 100u;
    do
    {
        if (BME280_ReadRegs(BME280_REG_STATUS, &status, 1u) != E_OK)
        {
            return E_NOT_OK;
        }
        if ((status & 0x01u) == 0u)
        {
            break;
        }
        OSIF_TimeDelay(2u);
        wait--;
    } while (wait > 0u);
    if (wait == 0u)
    {
        return E_NOT_OK;
    }

    /* --- 3. doc calibration T1/T2/T3 ------------------------------------- */
    if (BME280_ReadRegs(BME280_REG_CALIB_T1, cal, 6u) != E_OK)
    {
        return E_NOT_OK;
    }
    Bme280_dig_T1 = (uint16)(((uint16)cal[1] << 8) | cal[0]);
    Bme280_dig_T2 = (int32_t)(int16_t)(((uint16)cal[3] << 8) | cal[2]);
    Bme280_dig_T3 = (int32_t)(int16_t)(((uint16)cal[5] << 8) | cal[4]);

    /* --- 4. cau hinh (van o sleep sau reset) ----------------------------- */
    if (BME280_WriteReg(BME280_REG_CTRL_HUM, 0x00u) != E_OK)   /* bo qua humidity */
    {
        return E_NOT_OK;
    }
    if (BME280_WriteReg(BME280_REG_CONFIG, 0x00u) != E_OK)     /* standby 0.5ms, filter off */
    {
        return E_NOT_OK;
    }
    if (BME280_WriteReg(BME280_REG_CTRL_MEAS, BME280_CTRL_MEAS_VAL) != E_OK)
    {
        return E_NOT_OK;
    }

    OSIF_TimeDelay(12u);      /* do lan dau: 2 x oversampling ~ 9.3 ms     */
    return E_OK;
}

/* ------------------------------------------------------------------------ */
Std_ReturnType BME280_ReadTemperature(int32_t *temp01)
{
    uint8 raw[3];
    int32_t adc_T;
    int32_t var1;
    int32_t var2;
    int32_t tFine;

    if (temp01 == NULL)
    {
        return E_NOT_OK;
    }

    if (BME280_ReadRegs(BME280_REG_TEMP_MSB, raw, 3u) != E_OK)
    {
        return E_NOT_OK;
    }
    if ((raw[0] & 0x80u) != 0u)
    {
        return E_NOT_OK;                 /* bit7 = 1: du lieu khong co     */
    }

    /* 20 bit, big endian: [20:12] [11:4] [3:0] */
    adc_T = ((int32_t)raw[0] << 12) | ((int32_t)raw[1] << 4) | ((int32_t)raw[2] >> 4);

    /* --- cong thuc boi suat nhiet do, datasheet BME280 ------------------- */
    var1 = ((((adc_T >> 3) - ((int32_t)Bme280_dig_T1 << 1))) *
            ((int32_t)Bme280_dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)Bme280_dig_T1)) *
              ((adc_T >> 4) - ((int32_t)Bme280_dig_T1))) >> 12) *
            ((int32_t)Bme280_dig_T3)) >> 14;
    tFine = var1 + var2;                             /* t_fine             */

    *temp01 = (tFine * 5 + 128) >> 8;                /* 0.01 độ C          */
    return E_OK;
}


