/**
 * @file bus_ops.h
 * @brief Tiny function-pointer bus ops for portable C11 drivers.
 *
 * Zephyr adapters in @c zephyr/adapters/ bind @c i2c_dt_spec / @c spi_dt_spec /
 * UART / @c gpio_dt_spec to these ops. Bare-metal STM32U375 fills them from HAL.
 * Host CTest supplies mocks. All transfer callbacks return 0 on success.
 */
#ifndef SENTINEL_DRIVERS_BUS_OPS_H
#define SENTINEL_DRIVERS_BUS_OPS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 7-bit I2C master ops. */
typedef struct sentinel_i2c_ops {
    int (*write)(void *ctx, uint8_t addr7, const uint8_t *data, size_t len);
    int (*read)(void *ctx, uint8_t addr7, uint8_t *data, size_t len);
    int (*write_read)(void *ctx, uint8_t addr7,
                      const uint8_t *w, size_t wlen,
                      uint8_t *r, size_t rlen);
    void *ctx;
} sentinel_i2c_ops_t;

/** SPI master ops (caller owns CS via @c cs_set unless wired in @c ctx). */
typedef struct sentinel_spi_ops {
    int (*transceive)(void *ctx, const uint8_t *tx, uint8_t *rx, size_t len);
    int (*write)(void *ctx, const uint8_t *tx, size_t len);
    void (*cs_set)(void *ctx, bool active);
    void *ctx;
} sentinel_spi_ops_t;

/** Blocking UART byte stream. */
typedef struct sentinel_uart_ops {
    int (*write)(void *ctx, const uint8_t *data, size_t len);
    /** @return bytes read, 0 on timeout, negative on error. */
    int (*read)(void *ctx, uint8_t *data, size_t cap, uint32_t timeout_ms);
    void *ctx;
} sentinel_uart_ops_t;

/** Single GPIO line. */
typedef struct sentinel_gpio_ops {
    int (*set)(void *ctx, bool level);
    int (*get)(void *ctx, bool *level);
    void *ctx;
} sentinel_gpio_ops_t;

/** Millisecond tick and delay for timeouts / debounce. */
typedef struct sentinel_time_ops {
    uint32_t (*millis)(void *ctx);
    void (*delay_ms)(void *ctx, uint32_t ms);
    void *ctx;
} sentinel_time_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_BUS_OPS_H */
