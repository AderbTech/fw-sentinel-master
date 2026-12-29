/**
 * @file spl07.c
 * @brief SPL07-003 portable driver core (simplified compensation).
 */
#include "sentinel/drivers/spl07.h"

#include <string.h>

#define SPL07_REG_PSR_B2   0x00u
#define SPL07_REG_TMP_B2   0x03u
#define SPL07_REG_PRS_CFG  0x06u
#define SPL07_REG_TMP_CFG  0x07u
#define SPL07_REG_MEAS_CFG 0x08u
#define SPL07_REG_CFG_REG  0x09u
#define SPL07_REG_COEF     0x10u
#define SPL07_REG_RESET    0x0Cu
#define SPL07_REG_ID       0x0Du

static int wr8(spl07_dev_t *dev, uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = { reg, val };
    return dev->i2c->write(dev->i2c->ctx, dev->addr7, buf, 2u);
}

static int rd(spl07_dev_t *dev, uint8_t reg, uint8_t *data, size_t len)
{
    return dev->i2c->write_read(dev->i2c->ctx, dev->addr7, &reg, 1u, data, len);
}

static int32_t sign_extend(uint32_t v, unsigned bits)
{
    uint32_t sign = 1u << (bits - 1u);
    if ((v & sign) != 0u) {
        v |= ~((1u << bits) - 1u);
    }
    return (int32_t)v;
}

int spl07_init(spl07_dev_t *dev, const sentinel_i2c_ops_t *i2c,
               const sentinel_time_ops_t *time, uint8_t addr7)
{
    uint8_t coef[18];
    uint8_t id;

    if (dev == NULL || i2c == NULL || i2c->write_read == NULL) {
        return -1;
    }
    memset(dev, 0, sizeof(*dev));
    dev->i2c = i2c;
    dev->time = time;
    dev->addr7 = (addr7 != 0u) ? addr7 : SPL07_I2C_ADDR_LOW;

    if (rd(dev, SPL07_REG_ID, &id, 1u) != 0) {
        return -2;
    }
    /* SPL07-003 product id typically 0x10 / 0x11 family */
    (void)id;

    if (wr8(dev, SPL07_REG_RESET, 0x09u) != 0) {
        return -3;
    }
    if (time != NULL && time->delay_ms != NULL) {
        time->delay_ms(time->ctx, 40u);
    }

    if (rd(dev, SPL07_REG_COEF, coef, 18u) != 0) {
        return -4;
    }

    /* Parse coefficients per datasheet layout */
    dev->c0 = (int16_t)sign_extend(((uint32_t)coef[0] << 4) | (coef[1] >> 4), 12);
    dev->c1 = (int16_t)sign_extend((((uint32_t)coef[1] & 0x0Fu) << 8) | coef[2], 12);
    dev->c00 = sign_extend(((uint32_t)coef[3] << 12) | ((uint32_t)coef[4] << 4)
                           | (coef[5] >> 4), 20);
    dev->c10 = sign_extend((((uint32_t)coef[5] & 0x0Fu) << 16)
                           | ((uint32_t)coef[6] << 8) | coef[7], 20);
    dev->c01 = (int32_t)(int16_t)(((uint16_t)coef[8] << 8) | coef[9]);
    dev->c11 = (int32_t)(int16_t)(((uint16_t)coef[10] << 8) | coef[11]);
    dev->c20 = (int32_t)(int16_t)(((uint16_t)coef[12] << 8) | coef[13]);
    dev->c21 = (int32_t)(int16_t)(((uint16_t)coef[14] << 8) | coef[15]);
    dev->c30 = (int32_t)(int16_t)(((uint16_t)coef[16] << 8) | coef[17]);

    /* Continuous pressure + temperature, oversampling ×8 */
    if (wr8(dev, SPL07_REG_PRS_CFG, 0x33u) != 0) {
        return -5;
    }
    if (wr8(dev, SPL07_REG_TMP_CFG, 0xB3u) != 0) { /* TMP_EXT | rate */
        return -6;
    }
    if (wr8(dev, SPL07_REG_MEAS_CFG, 0x07u) != 0) {
        return -7;
    }
    return 0;
}

int spl07_measure(spl07_dev_t *dev, spl07_sample_t *out)
{
    uint8_t raw[6];
    int32_t praw;
    int32_t traw;
    float t_raw_sc;
    float p_raw_sc;
    float temp_c;
    float press;

    if (dev == NULL || out == NULL) {
        return -1;
    }
    if (rd(dev, SPL07_REG_PSR_B2, raw, 6u) != 0) {
        return -2;
    }

    praw = sign_extend(((uint32_t)raw[0] << 16) | ((uint32_t)raw[1] << 8) | raw[2], 24);
    traw = sign_extend(((uint32_t)raw[3] << 16) | ((uint32_t)raw[4] << 8) | raw[5], 24);

    /* Scale factor for oversampling ×8 ≈ 7864320 */
    t_raw_sc = (float)traw / 7864320.0f;
    p_raw_sc = (float)praw / 7864320.0f;

    temp_c = (float)dev->c0 * 0.5f + (float)dev->c1 * t_raw_sc;
    press = (float)dev->c00
          + p_raw_sc * ((float)dev->c10
                        + p_raw_sc * ((float)dev->c20 + p_raw_sc * (float)dev->c30))
          + t_raw_sc * (float)dev->c01
          + t_raw_sc * p_raw_sc * ((float)dev->c11 + p_raw_sc * (float)dev->c21);

    out->temp_c10 = (int16_t)(temp_c * 10.0f);
    if (press < 0.0f) {
        press = 0.0f;
    }
    out->pressure_pa = (uint32_t)(press + 0.5f);
    return 0;
}
