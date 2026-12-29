/**
 * @file zephyr_bus.c
 * @brief Zephyr DT-spec → portable bus ops binders.
 *
 * Compiled only when ZEPHYR_BASE is defined (module mode).
 */
#include "zephyr_bus.h"

#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>

typedef struct {
    const struct i2c_dt_spec *spec;
} i2c_ctx_t;

typedef struct {
    const struct spi_dt_spec *spec;
} spi_ctx_t;

typedef struct {
    const struct gpio_dt_spec *spec;
} gpio_ctx_t;

typedef struct {
    const struct device *uart;
} uart_ctx_t;

/* Note: adapters store ctx pointer as the DT spec itself via opaque cast
 * through a small static table keyed by init order — for simplicity we
 * embed the spec pointer directly in ops->ctx. */

static int i2c_write_fn(void *ctx, uint8_t addr7, const uint8_t *data, size_t len)
{
    const struct i2c_dt_spec *spec = ctx;
    (void)addr7; /* address is in DT spec; addr7 allows override in portable API */
    return i2c_write_dt(spec, data, len);
}

static int i2c_read_fn(void *ctx, uint8_t addr7, uint8_t *data, size_t len)
{
    const struct i2c_dt_spec *spec = ctx;
    (void)addr7;
    return i2c_read_dt(spec, data, len);
}

static int i2c_write_read_fn(void *ctx, uint8_t addr7,
                             const uint8_t *w, size_t wlen,
                             uint8_t *r, size_t rlen)
{
    const struct i2c_dt_spec *spec = ctx;
    (void)addr7;
    return i2c_write_read_dt(spec, w, wlen, r, rlen);
}

int sentinel_zephyr_i2c_ops_init(sentinel_i2c_ops_t *ops,
                                 const struct i2c_dt_spec *spec)
{
    if (ops == NULL || spec == NULL) {
        return -1;
    }
    ops->write = i2c_write_fn;
    ops->read = i2c_read_fn;
    ops->write_read = i2c_write_read_fn;
    ops->ctx = (void *)spec;
    return 0;
}

static int spi_write_fn(void *ctx, const uint8_t *tx, size_t len)
{
    const struct spi_dt_spec *spec = ctx;
    const struct spi_buf buf = { .buf = (void *)tx, .len = len };
    const struct spi_buf_set set = { .buffers = &buf, .count = 1 };
    return spi_write_dt(spec, &set);
}

static int spi_transceive_fn(void *ctx, const uint8_t *tx, uint8_t *rx, size_t len)
{
    const struct spi_dt_spec *spec = ctx;
    const struct spi_buf txb = { .buf = (void *)tx, .len = len };
    const struct spi_buf rxb = { .buf = rx, .len = len };
    const struct spi_buf_set txs = { .buffers = &txb, .count = 1 };
    const struct spi_buf_set rxs = { .buffers = &rxb, .count = 1 };
    return spi_transceive_dt(spec, &txs, &rxs);
}

static void spi_cs_set_fn(void *ctx, bool active)
{
    (void)ctx;
    (void)active;
    /* CS handled by spi_dt_spec / spi_cs_control */
}

int sentinel_zephyr_spi_ops_init(sentinel_spi_ops_t *ops,
                                 const struct spi_dt_spec *spec)
{
    if (ops == NULL || spec == NULL) {
        return -1;
    }
    ops->write = spi_write_fn;
    ops->transceive = spi_transceive_fn;
    ops->cs_set = spi_cs_set_fn;
    ops->ctx = (void *)spec;
    return 0;
}

static int gpio_set_fn(void *ctx, bool level)
{
    const struct gpio_dt_spec *spec = ctx;
    return gpio_pin_set_dt(spec, level ? 1 : 0);
}

static int gpio_get_fn(void *ctx, bool *level)
{
    const struct gpio_dt_spec *spec = ctx;
    int v = gpio_pin_get_dt(spec);
    if (v < 0) {
        return v;
    }
    *level = (v != 0);
    return 0;
}

int sentinel_zephyr_gpio_ops_init(sentinel_gpio_ops_t *ops,
                                  const struct gpio_dt_spec *spec)
{
    if (ops == NULL || spec == NULL) {
        return -1;
    }
    ops->set = gpio_set_fn;
    ops->get = gpio_get_fn;
    ops->ctx = (void *)spec;
    return 0;
}

static int uart_write_fn(void *ctx, const uint8_t *data, size_t len)
{
    const struct device *uart = ctx;
    size_t i;
    for (i = 0; i < len; i++) {
        uart_poll_out(uart, data[i]);
    }
    return 0;
}

static int uart_read_fn(void *ctx, uint8_t *data, size_t cap, uint32_t timeout_ms)
{
    const struct device *uart = ctx;
    size_t got = 0;
    int64_t end = k_uptime_get() + (int64_t)timeout_ms;
    while (got < cap && k_uptime_get() < end) {
        unsigned char c;
        if (uart_poll_in(uart, &c) == 0) {
            data[got++] = c;
        } else {
            k_msleep(1);
        }
    }
    return (int)got;
}

int sentinel_zephyr_uart_ops_init(sentinel_uart_ops_t *ops,
                                  const struct device *uart)
{
    if (ops == NULL || uart == NULL) {
        return -1;
    }
    ops->write = uart_write_fn;
    ops->read = uart_read_fn;
    ops->ctx = (void *)uart;
    return 0;
}

static uint32_t zephyr_millis(void *ctx)
{
    (void)ctx;
    return k_uptime_get_32();
}

static void zephyr_delay_ms(void *ctx, uint32_t ms)
{
    (void)ctx;
    k_msleep(ms);
}

void sentinel_zephyr_time_ops_init(sentinel_time_ops_t *ops)
{
    if (ops == NULL) {
        return;
    }
    ops->millis = zephyr_millis;
    ops->delay_ms = zephyr_delay_ms;
    ops->ctx = NULL;
}
