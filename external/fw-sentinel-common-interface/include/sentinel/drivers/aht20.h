/**
 * @file aht20.h
 * @brief AHT20 temperature & humidity sensor (I2C 0x38).
 *
 * Portable core used by SH009 Atmo. Bind @c sentinel_i2c_ops_t from Zephyr
 * adapters or bare-metal HAL.
 */
#ifndef SENTINEL_DRIVERS_AHT20_H
#define SENTINEL_DRIVERS_AHT20_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 7-bit I2C address (fixed). */
#define AHT20_I2C_ADDR       0x38u

/** One measurement: temperature and relative humidity. */
typedef struct aht20_sample {
    int16_t  temp_c10;   /**< Temperature in 0.1 °C. */
    uint16_t rh_10;      /**< Relative humidity in 0.1 %RH. */
} aht20_sample_t;

/** Driver instance (ops + address). */
typedef struct aht20_dev {
    const sentinel_i2c_ops_t *i2c;
    const sentinel_time_ops_t *time;
    uint8_t addr7;
} aht20_dev_t;

/**
 * @param dev    Device handle to initialise.
 * @param i2c    I2C ops (required).
 * @param time   Time ops for delays (required for measure).
 * @param addr7  7-bit address; use @c AHT20_I2C_ADDR.
 * @return 0 on success, negative on error.
 */
int aht20_init(aht20_dev_t *dev, const sentinel_i2c_ops_t *i2c,
               const sentinel_time_ops_t *time, uint8_t addr7);
/** Start a measurement (non-blocking relative to the ~80 ms conversion). */
int aht20_trigger(aht20_dev_t *dev);
/** Read a completed conversion into @p out. */
int aht20_read(aht20_dev_t *dev, aht20_sample_t *out);
/** Trigger + wait ~80 ms + read. */
int aht20_measure(aht20_dev_t *dev, aht20_sample_t *out);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_AHT20_H */
