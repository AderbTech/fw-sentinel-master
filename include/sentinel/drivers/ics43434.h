/**
 * @file ics43434.h
 * @brief ICS-43434 I2S 24-bit PCM → RMS → 0.1 dB SPL (DEC-154 calibration).
 *
 * Portable core: accepts PCM sample buffers (host supplies I2S DMA).
 * Calibration: sound_dB10 = gain_q88 * raw_dB10 / 256 + offset_dB10.
 */
#ifndef SENTINEL_DRIVERS_ICS43434_H
#define SENTINEL_DRIVERS_ICS43434_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

/** DEC-154 sound calibration (also COMBUS config offset 16). */
typedef struct ics43434_cal {
    int16_t  offset_dB10;  /**< Additive offset in 0.1 dB. */
    uint16_t gain_q88;     /**< Q8.8 gain; 0x0100 = 1.0. */
} ics43434_cal_t;

typedef struct ics43434_dev {
    ics43434_cal_t cal;
} ics43434_dev_t;

/** Reset calibration to identity (offset 0, gain 1.0). */
void ics43434_init(ics43434_dev_t *dev);
/** Update DEC-154 offset/gain used by @ref ics43434_rms_dB10. */
void ics43434_set_cal(ics43434_dev_t *dev, int16_t offset_dB10, uint16_t gain_q88);

/**
 * Compute calibrated 0.1 dB SPL from signed 24-bit PCM samples packed in
 * int32_t (lower 24 bits significant, sign-extended).
 * @return sound level in 0.1 dB SPL, or negative error.
 */
int ics43434_rms_dB10(const ics43434_dev_t *dev,
                      const int32_t *samples, size_t count,
                      uint16_t *out_dB10);

/** Apply calibration to a raw 0.1 dB value. */
uint16_t ics43434_apply_cal(const ics43434_cal_t *cal, int32_t raw_dB10);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_ICS43434_H */
