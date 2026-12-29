/**
 * @file st7735.c
 * @brief ST7735 SPI TFT portable core + tiny 5x7 font helper.
 */
#include "sentinel/drivers/st7735.h"

#include <string.h>

/* Minimal 5x7 font for ASCII 32–90 (space–Z); lowercase mapped to upper. */
static const uint8_t font5x7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, /* space */
    {0x00,0x00,0x5F,0x00,0x00}, /* ! */
    {0x00,0x07,0x00,0x07,0x00},
    {0x14,0x7F,0x14,0x7F,0x14},
    {0x24,0x2A,0x7F,0x2A,0x12},
    {0x23,0x13,0x08,0x64,0x62},
    {0x36,0x49,0x55,0x22,0x50},
    {0x00,0x05,0x03,0x00,0x00},
    {0x00,0x1C,0x22,0x41,0x00},
    {0x00,0x41,0x22,0x1C,0x00},
    {0x08,0x2A,0x1C,0x2A,0x08},
    {0x08,0x08,0x3E,0x08,0x08},
    {0x00,0x50,0x30,0x00,0x00},
    {0x08,0x08,0x08,0x08,0x08},
    {0x00,0x60,0x60,0x00,0x00},
    {0x20,0x10,0x08,0x04,0x02},
    {0x3E,0x51,0x49,0x45,0x3E}, /* 0 */
    {0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46},
    {0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10},
    {0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30},
    {0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},
    {0x06,0x49,0x49,0x29,0x1E}, /* 9 */
    {0x00,0x36,0x36,0x00,0x00},
    {0x00,0x56,0x36,0x00,0x00},
    {0x00,0x08,0x14,0x22,0x41},
    {0x14,0x14,0x14,0x14,0x14},
    {0x41,0x22,0x14,0x08,0x00},
    {0x02,0x01,0x51,0x09,0x06},
    {0x32,0x49,0x79,0x41,0x3E},
    {0x7E,0x11,0x11,0x11,0x7E}, /* A */
    {0x7F,0x49,0x49,0x49,0x36},
    {0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C},
    {0x7F,0x49,0x49,0x49,0x41},
    {0x7F,0x09,0x09,0x01,0x01},
    {0x3E,0x41,0x41,0x51,0x32},
    {0x7F,0x08,0x08,0x08,0x7F},
    {0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01},
    {0x7F,0x08,0x14,0x22,0x41},
    {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x04,0x02,0x7F},
    {0x7F,0x04,0x08,0x10,0x7F},
    {0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06},
    {0x3E,0x41,0x51,0x21,0x5E},
    {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31},
    {0x01,0x01,0x7F,0x01,0x01},
    {0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F},
    {0x7F,0x20,0x18,0x20,0x7F},
    {0x63,0x14,0x08,0x14,0x63},
    {0x03,0x04,0x78,0x04,0x03},
    {0x61,0x51,0x49,0x45,0x43}, /* Z */
};

static void delay(st7735_dev_t *dev, uint32_t ms)
{
    if (dev->time != NULL && dev->time->delay_ms != NULL) {
        dev->time->delay_ms(dev->time->ctx, ms);
    }
}

static int write_cmd(st7735_dev_t *dev, uint8_t cmd)
{
    if (dev->dc != NULL) {
        (void)dev->dc->set(dev->dc->ctx, false);
    }
    if (dev->spi->cs_set != NULL) {
        dev->spi->cs_set(dev->spi->ctx, true);
    }
    {
        int rc = dev->spi->write(dev->spi->ctx, &cmd, 1u);
        if (dev->spi->cs_set != NULL) {
            dev->spi->cs_set(dev->spi->ctx, false);
        }
        return rc;
    }
}

static int write_data(st7735_dev_t *dev, const uint8_t *data, size_t len)
{
    if (dev->dc != NULL) {
        (void)dev->dc->set(dev->dc->ctx, true);
    }
    if (dev->spi->cs_set != NULL) {
        dev->spi->cs_set(dev->spi->ctx, true);
    }
    {
        int rc = dev->spi->write(dev->spi->ctx, data, len);
        if (dev->spi->cs_set != NULL) {
            dev->spi->cs_set(dev->spi->ctx, false);
        }
        return rc;
    }
}

