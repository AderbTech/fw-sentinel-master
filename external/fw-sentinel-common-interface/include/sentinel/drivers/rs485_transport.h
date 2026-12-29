/**
 * @file rs485_transport.h
 * @brief Half-duplex RS-485 DE/RE framing helper with 15 ms timeout tracking.
 */
#ifndef SENTINEL_DRIVERS_RS485_TRANSPORT_H
#define SENTINEL_DRIVERS_RS485_TRANSPORT_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Half-duplex RS-485 handle (UART + DE + timeout tracking). */
typedef struct rs485_transport {
    const sentinel_uart_ops_t *uart;
    const sentinel_gpio_ops_t *de;     /**< Driver enable (high = TX). */
    const sentinel_time_ops_t *time;
    uint32_t                   timeout_ms; /**< Default 15 ms. */
    uint32_t                   last_tx_ms;
    uint32_t                   last_rx_ms;
} rs485_transport_t;

/** Bind UART/DE/time ops; timeout defaults to 15 ms. */
void rs485_init(rs485_transport_t *t,
                const sentinel_uart_ops_t *uart,
                const sentinel_gpio_ops_t *de,
                const sentinel_time_ops_t *time);

/** Override RX idle timeout used by @ref rs485_rx_timed_out. */
void rs485_set_timeout(rs485_transport_t *t, uint32_t timeout_ms);

/** Drive DE high, TX, then DE low. */
int rs485_tx(rs485_transport_t *t, const uint8_t *data, size_t len);

/** RX with configured timeout. Updates last_rx_ms on success. */
int rs485_rx(rs485_transport_t *t, uint8_t *buf, size_t cap);

/** Milliseconds since last successful RX (or init). */
uint32_t rs485_ms_since_rx(const rs485_transport_t *t);

/** True if no RX within timeout_ms. */
bool rs485_rx_timed_out(const rs485_transport_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_RS485_TRANSPORT_H */
