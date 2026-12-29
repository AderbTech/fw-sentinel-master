/**
 * @file status_led.h
 * @brief 5-LED pattern engine (RUN, LINK, ACT, CONFIG, FAULT) + USER_BTN hold.
 */
#ifndef SENTINEL_DRIVERS_STATUS_LED_H
#define SENTINEL_DRIVERS_STATUS_LED_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Logical LED index on the five-LED status bar. */
typedef enum status_led_id {
    STATUS_LED_RUN = 0,
    STATUS_LED_LINK,
    STATUS_LED_ACT,
    STATUS_LED_CONFIG,
    STATUS_LED_FAULT,
    STATUS_LED_COUNT
} status_led_id_t;

/** Pattern driven by @ref status_led_tick. */
typedef enum status_led_pattern {
    STATUS_LED_OFF = 0,
    STATUS_LED_ON,
    STATUS_LED_BLINK_SLOW,   /**< ~1 Hz. */
    STATUS_LED_BLINK_FAST,   /**< ~4 Hz. */
    STATUS_LED_PULSE         /**< Single ~100 ms pulse then off. */
} status_led_pattern_t;

typedef struct status_led_engine {
    const sentinel_gpio_ops_t *led[STATUS_LED_COUNT];
    const sentinel_gpio_ops_t *user_btn;  /* active-low assumed */
    const sentinel_time_ops_t *time;
    status_led_pattern_t       pattern[STATUS_LED_COUNT];
    uint32_t                   pulse_until[STATUS_LED_COUNT];
    uint32_t                   btn_down_since;
    bool                       btn_was_down;
    uint32_t                   factory_reset_ms; /* default 5000 */
} status_led_engine_t;

void status_led_init(status_led_engine_t *e,
                     const sentinel_gpio_ops_t *leds[STATUS_LED_COUNT],
                     const sentinel_gpio_ops_t *user_btn,
                     const sentinel_time_ops_t *time);

void status_led_set(status_led_engine_t *e, status_led_id_t id,
                    status_led_pattern_t pat);

/** Call periodically (~10–50 ms). Drives LED GPIOs from patterns. */
void status_led_tick(status_led_engine_t *e);

/**
 * Poll USER_BTN. Returns true once when held for factory_reset_ms
 * (edge-triggered; resets internal timer after fire).
 */
bool status_led_factory_reset_held(status_led_engine_t *e);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_STATUS_LED_H */