static int set_window(st7735_dev_t *dev, uint16_t x0, uint16_t y0,
                      uint16_t x1, uint16_t y1)
{
    uint8_t buf[4];
    if (write_cmd(dev, 0x2Au) != 0) { /* CASET */
        return -1;
    }
    buf[0] = (uint8_t)(x0 >> 8); buf[1] = (uint8_t)x0;
    buf[2] = (uint8_t)(x1 >> 8); buf[3] = (uint8_t)x1;
    if (write_data(dev, buf, 4u) != 0) {
        return -2;
    }
    if (write_cmd(dev, 0x2Bu) != 0) { /* RASET */
        return -3;
    }
    buf[0] = (uint8_t)(y0 >> 8); buf[1] = (uint8_t)y0;
    buf[2] = (uint8_t)(y1 >> 8); buf[3] = (uint8_t)y1;
    if (write_data(dev, buf, 4u) != 0) {
        return -4;
    }
    return write_cmd(dev, 0x2Cu); /* RAMWR */
}

int st7735_init(st7735_dev_t *dev,
                const sentinel_spi_ops_t *spi,
                const sentinel_gpio_ops_t *dc,
                const sentinel_gpio_ops_t *rst,
                const sentinel_time_ops_t *time,
                uint16_t width, uint16_t height)
{
    if (dev == NULL || spi == NULL || spi->write == NULL) {
        return -1;
    }
    memset(dev, 0, sizeof(*dev));
    dev->spi = spi;
    dev->dc = dc;
    dev->rst = rst;
    dev->time = time;
    dev->width = (width != 0u) ? width : 128u;
    dev->height = (height != 0u) ? height : 160u;

    if (rst != NULL && rst->set != NULL) {
        (void)rst->set(rst->ctx, false);
        delay(dev, 10u);
        (void)rst->set(rst->ctx, true);
        delay(dev, 120u);
    }

    if (write_cmd(dev, 0x01u) != 0) { /* SWRESET */
        return -2;
    }
    delay(dev, 150u);
    if (write_cmd(dev, 0x11u) != 0) { /* SLPOUT */
        return -3;
    }
    delay(dev, 120u);
    if (write_cmd(dev, 0x29u) != 0) { /* DISPON */
        return -4;
    }
    return 0;
}

int st7735_fill(st7735_dev_t *dev, uint16_t rgb565)
{
    uint16_t x, y;
    uint8_t px[2];

    if (dev == NULL) {
        return -1;
    }
    if (set_window(dev, 0, 0, (uint16_t)(dev->width - 1u),
                   (uint16_t)(dev->height - 1u)) != 0) {
        return -2;
    }
    px[0] = (uint8_t)(rgb565 >> 8);
    px[1] = (uint8_t)(rgb565 & 0xFFu);
    for (y = 0; y < dev->height; y++) {
        for (x = 0; x < dev->width; x++) {
            if (write_data(dev, px, 2u) != 0) {
                return -3;
            }
        }
    }
    return 0;
}

int st7735_draw_pixel(st7735_dev_t *dev, uint16_t x, uint16_t y, uint16_t rgb565)
{
    uint8_t px[2];
    if (dev == NULL || x >= dev->width || y >= dev->height) {
        return -1;
    }
    if (set_window(dev, x, y, x, y) != 0) {
        return -2;
    }
    px[0] = (uint8_t)(rgb565 >> 8);
    px[1] = (uint8_t)(rgb565 & 0xFFu);
    return write_data(dev, px, 2u);
}

int st7735_draw_char(st7735_dev_t *dev, uint16_t x, uint16_t y,
                     char c, uint16_t fg, uint16_t bg)
{
    unsigned idx;
    unsigned col, row;

    if (dev == NULL) {
        return -1;
    }
    if (c >= 'a' && c <= 'z') {
        c = (char)(c - 32);
    }
    if (c < 32 || c > 'Z') {
        c = '?';
    }
    idx = (unsigned)(c - 32);
    if (idx >= (sizeof(font5x7) / sizeof(font5x7[0]))) {
        idx = 0;
    }
    for (col = 0; col < 5u; col++) {
        uint8_t line = font5x7[idx][col];
        for (row = 0; row < 7u; row++) {
            uint16_t color = ((line >> row) & 1u) ? fg : bg;
            if (st7735_draw_pixel(dev, (uint16_t)(x + col),
                                  (uint16_t)(y + row), color) != 0) {
                return -2;
            }
        }
    }
    return 0;
}

int st7735_draw_string(st7735_dev_t *dev, uint16_t x, uint16_t y,
                       const char *s, uint16_t fg, uint16_t bg)
{
    uint16_t cx = x;
    if (dev == NULL || s == NULL) {
        return -1;
    }
    while (*s != '\0') {
        if (st7735_draw_char(dev, cx, y, *s, fg, bg) != 0) {
            return -2;
        }
        cx = (uint16_t)(cx + 6u);
        s++;
    }
    return 0;
}
