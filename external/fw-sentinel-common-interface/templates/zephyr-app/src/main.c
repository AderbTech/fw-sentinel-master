/*
 * Sentinel common-interface Zephyr smoke app.
 *
 * Instantiates COMBUS + every driver adapter against DT nodes from the
 * board overlay. On native_sim, gpio-i2c / spi-bitbang may be present without
 * real silicon — bind helpers still run when the bus is ready; otherwise we
 * only exercise DT macros + ops_init so the adapters stay linked.
 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#if defined(CONFIG_ARCH_POSIX)
#include <nsi_main.h>
#endif

#include "sentinel/sentinel.h"
#include "zephyr_bus.h"

#define NODE_AHT20    DT_ALIAS(aht20)
#define NODE_ENS160   DT_ALIAS(ens160)
#define NODE_SPL07    DT_ALIAS(spl07)
#define NODE_VEML     DT_ALIAS(veml7700)
#define NODE_ICS      DT_ALIAS(ics43434)
#define NODE_ST7735   DT_ALIAS(st7735)
#define NODE_COMBUS   DT_ALIAS(combus)

static int smoke_combus(void)
{
	combus_frame_t f = {
		.addr = 269,
		.cmd = COMBUS_CMD_POLL,
		.len = 0,
	};
	uint8_t wire[COMBUS_MAX_FRAME];
	int n = combus_frame_encode(&f, wire, sizeof wire);
	combus_frame_t out;
	combus_master_t master;
	combus_slave_t slave;
	combus_slave_ops_t sops;

	if (n < 0) {
		printf("combus_frame_encode failed: %d\n", n);
		return n;
	}
	if (combus_frame_decode(wire, (size_t)n, &out) != COMBUS_OK) {
		printf("combus_frame_decode failed\n");
		return -1;
	}

	/* Touch master/slave symbols so both engines stay linked. */
	memset(&sops, 0, sizeof sops);
	combus_master_init(&master, NULL);
	combus_slave_init(&slave, &sops);

	printf("COMBUS POLL addr=%u wire_len=%d (master+slave engines linked) OK\n",
	       (unsigned)out.addr, n);
	return 0;
}

static int smoke_nodes(void)
{
	sentinel_node_telemetry_t t;
	uint8_t buf[SENTINEL_SH009_TELEM_LEN];
	int n;

	memset(&t, 0, sizeof t);
	t.product = SENTINEL_PRODUCT_SH009;
	t.u.sh009.hdr.status = COMBUS_STATUS_ENROLLED;
	t.u.sh009.temp_c10 = 215;
	t.u.sh009.rh_10 = 450;
	t.u.sh009.pressure_pa = 101325;
	t.u.sh009.lux = 120;
	t.u.sh009.sound_dB10 = 400;

	n = sentinel_telemetry_encode(SENTINEL_PRODUCT_SH009, &t, buf, sizeof buf);
	if (n != (int)SENTINEL_SH009_TELEM_LEN) {
		printf("SH009 encode failed: %d\n", n);
		return -1;
	}
	printf("SH009 telem encode %d octets OK (layout Decided)\n", n);
	return 0;
}

/*
 * I2C sensors: exercise DT + ops binders only. Full *_zephyr_bind() talks to
 * the bus (soft-reset / PROM read) and will hang on native_sim bit-bang with
 * no ACK. Adapters remain linked via the printf of their addresses in main().
 */
#if DT_NODE_HAS_STATUS(NODE_AHT20, okay) || \
	DT_NODE_HAS_STATUS(NODE_ENS160, okay) || \
	DT_NODE_HAS_STATUS(NODE_SPL07, okay) || \
	DT_NODE_HAS_STATUS(NODE_VEML, okay)
