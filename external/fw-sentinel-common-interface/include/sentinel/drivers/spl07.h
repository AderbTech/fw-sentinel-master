/**
 * @file spl07.h
 * @brief SPL07-003 barometric pressure (I2C 0x76 / 0x77).
 *
 * Loads PROM coefficients at init. Pressure feeds SH009 GET_TELEMETRY D8–D10
 * (u24 Pa).
 */
#ifndef SENTINEL_DRIVERS_SPL07_H
#define SENTINEL_DRIVERS_SPL07_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SPL07_I2C_ADDR_LOW    0x76u
#define SPL07_I2C_ADDR_HIGH   0x77u

typedef struct spl07_sample {
    uint32_t pressure_pa;  /**< Compensated pressure in pascals. */
    int16_t  temp_c10;     /**< Compensated temperature in 0.1 °C. */
} spl07_sample_t;

typedef struct spl07_dev {
    const sentinel_i2c_ops_t *i2c;
    const sentinel_time_ops_t *time;
    uint8_t addr7;
    /** Calibration coefficients loaded from PROM at @ref spl07_init. */
    int16_t c0, c1;
    int32_t c00, c10, c01, c11, c20, c21, c30;
} spl07_dev_t;

/**
 * Initialise and read calibration PROM into @p dev.
 * @return 0 on success, negative on error.
 */
int spl07_init(spl07_dev_t *dev, const sentinel_i2c_ops_t *i2c,
               const sentinel_time_ops_t *time, uint8_t addr7);
/** Trigger conversion and return compensated pressure/temperature. */
int spl07_measure(spl07_dev_t *dev, spl07_sample_t *out);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_SPL07_H */
