/**
 * @file zephyr_bus.h
 * @brief Zephyr DT-spec → sentinel_*_ops_t binders and per-driver bind helpers.
 *
 * Available when the module is built with ZEPHYR_BASE. Include path is added
 * automatically via the module CMake (`zephyr/adapters`).
 */
#ifndef SENTINEL_ZEPHYR_BUS_H
#define SENTINEL_ZEPHYR_BUS_H

#include "sentinel/drivers/bus_ops.h"
#include "sentinel/drivers/aht20.h"
#include "sentinel/drivers/ens160.h"
#include "sentinel/drivers/spl07.h"
#include "sentinel/drivers/veml7700.h"
#include "sentinel/drivers/ics43434.h"
#include "sentinel/drivers/st7735.h"
#include "sentinel/drivers/rs485_transport.h"
#include "sentinel/drivers/status_led.h"

#ifdef __cplusplus
extern "C" {
#endif

struct i2c_dt_spec;
struct spi_dt_spec;
struct gpio_dt_spec;
struct device;

/** Populate @p ops from a Zephyr @c i2c_dt_spec (ctx = spec pointer). */
int sentinel_zephyr_i2c_ops_init(sentinel_i2c_ops_t *ops,
                                 const struct i2c_dt_spec *spec);
/** Populate @p ops from a Zephyr @c spi_dt_spec. */
int sentinel_zephyr_spi_ops_init(sentinel_spi_ops_t *ops,
                                 const struct spi_dt_spec *spec);
/** Populate @p ops from a Zephyr @c gpio_dt_spec. */
int sentinel_zephyr_gpio_ops_init(sentinel_gpio_ops_t *ops,
                                  const struct gpio_dt_spec *spec);
/** Populate @p ops from a Zephyr UART device. */
int sentinel_zephyr_uart_ops_init(sentinel_uart_ops_t *ops,
                                  const struct device *uart);
/** Populate @p ops with @c k_uptime_get_32 / @c k_msleep. */
void sentinel_zephyr_time_ops_init(sentinel_time_ops_t *ops);

/* ---- Per-driver bind helpers (compile when CONFIG_SENTINEL_DRV_* is set) -- */

int aht20_zephyr_bind(aht20_dev_t *dev, const struct i2c_dt_spec *spec,
                      sentinel_i2c_ops_t *ops_storage,
                      sentinel_time_ops_t *time_storage);
int ens160_zephyr_bind(ens160_dev_t *dev, const struct i2c_dt_spec *spec,
                       sentinel_i2c_ops_t *ops_storage,
                       sentinel_time_ops_t *time_storage);
int spl07_zephyr_bind(spl07_dev_t *dev, const struct i2c_dt_spec *spec,
                      sentinel_i2c_ops_t *ops_storage,
                      sentinel_time_ops_t *time_storage);
int veml7700_zephyr_bind(veml7700_dev_t *dev, const struct i2c_dt_spec *spec,
                         sentinel_i2c_ops_t *ops_storage,
                         sentinel_time_ops_t *time_storage);
int ics43434_zephyr_bind(ics43434_dev_t *dev, int16_t offset_dB10,
                         uint16_t gain_q88);
int st7735_zephyr_bind(st7735_dev_t *dev,
                       const struct spi_dt_spec *spi,
                       const struct gpio_dt_spec *dc,
                       const struct gpio_dt_spec *rst,
                       sentinel_spi_ops_t *spi_ops,
                       sentinel_gpio_ops_t *dc_ops,
                       sentinel_gpio_ops_t *rst_ops,
                       sentinel_time_ops_t *time_ops,
                       uint16_t width, uint16_t height);
int rs485_zephyr_bind(rs485_transport_t *t,
                      const struct device *uart,
                      const struct gpio_dt_spec *de,
                      sentinel_uart_ops_t *uart_ops,
                      sentinel_gpio_ops_t *de_ops,
                      sentinel_time_ops_t *time_ops);
int status_led_zephyr_bind(status_led_engine_t *e,
                           const struct gpio_dt_spec *leds[STATUS_LED_COUNT],
                           const struct gpio_dt_spec *user_btn,
                           sentinel_gpio_ops_t led_ops[STATUS_LED_COUNT],
                           sentinel_gpio_ops_t *btn_ops,
                           sentinel_time_ops_t *time_ops);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_ZEPHYR_BUS_H */
