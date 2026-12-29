#ifndef SENTINEL_TEST_MOCK_BUS_H
#define SENTINEL_TEST_MOCK_BUS_H

#include "sentinel/drivers/bus_ops.h"

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Fake time ----------------------------------------------------------- */

typedef struct mock_time {
    uint32_t now_ms;
    sentinel_time_ops_t ops;
} mock_time_t;

void mock_time_init(mock_time_t *t);
void mock_time_advance(mock_time_t *t, uint32_t ms);

/* ---- Fake GPIO ----------------------------------------------------------- */

typedef struct mock_gpio {
    bool level;
    sentinel_gpio_ops_t ops;
} mock_gpio_t;

void mock_gpio_init(mock_gpio_t *g, bool initial);

/* ---- Fake UART ring (for master/slave loopback) -------------------------- */

#define MOCK_UART_CAP 512

typedef struct mock_uart {
    uint8_t  rx[MOCK_UART_CAP];
    size_t   rx_len;
    size_t   rx_pos;
    uint8_t  last_tx[MOCK_UART_CAP];
    size_t   last_tx_len;
    sentinel_uart_ops_t ops;
} mock_uart_t;

void mock_uart_init(mock_uart_t *u);
void mock_uart_push_rx(mock_uart_t *u, const uint8_t *data, size_t len);
void mock_uart_clear(mock_uart_t *u);

/* ---- Fake I2C register map ----------------------------------------------- */

#define MOCK_I2C_REG_MAX 256

typedef struct mock_i2c_dev {
    uint8_t addr7;
    uint8_t regs[MOCK_I2C_REG_MAX];
    uint8_t last_reg;
    bool    has_reg;
} mock_i2c_dev_t;

typedef struct mock_i2c {
    mock_i2c_dev_t devices[8];
    size_t         ndev;
    sentinel_i2c_ops_t ops;
} mock_i2c_t;

void mock_i2c_init(mock_i2c_t *bus);
mock_i2c_dev_t *mock_i2c_add(mock_i2c_t *bus, uint8_t addr7);
void mock_i2c_set_reg(mock_i2c_dev_t *dev, uint8_t reg, const uint8_t *data, size_t len);

/* ---- Fake SPI capture ---------------------------------------------------- */

typedef struct mock_spi {
    uint8_t  last_tx[512];
    size_t   last_tx_len;
    uint8_t  next_rx[512];
    size_t   next_rx_len;
    bool     cs;
    sentinel_spi_ops_t ops;
} mock_spi_t;

void mock_spi_init(mock_spi_t *s);
void mock_spi_set_rx(mock_spi_t *s, const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_TEST_MOCK_BUS_H */
