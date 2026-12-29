/**
 * @file status_led.c
 * @brief 5-LED pattern engine + USER_BTN factory-reset hold detector.
 */
#include "sentinel/drivers/status_led.h"

#include <string.h>

void status_led_init(status_led_engine_t *e,
                     const sentinel_gpio_ops_t *leds[STATUS_LED_COUNT],
                     const sentinel_gpio_ops_t *user_btn,
                     const sentinel_time_ops_t *time)
{
    unsigned i;
    if (e == NULL) {
        return;
    }
    memset(e, 0, sizeof(*e));
    e->user_btn = user_btn;
    e->time = time;
    e->factory_reset_ms = 5000u;
    for (i = 0; i < STATUS_LED_COUNT; i++) {
        e->led[i] = (leds != NULL) ? leds[i] : NULL;
        e->pattern[i] = STATUS_LED_OFF;
    }
}

void status_led_set(status_led_engine_t *e, status_led_id_t id,
                    status_led_pattern_t pat)
{
    if (e == NULL || id >= STATUS_LED_COUNT) {
        return;
    }
    e->pattern[id] = pat;
    if (pat == STATUS_LED_PULSE && e->time != NULL && e->time->millis != NULL) {
        e->pulse_until[id] = e->time->millis(e->time->ctx) + 100u;
    }
}

static uint32_t now_ms(const status_led_engine_t *e)
{
    if (e->time != NULL && e->time->millis != NULL) {
        return e->time->millis(e->time->ctx);
    }
    return 0;
}

static void drive(const sentinel_gpio_ops_t *g, bool on)
{
    if (g != NULL && g->set != NULL) {
        (void)g->set(g->ctx, on);
    }
}

void status_led_tick(status_led_engine_t *e)
{
    unsigned i;
    uint32_t t;
    if (e == NULL) {
        return;
    }
    t = now_ms(e);
    for (i = 0; i < STATUS_LED_COUNT; i++) {
        bool on = false;
        switch (e->pattern[i]) {
        case STATUS_LED_OFF:
            on = false;
            break;
        case STATUS_LED_ON:
            on = true;
            break;
        case STATUS_LED_BLINK_SLOW:
            on = ((t / 500u) % 2u) == 0u;
            break;
        case STATUS_LED_BLINK_FAST:
            on = ((t / 125u) % 2u) == 0u;
            break;
        case STATUS_LED_PULSE:
            on = (t < e->pulse_until[i]);
            if (!on) {
                e->pattern[i] = STATUS_LED_OFF;
            }
            break;
        default:
            break;
        }
        drive(e->led[i], on);
    }
}

bool status_led_factory_reset_held(status_led_engine_t *e)
{
    bool down = false;
    uint32_t t;

    if (e == NULL || e->user_btn == NULL || e->user_btn->get == NULL) {
        return false;
    }
    if (e->user_btn->get(e->user_btn->ctx, &down) != 0) {
        return false;
    }
    /* active-low: down == false means pressed → invert */
    down = !down;
    t = now_ms(e);

    if (down) {
        if (!e->btn_was_down) {
            e->btn_down_since = t;
            e->btn_was_down = true;
        } else if ((t - e->btn_down_since) >= e->factory_reset_ms) {
            e->btn_was_down = false; /* edge fire once */
            e->btn_down_since = t;
            return true;
        }
    } else {
        e->btn_was_down = false;
    }
    return false;
}