static int smoke_i2c_dt(const char *name, const struct i2c_dt_spec *spec)
{
	sentinel_i2c_ops_t i2c_ops;
	sentinel_time_ops_t time_ops;

	sentinel_zephyr_i2c_ops_init(&i2c_ops, spec);
	sentinel_zephyr_time_ops_init(&time_ops);
	printf("%s DT OK (addr=0x%02x) bus_ready=%d — ops_init only\n",
	       name, spec->addr, device_is_ready(spec->bus) ? 1 : 0);
	return 0;
}
#endif

#if DT_NODE_HAS_STATUS(NODE_AHT20, okay)
static int smoke_aht20(void)
{
	static const struct i2c_dt_spec spec = I2C_DT_SPEC_GET(NODE_AHT20);

	return smoke_i2c_dt("AHT20", &spec);
}
#endif

#if DT_NODE_HAS_STATUS(NODE_ENS160, okay)
static int smoke_ens160(void)
{
	static const struct i2c_dt_spec spec = I2C_DT_SPEC_GET(NODE_ENS160);

	return smoke_i2c_dt("ENS160", &spec);
}
#endif

#if DT_NODE_HAS_STATUS(NODE_SPL07, okay)
static int smoke_spl07(void)
{
	static const struct i2c_dt_spec spec = I2C_DT_SPEC_GET(NODE_SPL07);

	return smoke_i2c_dt("SPL07", &spec);
}
#endif

#if DT_NODE_HAS_STATUS(NODE_VEML, okay)
static int smoke_veml(void)
{
	static const struct i2c_dt_spec spec = I2C_DT_SPEC_GET(NODE_VEML);

	return smoke_i2c_dt("VEML7700", &spec);
}
#endif

#if DT_NODE_HAS_STATUS(NODE_ICS, okay)
static int smoke_ics(void)
{
	ics43434_dev_t mic;
	int16_t off = (int16_t)DT_PROP(NODE_ICS, sound_offset_db10);
	uint16_t gain = (uint16_t)DT_PROP(NODE_ICS, cal_gain_q88);

	if (ics43434_zephyr_bind(&mic, off, gain) != 0) {
		return -1;
	}
	printf("ICS-43434 bind OK (offset=%d gain_q88=%u)\n",
	       (int)off, (unsigned)gain);
	return 0;
}
#endif

#if DT_NODE_HAS_STATUS(NODE_ST7735, okay)
static int smoke_st7735(void)
{
	static const struct spi_dt_spec spi = SPI_DT_SPEC_GET(NODE_ST7735,
		SPI_OP_MODE_CONTROLLER | SPI_WORD_SET(8));
	static const struct gpio_dt_spec dc =
		GPIO_DT_SPEC_GET(NODE_ST7735, dc_gpios);
	static const struct gpio_dt_spec rst =
		GPIO_DT_SPEC_GET_OR(NODE_ST7735, reset_gpios, {0});
	st7735_dev_t dev;
	sentinel_spi_ops_t spi_ops;
	sentinel_gpio_ops_t dc_ops;
	sentinel_gpio_ops_t rst_ops;
	sentinel_time_ops_t time_ops;
	uint16_t w = DT_PROP(NODE_ST7735, width);
	uint16_t h = DT_PROP(NODE_ST7735, height);

	/* Avoid st7735_init panel traffic on native_sim — ops binders only. */
	sentinel_zephyr_spi_ops_init(&spi_ops, &spi);
	sentinel_zephyr_gpio_ops_init(&dc_ops, &dc);
	if (rst.port != NULL) {
		sentinel_zephyr_gpio_ops_init(&rst_ops, &rst);
	}
	sentinel_zephyr_time_ops_init(&time_ops);
	(void)dev;
	printf("ST7735 DT OK (%ux%u) spi_ready=%d — ops_init only\n",
	       (unsigned)w, (unsigned)h, spi_is_ready_dt(&spi) ? 1 : 0);
	return 0;
}
#endif

