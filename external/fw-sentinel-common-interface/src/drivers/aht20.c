/**
 * @file aht20.c
 * @brief AHT20 portable driver core.
 */
#include "sentinel/drivers/aht20.h"

#include <string.h>

#define AHT20_CMD_INIT     0xBEu
#define AHT20_CMD_TRIGGER  0xACu
#define AHT20_CMD_SOFT_RST 0xBAu
#define AHT20_STATUS_BUSY  0x80u

static void delay(const aht20_dev_t *dev, uint32_t ms)
{
    if (dev->time != NULL && dev->time->delay_ms != NULL) {
        dev->time->delay_ms(dev->time->ctx, ms);
    }
}

int aht20_init(aht20_dev_t *dev, const sentinel_i2c_ops_t *i2c,
               const sentinel_time_ops_t *time, uint8_t addr7)
{
    uint8_t cmd[3];

    if (dev == NULL || i2c == NULL) {
        return -1;
    }
    memset(dev, 0, sizeof(*dev));
    dev->i2c = i2c;
    dev->time = time;
    dev->addr7 = (addr7 != 0u) ? addr7 : AHT20_I2C_ADDR;

    delay(dev, 40u);
    cmd[0] = AHT20_CMD_SOFT_RST;
    if (i2c->write(i2c->ctx, dev->addr7, cmd, 1u) != 0) {
        return -2;
    }
    delay(dev, 20u);

    cmd[0] = AHT20_CMD_INIT;
    cmd[1] = 0x08u;
    cmd[2] = 0x00u;
    if (i2c->write(i2c->ctx, dev->addr7, cmd, 3u) != 0) {
        return -3;
    }
    delay(dev, 10u);
    return 0;
}

int aht20_trigger(aht20_dev_t *dev)
{
    uint8_t cmd[3] = { AHT20_CMD_TRIGGER, 0x33u, 0x00u };

    if (dev == NULL || dev->i2c == NULL) {
        return -1;
    }
    return dev->i2c->write(dev->i2c->ctx, dev->addr7, cmd, 3u);
}

int aht20_read(aht20_dev_t *dev, aht20_sample_t *out)
{
    uint8_t raw[6];
    uint32_t hum_raw;
    uint32_t temp_raw;

    if (dev == NULL || out == NULL || dev->i2c == NULL) {
        return -1;
    }
    if (dev->i2c->read(dev->i2c->ctx, dev->addr7, raw, 6u) != 0) {
        return -2;
    }
    if ((raw[0] & AHT20_STATUS_BUSY) != 0u) {
        return -3; /* busy */
    }

    hum_raw = ((uint32_t)raw[1] << 12)
            | ((uint32_t)raw[2] << 4)
            | ((uint32_t)raw[3] >> 4);
    temp_raw = (((uint32_t)raw[3] & 0x0Fu) << 16)
             | ((uint32_t)raw[4] << 8)
             | (uint32_t)raw[5];

    /* RH% = hum_raw / 2^20 * 100; store as 0.1 %RH */
    out->rh_10 = (uint16_t)((hum_raw * 1000u) / 1048576u);
    /* T°C = temp_raw / 2^20 * 200 - 50; store as 0.1 °C */
    out->temp_c10 = (int16_t)((int32_t)((temp_raw * 2000u) / 1048576u) - 500);
    return 0;
}

int aht20_measure(aht20_dev_t *dev, aht20_sample_t *out)
{
    int rc = aht20_trigger(dev);
    if (rc != 0) {
        return rc;
    }
    delay(dev, 80u);
    return aht20_read(dev, out);
}
