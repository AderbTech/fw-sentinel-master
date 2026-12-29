/**
 * @file ens160.c
 * @brief ENS160 portable driver core.
 */
#include "sentinel/drivers/ens160.h"

#include <string.h>

#define ENS160_REG_PART_ID    0x00u
#define ENS160_REG_OPMODE     0x10u
#define ENS160_REG_CONFIG     0x11u
#define ENS160_REG_COMMAND    0x12u
#define ENS160_REG_TEMP_IN    0x13u
#define ENS160_REG_RH_IN      0x15u
#define ENS160_REG_DATA_STATUS 0x20u
#define ENS160_REG_DATA_AQI   0x21u
#define ENS160_REG_DATA_TVOC  0x22u
#define ENS160_REG_DATA_ECO2  0x24u

#define ENS160_OPMODE_STD     0x02u
#define ENS160_PART_ID        0x0160u

static int wr(ens160_dev_t *dev, uint8_t reg, const uint8_t *data, size_t len)
{
    uint8_t buf[8];
    if (len + 1u > sizeof(buf)) {
        return -1;
    }
    buf[0] = reg;
    memcpy(&buf[1], data, len);
    return dev->i2c->write(dev->i2c->ctx, dev->addr7, buf, len + 1u);
}

static int rd(ens160_dev_t *dev, uint8_t reg, uint8_t *data, size_t len)
{
    return dev->i2c->write_read(dev->i2c->ctx, dev->addr7, &reg, 1u, data, len);
}

int ens160_init(ens160_dev_t *dev, const sentinel_i2c_ops_t *i2c,
                const sentinel_time_ops_t *time, uint8_t addr7)
{
    uint8_t id[2];
    uint8_t mode;
    uint16_t part;

    if (dev == NULL || i2c == NULL || i2c->write_read == NULL) {
        return -1;
    }
    memset(dev, 0, sizeof(*dev));
    dev->i2c = i2c;
    dev->time = time;
    dev->addr7 = (addr7 != 0u) ? addr7 : ENS160_I2C_ADDR_LOW;

    if (rd(dev, ENS160_REG_PART_ID, id, 2u) != 0) {
        return -2;
    }
    part = (uint16_t)((uint16_t)id[0] | ((uint16_t)id[1] << 8));
    if (part != ENS160_PART_ID) {
        return -3;
    }

    mode = ENS160_OPMODE_STD;
    if (wr(dev, ENS160_REG_OPMODE, &mode, 1u) != 0) {
        return -4;
    }
    if (time != NULL && time->delay_ms != NULL) {
        time->delay_ms(time->ctx, 10u);
    }
    return 0;
}

int ens160_set_env(ens160_dev_t *dev, int16_t temp_c100, uint16_t rh_100)
{
    uint8_t t[2];
    uint8_t h[2];
    /* ENS160 expects Kelvin*64 for temp, RH%*512 */
    int32_t kelvin64 = ((int32_t)temp_c100 + 27315) * 64 / 100;

    if (dev == NULL) {
        return -1;
    }
    t[0] = (uint8_t)(kelvin64 & 0xFF);
    t[1] = (uint8_t)((kelvin64 >> 8) & 0xFF);
    h[0] = (uint8_t)((rh_100 * 512u / 100u) & 0xFFu);
    h[1] = (uint8_t)(((rh_100 * 512u / 100u) >> 8) & 0xFFu);

    if (wr(dev, ENS160_REG_TEMP_IN, t, 2u) != 0) {
        return -2;
    }
    return wr(dev, ENS160_REG_RH_IN, h, 2u);
}

int ens160_read(ens160_dev_t *dev, ens160_sample_t *out)
{
    uint8_t st;
    uint8_t aqi;
    uint8_t tvoc[2];
    uint8_t eco2[2];

    if (dev == NULL || out == NULL) {
        return -1;
    }
    if (rd(dev, ENS160_REG_DATA_STATUS, &st, 1u) != 0) {
        return -2;
    }
    if (rd(dev, ENS160_REG_DATA_AQI, &aqi, 1u) != 0) {
        return -3;
    }
    if (rd(dev, ENS160_REG_DATA_TVOC, tvoc, 2u) != 0) {
        return -4;
    }
    if (rd(dev, ENS160_REG_DATA_ECO2, eco2, 2u) != 0) {
        return -5;
    }
    out->status = st;
    out->aqi = aqi;
    out->tvoc_ppb = (uint16_t)((uint16_t)tvoc[0] | ((uint16_t)tvoc[1] << 8));
    out->eco2_ppm = (uint16_t)((uint16_t)eco2[0] | ((uint16_t)eco2[1] << 8));
    return 0;
}
