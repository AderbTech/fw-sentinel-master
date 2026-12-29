/**
 * @file ics43434.c
 * @brief ICS-43434 RMS → 0.1 dB SPL with Workbench calibration (DEC-154).
 */
#include "sentinel/drivers/ics43434.h"

#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void ics43434_init(ics43434_dev_t *dev)
{
    if (dev == NULL) {
        return;
    }
    memset(dev, 0, sizeof(*dev));
    dev->cal.offset_dB10 = 0;
    dev->cal.gain_q88 = 0x0100u; /* 1.0 */
}

void ics43434_set_cal(ics43434_dev_t *dev, int16_t offset_dB10, uint16_t gain_q88)
{
    if (dev == NULL) {
        return;
    }
    if (gain_q88 == 0u) {
        gain_q88 = 0x0100u;
    }
    dev->cal.offset_dB10 = offset_dB10;
    dev->cal.gain_q88 = gain_q88;
}

uint16_t ics43434_apply_cal(const ics43434_cal_t *cal, int32_t raw_dB10)
{
    int32_t v;
    if (cal == NULL) {
        if (raw_dB10 < 0) {
            return 0;
        }
        return (uint16_t)raw_dB10;
    }
    /* gain_q88 / 256 * raw + offset */
    v = (raw_dB10 * (int32_t)cal->gain_q88) / 256;
    v += (int32_t)cal->offset_dB10;
    if (v < 0) {
        v = 0;
    }
    if (v > 65535) {
        v = 65535;
    }
    return (uint16_t)v;
}

int ics43434_rms_dB10(const ics43434_dev_t *dev,
                      const int32_t *samples, size_t count,
                      uint16_t *out_dB10)
{
    double sum_sq = 0.0;
    double rms;
    double dbfs;
    int32_t raw_dB10;
    size_t i;

    if (dev == NULL || samples == NULL || out_dB10 == NULL || count == 0u) {
        return -1;
    }

    for (i = 0; i < count; i++) {
        /* Sign-extend 24-bit if needed is caller's job; treat as full int32 */
        double s = (double)samples[i];
        sum_sq += s * s;
    }
    rms = sqrt(sum_sq / (double)count);
    if (rms < 1.0) {
        rms = 1.0;
    }

    /* Full-scale 24-bit peak ≈ 8388607 → 0 dBFS reference */
    dbfs = 20.0 * log10(rms / 8388607.0);

    /* Map dBFS to approximate SPL: 0 dBFS ≈ 120 dB SPL for ICS-43434 class
     * MEMS (calibration absorbs absolute accuracy). */
    raw_dB10 = (int32_t)((dbfs + 120.0) * 10.0 + 0.5);
    *out_dB10 = ics43434_apply_cal(&dev->cal, raw_dB10);
    return 0;
}
