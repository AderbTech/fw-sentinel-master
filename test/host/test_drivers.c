/**
 * Driver unit tests over mock I2C / SPI / UART / GPIO buses.
 */
#include "sentinel/drivers/aht20.h"
#include "sentinel/drivers/ens160.h"
#include "sentinel/drivers/spl07.h"
#include "sentinel/drivers/veml7700.h"
#include "sentinel/drivers/ics43434.h"
#include "sentinel/drivers/st7735.h"
#include "sentinel/drivers/eol_zone.h"
#include "sentinel/drivers/rs485_transport.h"
#include "sentinel/drivers/status_led.h"
#include "mock_bus.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

static int failures;

static void check(const char *name, int cond)
{
    if (!cond) {
        fprintf(stderr, "FAIL %s\n", name);
        failures++;
    } else {
        printf("PASS %s\n", name);
    }
}

static void test_aht20(void)
{
    mock_i2c_t bus;
    mock_time_t time;
    mock_i2c_dev_t *dev;
    aht20_dev_t aht;
    aht20_sample_t sample;
    /* status=0, humidity≈50%, temp≈25°C packed into 20-bit fields */
    /* hum_raw = 50% * 2^20 / 100 = 524288; temp_raw = (25+50)*2^20/200 = 393216 */
    uint8_t raw[6] = {
        0x0C, /* status not busy, calibrated */
        0x80, 0x00, /* hum high */
        0x06,       /* hum low nibble | temp high nibble */
        0x00, 0x00  /* temp mid/low — adjusted below */
    };
    /* Rebuild properly:
     * hum_raw = 524288 = 0x80000 → bytes: [1]=0x80 [2]=0x00 [3]=0x0X
     * temp_raw = 393216 = 0x60000 → [3] low nibble=0x6, [4]=0x00 [5]=0x00
     * So [3] = (hum_low<<4)|temp_high = 0x06
     */
    raw[1] = 0x80; raw[2] = 0x00; raw[3] = 0x06; raw[4] = 0x00; raw[5] = 0x00;

    mock_i2c_init(&bus);
    mock_time_init(&time);
    dev = mock_i2c_add(&bus, AHT20_I2C_ADDR);
    /* After trigger, read starts at last written reg; aht20_read uses raw read
     * without reg pointer — our mock needs has_reg. Seed via a dummy write. */
    mock_i2c_set_reg(dev, 0, raw, 6);
    dev->last_reg = 0;
    dev->has_reg = true;

    check("aht20 init", aht20_init(&aht, &bus.ops, &time.ops, 0) == 0);
    /* re-seed after init writes */
    mock_i2c_set_reg(dev, 0, raw, 6);
    dev->last_reg = 0;
    dev->has_reg = true;
    check("aht20 read", aht20_read(&aht, &sample) == 0);
    check("aht20 rh ~500", sample.rh_10 > 450 && sample.rh_10 < 550);
    check("aht20 temp ~250", sample.temp_c10 > 200 && sample.temp_c10 < 300);
}

static void test_ens160(void)
{
    mock_i2c_t bus;
    mock_time_t time;
    mock_i2c_dev_t *dev;
    ens160_dev_t ens;
    ens160_sample_t sample;
    uint8_t part[2] = {0x60, 0x01};
    uint8_t aqi = 3;
    uint8_t tvoc[2] = {0xE8, 0x03}; /* 1000 */
    uint8_t eco2[2] = {0x90, 0x01}; /* 400 */
    uint8_t st = 0x80;

    mock_i2c_init(&bus);
    mock_time_init(&time);
    dev = mock_i2c_add(&bus, ENS160_I2C_ADDR_LOW);
    mock_i2c_set_reg(dev, 0x00, part, 2);
    mock_i2c_set_reg(dev, 0x20, &st, 1);
    mock_i2c_set_reg(dev, 0x21, &aqi, 1);
    mock_i2c_set_reg(dev, 0x22, tvoc, 2);
    mock_i2c_set_reg(dev, 0x24, eco2, 2);

    check("ens160 init", ens160_init(&ens, &bus.ops, &time.ops, 0) == 0);
    check("ens160 env", ens160_set_env(&ens, 2500, 5000) == 0);
    check("ens160 read", ens160_read(&ens, &sample) == 0);
    check("ens160 aqi", sample.aqi == 3);
    check("ens160 tvoc", sample.tvoc_ppb == 1000);
    check("ens160 eco2", sample.eco2_ppm == 400);
}

