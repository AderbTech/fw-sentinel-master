/**
 * @file veml7700.c
 * @brief VEML7700 ambient light portable driver.
 */
#include "sentinel/drivers/veml7700.h"

#include <string.h>

#define VEML7700_REG_ALS_CONF  0x00u
#define VEML7700_REG_ALS       0x04u

/* Gain 1x, IT 100 ms → ~0.0576 lux/count (datasheet) */
#define VEML7700_LUX_PER_COUNT 0.0576f

static int wr16(veml7700_dev_t *dev, uint8_t reg, uint16_t val)
{
    uint8_t buf[3];
    buf[0] = reg;
    buf[1] = (uint8_t)(val & 0xFFu);
    buf[2] = (uint8_t)((val >> 8) & 0xFFu);
    return dev->i2c->write(dev->i2c->ctx, dev->addr7, buf, 3u);
}

static int rd16(veml7700_dev_t *dev, uint8_t reg, uint16_t *val)
{
    uint8_t data[2];
    int rc = dev->i2c->write_read(dev->i2c->ctx, dev->addr7, &reg, 1u, data, 2u);
    if (rc != 0) {
        return rc;
    }
    *val = (uint16_t)((uint16_t)data[0] | ((uint16_t)data[1] << 8));
    return 0;
}

int veml7700_init(veml7700_dev_t *dev, const sentinel_i2c_ops_t *i2c,
                  const sentinel_time_ops_t *time, uint8_t addr7)
{
    if (dev == NULL || i2c == NULL || i2c->write_read == NULL) {
        return -1;
    }
    memset(dev, 0, sizeof(*dev));
    dev->i2c = i2c;
    dev->time = time;
    dev->addr7 = (addr7 != 0u) ? addr7 : VEML7700_I2C_ADDR;
    dev->lux_per_count = VEML7700_LUX_PER_COUNT;

    /* ALS_CONF: gain 1x (00), IT 100ms (0000), power on (SD=0) */
    if (wr16(dev, VEML7700_REG_ALS_CONF, 0x0000u) != 0) {
        return -2;
    }
    if (time != NULL && time->delay_ms != NULL) {
        time->delay_ms(time->ctx, 120u);
    }
    return 0;
}

int veml7700_read(veml7700_dev_t *dev, veml7700_sample_t *out)
{
    uint16_t raw;
    float lux;

    if (dev == NULL || out == NULL) {
        return -1;
    }
    if (rd16(dev, VEML7700_REG_ALS, &raw) != 0) {
        return -2;
    }
    lux = (float)raw * dev->lux_per_count;
    out->lux = (uint32_t)(lux + 0.5f);
    return 0;
}
