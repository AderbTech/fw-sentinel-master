#include "sentinel/drivers/ics43434.h"

/* I2S PCM delivery is product-specific; this shim only exposes calibration
 * bind helpers for Zephyr apps that DMA into ics43434_rms_dB10(). */

int ics43434_zephyr_bind(ics43434_dev_t *dev, int16_t offset_dB10, uint16_t gain_q88)
{
    if (dev == NULL) {
        return -1;
    }
    ics43434_init(dev);
    ics43434_set_cal(dev, offset_dB10, gain_q88);
    return 0;
}
