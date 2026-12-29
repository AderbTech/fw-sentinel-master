#include "sentinel/drivers/rs485_transport.h"
#include "zephyr_bus.h"

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

int rs485_zephyr_bind(rs485_transport_t *t,
                      const struct device *uart,
                      const struct gpio_dt_spec *de,
                      sentinel_uart_ops_t *uart_ops,
                      sentinel_gpio_ops_t *de_ops,
                      sentinel_time_ops_t *time_ops)
{
    if (t == NULL || uart == NULL || uart_ops == NULL || time_ops == NULL) {
        return -1;
    }
    sentinel_zephyr_uart_ops_init(uart_ops, uart);
    sentinel_zephyr_time_ops_init(time_ops);
    if (de != NULL && de_ops != NULL) {
        sentinel_zephyr_gpio_ops_init(de_ops, de);
    }
    rs485_init(t, uart_ops, (de != NULL) ? de_ops : NULL, time_ops);
    return 0;
}
