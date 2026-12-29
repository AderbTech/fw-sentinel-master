#include "sentinel/drivers/st7735.h"
#include "zephyr_bus.h"

#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>

int st7735_zephyr_bind(st7735_dev_t *dev,
                       const struct spi_dt_spec *spi,
                       const struct gpio_dt_spec *dc,
                       const struct gpio_dt_spec *rst,
                       sentinel_spi_ops_t *spi_ops,
                       sentinel_gpio_ops_t *dc_ops,
                       sentinel_gpio_ops_t *rst_ops,
                       sentinel_time_ops_t *time_ops,
                       uint16_t width, uint16_t height)
{
    if (dev == NULL || spi == NULL || spi_ops == NULL || time_ops == NULL) {
        return -1;
    }
    sentinel_zephyr_spi_ops_init(spi_ops, spi);
    sentinel_zephyr_time_ops_init(time_ops);
    if (dc != NULL && dc_ops != NULL) {
        sentinel_zephyr_gpio_ops_init(dc_ops, dc);
    }
    if (rst != NULL && rst_ops != NULL) {
        sentinel_zephyr_gpio_ops_init(rst_ops, rst);
    }
    return st7735_init(dev, spi_ops,
                       (dc != NULL) ? dc_ops : NULL,
                       (rst != NULL) ? rst_ops : NULL,
                       time_ops, width, height);
}
