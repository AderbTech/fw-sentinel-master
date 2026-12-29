#include "sentinel/drivers/veml7700.h"
#include "zephyr_bus.h"

#include <zephyr/drivers/i2c.h>

int veml7700_zephyr_bind(veml7700_dev_t *dev, const struct i2c_dt_spec *spec,
                         sentinel_i2c_ops_t *ops_storage,
                         sentinel_time_ops_t *time_storage)
{
    if (dev == NULL || spec == NULL || ops_storage == NULL || time_storage == NULL) {
        return -1;
    }
    sentinel_zephyr_i2c_ops_init(ops_storage, spec);
    sentinel_zephyr_time_ops_init(time_storage);
    return veml7700_init(dev, ops_storage, time_storage, spec->addr);
}
