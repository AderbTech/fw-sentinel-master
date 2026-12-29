#include "sentinel/drivers/status_led.h"
#include "zephyr_bus.h"

#include <zephyr/drivers/gpio.h>

int status_led_zephyr_bind(status_led_engine_t *e,
                           const struct gpio_dt_spec *leds[STATUS_LED_COUNT],
                           const struct gpio_dt_spec *user_btn,
                           sentinel_gpio_ops_t led_ops[STATUS_LED_COUNT],
                           sentinel_gpio_ops_t *btn_ops,
                           sentinel_time_ops_t *time_ops)
{
    const sentinel_gpio_ops_t *led_ptrs[STATUS_LED_COUNT];
    unsigned i;

    if (e == NULL || leds == NULL || led_ops == NULL || time_ops == NULL) {
        return -1;
    }
    sentinel_zephyr_time_ops_init(time_ops);
    for (i = 0; i < STATUS_LED_COUNT; i++) {
        if (leds[i] != NULL) {
            sentinel_zephyr_gpio_ops_init(&led_ops[i], leds[i]);
            led_ptrs[i] = &led_ops[i];
        } else {
            led_ptrs[i] = NULL;
        }
    }
    if (user_btn != NULL && btn_ops != NULL) {
        sentinel_zephyr_gpio_ops_init(btn_ops, user_btn);
    }
    status_led_init(e, led_ptrs, (user_btn != NULL) ? btn_ops : NULL, time_ops);
    return 0;
}
