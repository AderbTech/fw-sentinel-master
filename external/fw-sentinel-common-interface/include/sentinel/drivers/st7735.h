/**
 * @file st7735.h
 * @brief ST7735 1.8"/1.9" SPI TFT — simple text/status helper (SH009).
 *
 * Colours are RGB565. Requires SPI ops, DC GPIO, optional RST, and time ops
 * for reset delays.
 */
#ifndef SENTINEL_DRIVERS_ST7735_H
#define SENTINEL_DRIVERS_ST7735_H

#include "sentinel/drivers/bus_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct st7735_dev {
    const sentinel_spi_ops_t *spi;
    const sentinel_gpio_ops_t *dc;    /**< Data/command select. */
    const sentinel_gpio_ops_t *rst;   /**< Optional hardware reset (may be NULL). */
    const sentinel_time_ops_t *time;
    uint16_t width;
    uint16_t height;
} st7735_dev_t;

/**
 * Soft-reset, set MADCTL / COLMOD, clear to black.
 * @param width  Panel width in pixels (e.g. 128).
 * @param height Panel height in pixels (e.g. 160).
 */
int st7735_init(st7735_dev_t *dev,
                const sentinel_spi_ops_t *spi,
                const sentinel_gpio_ops_t *dc,
                const sentinel_gpio_ops_t *rst,
                const sentinel_time_ops_t *time,
                uint16_t width, uint16_t height);

/** Fill the entire panel with @p rgb565. */
int st7735_fill(st7735_dev_t *dev, uint16_t rgb565);
int st7735_draw_pixel(st7735_dev_t *dev, uint16_t x, uint16_t y, uint16_t rgb565);
/** Draw a 5×7 ASCII glyph at (@p x, @p y). */
int st7735_draw_char(st7735_dev_t *dev, uint16_t x, uint16_t y,
                     char c, uint16_t fg, uint16_t bg);
/** Draw a NUL-terminated string with 5×7 glyphs. */
int st7735_draw_string(st7735_dev_t *dev, uint16_t x, uint16_t y,
                       const char *s, uint16_t fg, uint16_t bg);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_ST7735_H */