#if DT_NODE_HAS_STATUS(NODE_COMBUS, okay)
static int smoke_rs485(void)
{
	const struct device *uart = DEVICE_DT_GET(DT_BUS(NODE_COMBUS));
	static const struct gpio_dt_spec de =
		GPIO_DT_SPEC_GET(NODE_COMBUS, de_gpios);
	rs485_transport_t bus;
	sentinel_uart_ops_t uart_ops;
	sentinel_gpio_ops_t de_ops;
	sentinel_time_ops_t time_ops;

	if (!device_is_ready(uart)) {
		printf("COMBUS UART not ready\n");
		return -1;
	}
	if (rs485_zephyr_bind(&bus, uart, &de, &uart_ops, &de_ops, &time_ops) != 0) {
		return -1;
	}
	printf("RS-485 / COMBUS bind OK (product-id=%d addr=%d)\n",
	       DT_PROP(NODE_COMBUS, product_id),
	       DT_PROP(NODE_COMBUS, bus_address));
	return 0;
}
#endif

static int smoke_eol_and_leds(void)
{
	eol_zone_bank_t bank;
	status_led_engine_t leds;
	sentinel_gpio_ops_t led_ops[STATUS_LED_COUNT];
	sentinel_gpio_ops_t btn_ops;
	sentinel_time_ops_t time_ops;
	const struct gpio_dt_spec *led_specs[STATUS_LED_COUNT] = {0};

	eol_zone_init(&bank);
	(void)eol_zone_update(&bank, 0, 2000, 0);
	printf("EOL zone classifier OK (alarm_mask=0x%02x)\n",
	       eol_zone_alarm_mask(&bank));

	sentinel_zephyr_time_ops_init(&time_ops);
	if (status_led_zephyr_bind(&leds, led_specs, NULL, led_ops, &btn_ops,
				   &time_ops) != 0) {
		return -1;
	}
	status_led_set(&leds, STATUS_LED_RUN, STATUS_LED_ON);
	status_led_tick(&leds);
	printf("Status LED engine OK\n");
	return 0;
}

int main(void)
{
	int rc = 0;

	printf("sentinel_common Zephyr smoke (%s)\n", CONFIG_BOARD);
	/* Keep every Zephyr adapter symbol referenced for the link. */
	printf("adapters: aht20=%p ens160=%p spl07=%p veml=%p ics=%p st7735=%p rs485=%p leds=%p\n",
	       (void *)aht20_zephyr_bind, (void *)ens160_zephyr_bind,
	       (void *)spl07_zephyr_bind, (void *)veml7700_zephyr_bind,
	       (void *)ics43434_zephyr_bind, (void *)st7735_zephyr_bind,
	       (void *)rs485_zephyr_bind, (void *)status_led_zephyr_bind);

	rc |= smoke_combus();
	rc |= smoke_nodes();

#if DT_NODE_HAS_STATUS(NODE_AHT20, okay)
	rc |= smoke_aht20();
#endif
#if DT_NODE_HAS_STATUS(NODE_ENS160, okay)
	rc |= smoke_ens160();
#endif
#if DT_NODE_HAS_STATUS(NODE_SPL07, okay)
	rc |= smoke_spl07();
#endif
#if DT_NODE_HAS_STATUS(NODE_VEML, okay)
	rc |= smoke_veml();
#endif
#if DT_NODE_HAS_STATUS(NODE_ICS, okay)
	rc |= smoke_ics();
#endif
#if DT_NODE_HAS_STATUS(NODE_ST7735, okay)
	rc |= smoke_st7735();
#endif
#if DT_NODE_HAS_STATUS(NODE_COMBUS, okay)
	rc |= smoke_rs485();
#endif
	rc |= smoke_eol_and_leds();

	if (rc != 0) {
		printf("SMOKE FAILED (%d)\n", rc);
#if defined(CONFIG_ARCH_POSIX)
		nsi_exit(1);
#endif
		return 1;
	}
	printf("SMOKE OK\n");
#if defined(CONFIG_ARCH_POSIX)
	nsi_exit(0);
#endif
	return 0;
}
