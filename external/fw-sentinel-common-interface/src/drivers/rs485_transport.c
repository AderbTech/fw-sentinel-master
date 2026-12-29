/**
 * @file rs485_transport.c
 * @brief Half-duplex RS-485 DE/RE framing helper.
 */
#include "sentinel/drivers/rs485_transport.h"

#include <string.h>

#define RS485_DEFAULT_TIMEOUT_MS 15u

void rs485_init(rs485_transport_t *t,
                const sentinel_uart_ops_t *uart,
                const sentinel_gpio_ops_t *de,
                const sentinel_time_ops_t *time)
{
    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
    t->uart = uart;
    t->de = de;
    t->time = time;
    t->timeout_ms = RS485_DEFAULT_TIMEOUT_MS;
}

void rs485_set_timeout(rs485_transport_t *t, uint32_t timeout_ms)
{
    if (t == NULL) {
        return;
    }
    t->timeout_ms = timeout_ms;
}

static uint32_t now_ms(const rs485_transport_t *t)
{
    if (t->time != NULL && t->time->millis != NULL) {
        return t->time->millis(t->time->ctx);
    }
    return 0;
}

int rs485_tx(rs485_transport_t *t, const uint8_t *data, size_t len)
{
    int rc;
    if (t == NULL || t->uart == NULL || t->uart->write == NULL || data == NULL) {
        return -1;
    }
    if (t->de != NULL && t->de->set != NULL) {
        (void)t->de->set(t->de->ctx, true);
    }
    rc = t->uart->write(t->uart->ctx, data, len);
    if (t->de != NULL && t->de->set != NULL) {
        (void)t->de->set(t->de->ctx, false);
    }
    t->last_tx_ms = now_ms(t);
    return rc;
}

int rs485_rx(rs485_transport_t *t, uint8_t *buf, size_t cap)
{
    int n;
    if (t == NULL || t->uart == NULL || t->uart->read == NULL || buf == NULL) {
        return -1;
    }
    n = t->uart->read(t->uart->ctx, buf, cap, t->timeout_ms);
    if (n > 0) {
        t->last_rx_ms = now_ms(t);
    }
    return n;
}

uint32_t rs485_ms_since_rx(const rs485_transport_t *t)
{
    if (t == NULL) {
        return 0;
    }
    return now_ms(t) - t->last_rx_ms;
}

bool rs485_rx_timed_out(const rs485_transport_t *t)
{
    if (t == NULL) {
        return true;
    }
    return rs485_ms_since_rx(t) >= t->timeout_ms;
}
