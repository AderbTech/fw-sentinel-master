#include "mock_bus.h"

#include <string.h>
#include <stdio.h>

/* ---- time ---------------------------------------------------------------- */

static uint32_t mock_millis(void *ctx)
{
    return ((mock_time_t *)ctx)->now_ms;
}

static void mock_delay(void *ctx, uint32_t ms)
{
    ((mock_time_t *)ctx)->now_ms += ms;
}

void mock_time_init(mock_time_t *t)
{
    memset(t, 0, sizeof(*t));
    t->ops.millis = mock_millis;
    t->ops.delay_ms = mock_delay;
    t->ops.ctx = t;
}

void mock_time_advance(mock_time_t *t, uint32_t ms)
{
    t->now_ms += ms;
}

/* ---- gpio ---------------------------------------------------------------- */

static int mock_gpio_set(void *ctx, bool level)
{
    ((mock_gpio_t *)ctx)->level = level;
    return 0;
}

static int mock_gpio_get(void *ctx, bool *level)
{
    *level = ((mock_gpio_t *)ctx)->level;
    return 0;
}

void mock_gpio_init(mock_gpio_t *g, bool initial)
{
    memset(g, 0, sizeof(*g));
    g->level = initial;
    g->ops.set = mock_gpio_set;
    g->ops.get = mock_gpio_get;
    g->ops.ctx = g;
}

/* ---- uart ---------------------------------------------------------------- */

static int mock_uart_write(void *ctx, const uint8_t *data, size_t len)
{
    mock_uart_t *u = ctx;
    if (len > MOCK_UART_CAP) {
        len = MOCK_UART_CAP;
    }
    memcpy(u->last_tx, data, len);
    u->last_tx_len = len;
    return 0;
}

static int mock_uart_read(void *ctx, uint8_t *data, size_t cap, uint32_t timeout_ms)
{
    mock_uart_t *u = ctx;
    size_t avail;
    size_t n;
    (void)timeout_ms;
    if (u->rx_pos >= u->rx_len) {
        return 0;
    }
    avail = u->rx_len - u->rx_pos;
    n = (avail < cap) ? avail : cap;
    memcpy(data, &u->rx[u->rx_pos], n);
    u->rx_pos += n;
    return (int)n;
}

void mock_uart_init(mock_uart_t *u)
{
    memset(u, 0, sizeof(*u));
    u->ops.write = mock_uart_write;
    u->ops.read = mock_uart_read;
    u->ops.ctx = u;
}

void mock_uart_push_rx(mock_uart_t *u, const uint8_t *data, size_t len)
{
    if (u->rx_len + len > MOCK_UART_CAP) {
        return;
    }
    memcpy(&u->rx[u->rx_len], data, len);
    u->rx_len += len;
}

void mock_uart_clear(mock_uart_t *u)
{
    u->rx_len = 0;
    u->rx_pos = 0;
    u->last_tx_len = 0;
}

/* ---- i2c ----------------------------------------------------------------- */

static mock_i2c_dev_t *find_dev(mock_i2c_t *bus, uint8_t addr7)
{
    size_t i;
    for (i = 0; i < bus->ndev; i++) {
        if (bus->devices[i].addr7 == addr7) {
            return &bus->devices[i];
        }
    }
    return NULL;
}

static int mock_i2c_write(void *ctx, uint8_t addr7, const uint8_t *data, size_t len)
{
    mock_i2c_t *bus = ctx;
    mock_i2c_dev_t *dev = find_dev(bus, addr7);
    if (dev == NULL || len == 0u) {
        return -1;
    }
    dev->last_reg = data[0];
    dev->has_reg = true;
    if (len > 1u) {
        size_t n = len - 1u;
        if ((size_t)dev->last_reg + n > MOCK_I2C_REG_MAX) {
            n = MOCK_I2C_REG_MAX - dev->last_reg;
        }
        memcpy(&dev->regs[dev->last_reg], &data[1], n);
    }
    return 0;
}

static int mock_i2c_read(void *ctx, uint8_t addr7, uint8_t *data, size_t len)
{
    mock_i2c_t *bus = ctx;
    mock_i2c_dev_t *dev = find_dev(bus, addr7);
    /* Plain reads (e.g. AHT20) return the measurement window at regs[0]. */
    if (dev == NULL || len > MOCK_I2C_REG_MAX) {
        return -1;
    }
    memcpy(data, &dev->regs[0], len);
    return 0;
}

static int mock_i2c_write_read(void *ctx, uint8_t addr7,
                               const uint8_t *w, size_t wlen,
                               uint8_t *r, size_t rlen)
{
    mock_i2c_t *bus = ctx;
    mock_i2c_dev_t *dev = find_dev(bus, addr7);
    if (dev == NULL || wlen < 1u) {
        return -1;
    }
    dev->last_reg = w[0];
    dev->has_reg = true;
    if ((size_t)dev->last_reg + rlen > MOCK_I2C_REG_MAX) {
        return -1;
    }
    memcpy(r, &dev->regs[dev->last_reg], rlen);
    return 0;
}

void mock_i2c_init(mock_i2c_t *bus)
{
    memset(bus, 0, sizeof(*bus));
    bus->ops.write = mock_i2c_write;
    bus->ops.read = mock_i2c_read;
    bus->ops.write_read = mock_i2c_write_read;
    bus->ops.ctx = bus;
}

mock_i2c_dev_t *mock_i2c_add(mock_i2c_t *bus, uint8_t addr7)
{
    mock_i2c_dev_t *d;
    if (bus->ndev >= 8u) {
        return NULL;
    }
    d = &bus->devices[bus->ndev++];
    memset(d, 0, sizeof(*d));
    d->addr7 = addr7;
    return d;
}

void mock_i2c_set_reg(mock_i2c_dev_t *dev, uint8_t reg, const uint8_t *data, size_t len)
{
    if (dev == NULL || (size_t)reg + len > MOCK_I2C_REG_MAX) {
        return;
    }
    memcpy(&dev->regs[reg], data, len);
}

/* ---- spi ----------------------------------------------------------------- */

static int mock_spi_write(void *ctx, const uint8_t *tx, size_t len)
{
    mock_spi_t *s = ctx;
    if (len > sizeof(s->last_tx)) {
        len = sizeof(s->last_tx);
    }
    memcpy(s->last_tx, tx, len);
    s->last_tx_len = len;
    return 0;
}

static int mock_spi_xfer(void *ctx, const uint8_t *tx, uint8_t *rx, size_t len)
{
    mock_spi_t *s = ctx;
    (void)mock_spi_write(ctx, tx, len);
    if (rx != NULL && s->next_rx_len >= len) {
        memcpy(rx, s->next_rx, len);
    } else if (rx != NULL) {
        memset(rx, 0, len);
    }
    return 0;
}

static void mock_spi_cs(void *ctx, bool active)
{
    ((mock_spi_t *)ctx)->cs = active;
}

void mock_spi_init(mock_spi_t *s)
{
    memset(s, 0, sizeof(*s));
    s->ops.write = mock_spi_write;
    s->ops.transceive = mock_spi_xfer;
    s->ops.cs_set = mock_spi_cs;
    s->ops.ctx = s;
}

void mock_spi_set_rx(mock_spi_t *s, const uint8_t *data, size_t len)
{
    if (len > sizeof(s->next_rx)) {
        len = sizeof(s->next_rx);
    }
    memcpy(s->next_rx, data, len);
    s->next_rx_len = len;
}
