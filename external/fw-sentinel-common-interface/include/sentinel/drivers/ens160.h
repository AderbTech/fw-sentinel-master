/**
 * @file ens160.h
 * @brief ENS160-BGLM IAQ / AQI / TVOC / eCO2 (I2C 0x52 or 0x53).
 *
 * Used on SH009 Atmo (KiCad BOM). Feed ambient temp/RH via @ref ens160_set_env
 * for compensation when an AHT20 (or similar) is present.
 */
#ifndef SENTINEL_DRIVERS_ENS160_H
#define SENTINEL_DRIVERS_ENS160_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENS160_I2C_ADDR_LOW   0x52u  /**< ADDR pin low. */
#define ENS160_I2C_ADDR_HIGH  0x53u  /**< ADDR pin high. */

/** One IAQ sample. */
typedef struct ens160_sample {
    uint8_t  aqi;        /**< AQI-U index 1–5. */
    uint16_t tvoc_ppb;   /**< Total VOC in ppb. */
    uint16_t eco2_ppm;   /**< Equivalent CO2 in ppm. */
    uint8_t  status;     /**< Device status register snapshot. */
} ens160_sample_t;

typedef struct ens160_dev {
    const sentinel_i2c_ops_t *i2c;
    const sentinel_time_ops_t *time;
    uint8_t addr7;
} ens160_dev_t;

/** @return 0 on success, negative on bus/init error. */
int ens160_init(ens160_dev_t *dev, const sentinel_i2c_ops_t *i2c,
                const sentinel_time_ops_t *time, uint8_t addr7);
/**
 * Provide temperature (°C×100) and RH (%×100) for compensation.
 * @param temp_c100  e.g. 2500 = 25.00 °C
 * @param rh_100     e.g. 4500 = 45.00 %RH
 */
int ens160_set_env(ens160_dev_t *dev, int16_t temp_c100, uint16_t rh_100);
/** Read latest AQI / TVOC / eCO2 into @p out. */
int ens160_read(ens160_dev_t *dev, ens160_sample_t *out);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_ENS160_H */
