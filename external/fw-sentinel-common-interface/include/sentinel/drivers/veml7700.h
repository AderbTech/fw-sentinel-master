/**
 * @file veml7700.h
 * @brief VEML7700-TR ambient light sensor (I2C 0x10).
 *
 * Integer lux output for SH009 telem D11–D13 (u24).
 */
#ifndef SENTINEL_DRIVERS_VEML7700_H
#define SENTINEL_DRIVERS_VEML7700_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VEML7700_I2C_ADDR     0x10u

typedef struct veml7700_sample {
    uint32_t lux;   /**< Illuminance in integer lux. */
} veml7700_sample_t;

typedef struct veml7700_dev {
    const sentinel_i2c_ops_t *i2c;
    const sentinel_time_ops_t *time;
    uint8_t addr7;
    float   lux_per_count;  /**< Scale from ALS counts to lux (set at init). */
} veml7700_dev_t;

/** Configure ALS gain/integration and cache @c lux_per_count. */
int veml7700_init(veml7700_dev_t *dev, const sentinel_i2c_ops_t *i2c,
                  const sentinel_time_ops_t *time, uint8_t addr7);
/** Read ALS and convert to integer lux. */
int veml7700_read(veml7700_dev_t *dev, veml7700_sample_t *out);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_VEML7700_H */