static void test_spl07(void)
{
    mock_i2c_t bus;
    mock_time_t time;
    mock_i2c_dev_t *dev;
    spl07_dev_t spl;
    spl07_sample_t sample;
    uint8_t id = 0x10;
    uint8_t coef[18];
    uint8_t raw[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    memset(coef, 0, sizeof(coef));
    /* c0=400 → 0.5*400=200°C base is wrong for real; use small coeffs for smoke test */
    coef[0] = 0x19; coef[1] = 0x00; /* c0 ≈ 400 → actually 0x190 = 400 */

    mock_i2c_init(&bus);
    mock_time_init(&time);
    dev = mock_i2c_add(&bus, SPL07_I2C_ADDR_LOW);
    mock_i2c_set_reg(dev, 0x0D, &id, 1);
    mock_i2c_set_reg(dev, 0x10, coef, 18);
    mock_i2c_set_reg(dev, 0x00, raw, 6);

    check("spl07 init", spl07_init(&spl, &bus.ops, &time.ops, 0) == 0);
    check("spl07 measure", spl07_measure(&spl, &sample) == 0);
    (void)sample; /* compensation smoke-tested via return code */
}

static void test_veml7700(void)
{
    mock_i2c_t bus;
    mock_time_t time;
    mock_i2c_dev_t *dev;
    veml7700_dev_t veml;
    veml7700_sample_t sample;
    /* raw counts such that lux ≈ 1000 → counts = 1000/0.0576 ≈ 17361 = 0x43D1 */
    uint8_t als[2] = {0xD1, 0x43};

    mock_i2c_init(&bus);
    mock_time_init(&time);
    dev = mock_i2c_add(&bus, VEML7700_I2C_ADDR);
    mock_i2c_set_reg(dev, 0x04, als, 2);

    check("veml init", veml7700_init(&veml, &bus.ops, &time.ops, 0) == 0);
    check("veml read", veml7700_read(&veml, &sample) == 0);
    check("veml lux ~1000", sample.lux > 900 && sample.lux < 1100);
}

static void test_ics43434(void)
{
    ics43434_dev_t mic;
    int32_t samples[64];
    uint16_t dB10 = 0;
    size_t i;

    ics43434_init(&mic);
    ics43434_set_cal(&mic, 0, 0x0100);
    for (i = 0; i < 64; i++) {
        samples[i] = (int32_t)(1000000.0 * sin(2.0 * 3.141592653589793 * (double)i / 64.0));
    }
    check("ics rms", ics43434_rms_dB10(&mic, samples, 64, &dB10) == 0);
    check("ics nonzero", dB10 > 0);

    {
        ics43434_cal_t cal = { .offset_dB10 = 15, .gain_q88 = 0x0100 };
        uint16_t v = ics43434_apply_cal(&cal, 300);
        check("ics cal offset", v == 315);
    }
}

static void test_st7735(void)
{
    mock_spi_t spi;
    mock_gpio_t dc, rst;
    mock_time_t time;
    st7735_dev_t lcd;

    mock_spi_init(&spi);
    mock_gpio_init(&dc, false);
    mock_gpio_init(&rst, true);
    mock_time_init(&time);

    check("st7735 init",
          st7735_init(&lcd, &spi.ops, &dc.ops, &rst.ops, &time.ops, 128, 160) == 0);
    check("st7735 pixel", st7735_draw_pixel(&lcd, 1, 1, 0xFFFF) == 0);
    check("st7735 string", st7735_draw_string(&lcd, 0, 0, "OK", 0xFFFF, 0) == 0);
    check("st7735 spi used", spi.last_tx_len > 0);
}

static void test_eol_zone(void)
{
    eol_zone_bank_t bank;
    eol_zone_init(&bank);
    eol_zone_set_debounce(&bank, 100);

    check("short", eol_zone_classify(&bank.thr, 100) == EOL_ZONE_SHORT);
    check("alarm", eol_zone_classify(&bank.thr, 1000) == EOL_ZONE_ALARM);
    check("normal", eol_zone_classify(&bank.thr, 2000) == EOL_ZONE_NORMAL);
    check("open", eol_zone_classify(&bank.thr, 3000) == EOL_ZONE_OPEN);

    (void)eol_zone_update(&bank, 0, 1000, 0);
    check("debounce hold", bank.ch[0].state != EOL_ZONE_ALARM);
    (void)eol_zone_update(&bank, 0, 1000, 150);
    check("debounce commit", bank.ch[0].state == EOL_ZONE_ALARM);
    check("alarm mask", eol_zone_alarm_mask(&bank) == 0x01);
}

static void test_rs485(void)
{
    mock_uart_t uart;
    mock_gpio_t de;
    mock_time_t time;
    rs485_transport_t rs;
    uint8_t msg[] = {0xA5, 0x58};
    uint8_t rx[8];

    mock_uart_init(&uart);
    mock_gpio_init(&de, false);
    mock_time_init(&time);
    rs485_init(&rs, &uart.ops, &de.ops, &time.ops);

    check("rs485 tx", rs485_tx(&rs, msg, 2) == 0);
    check("rs485 de released", de.level == false);
    check("rs485 tx captured", uart.last_tx_len == 2);

    mock_uart_push_rx(&uart, msg, 2);
    check("rs485 rx", rs485_rx(&rs, rx, sizeof(rx)) == 2);
    mock_time_advance(&time, 20);
    check("rs485 timeout", rs485_rx_timed_out(&rs));
}

static void test_status_led(void)
{
    mock_gpio_t leds[STATUS_LED_COUNT];
    mock_gpio_t btn;
    mock_time_t time;
    const sentinel_gpio_ops_t *led_ops[STATUS_LED_COUNT];
    status_led_engine_t eng;
    unsigned i;

    for (i = 0; i < STATUS_LED_COUNT; i++) {
        mock_gpio_init(&leds[i], false);
        led_ops[i] = &leds[i].ops;
    }
    mock_gpio_init(&btn, true); /* active-low released = high */
    mock_time_init(&time);
    status_led_init(&eng, led_ops, &btn.ops, &time.ops);
    eng.factory_reset_ms = 100;

    status_led_set(&eng, STATUS_LED_RUN, STATUS_LED_ON);
    status_led_tick(&eng);
    check("led on", leds[STATUS_LED_RUN].level == true);

    btn.level = false; /* pressed */
    check("hold not yet", !status_led_factory_reset_held(&eng));
    mock_time_advance(&time, 150);
    btn.level = false;
    check("hold fired", status_led_factory_reset_held(&eng));
}

int main(void)
{
    test_aht20();
    test_ens160();
    test_spl07();
    test_veml7700();
    test_ics43434();
    test_st7735();
    test_eol_zone();
    test_rs485();
    test_status_led();
    return failures ? 1 : 0;
}
