#include "bus_transport.h"
#include "sim_nodes.h"

#include "sentinel/combus_frame.h"

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <errno.h>
#include <string.h>

LOG_MODULE_REGISTER(bus_transport, CONFIG_LOG_DEFAULT_LEVEL);

#define COMBUS_UART_NODE DT_ALIAS(combus_uart)
#if !DT_NODE_EXISTS(COMBUS_UART_NODE)
#error "Devicetree alias combus-uart is required (board overlay)."
#endif

static const struct device *uart_dev = DEVICE_DT_GET(COMBUS_UART_NODE);

#if DT_NODE_EXISTS(DT_ALIAS(combus_de))
static const struct gpio_dt_spec de_gpio = GPIO_DT_SPEC_GET(DT_ALIAS(combus_de), gpios);
static bool de_ready;
#endif

static struct k_mutex bus_lock;
static bus_stats_t stats;

static void de_set(bool tx_enable)
{
#if DT_NODE_EXISTS(DT_ALIAS(combus_de))
	if (de_ready) {
		gpio_pin_set_dt(&de_gpio, tx_enable ? 1 : 0);
	}
#else
	ARG_UNUSED(tx_enable);
#endif
}

static void drain_rx(void)
{
	uint8_t b;

	while (uart_poll_in(uart_dev, &b) == 0) {
	}
}

static int transport_tx(void *ctx, const uint8_t *data, size_t len)
{
	size_t i;

	ARG_UNUSED(ctx);
	if (data == NULL) {
		return COMBUS_ERR_NULL;
	}

	k_mutex_lock(&bus_lock, K_FOREVER);
	drain_rx();
	de_set(true);
	for (i = 0; i < len; i++) {
		uart_poll_out(uart_dev, data[i]);
	}
	/* Allow last stop bit out before dropping DE */
	k_busy_wait(350);
	de_set(false);
	stats.tx_frames++;
	k_mutex_unlock(&bus_lock);

	/* Virtual responders see the same wire bytes */
	sim_nodes_on_wire_tx(data, len);
	return 0;
}

static int transport_rx(void *ctx, uint8_t *buf, size_t cap, uint32_t timeout_ms)
{
	int64_t deadline;
	uint8_t b;

	ARG_UNUSED(ctx);
	if (buf == NULL || cap == 0u) {
		return COMBUS_ERR_NULL;
	}

	/* Prefer a simulated reply octet if queued */
	if (sim_nodes_try_rx_byte(&b) == 0) {
		buf[0] = b;
		return 1;
	}

	deadline = k_uptime_get() + (int64_t)timeout_ms;
	while (k_uptime_get() < deadline) {
		if (sim_nodes_try_rx_byte(&b) == 0) {
			buf[0] = b;
			return 1;
		}
		if (uart_poll_in(uart_dev, &b) == 0) {
			buf[0] = b;
			return 1;
		}
		k_sleep(K_MSEC(1));
	}
	return 0; /* timeout — master engine treats as 0 bytes */
}

int bus_transport_init(combus_master_transport_t *t)
{
	if (t == NULL) {
		return -EINVAL;
	}
	if (!device_is_ready(uart_dev)) {
		LOG_ERR("COMBUS UART not ready");
		return -ENODEV;
	}

	k_mutex_init(&bus_lock);
	memset(&stats, 0, sizeof(stats));

#if DT_NODE_EXISTS(DT_ALIAS(combus_de))
	if (gpio_is_ready_dt(&de_gpio)) {
		int rc = gpio_pin_configure_dt(&de_gpio, GPIO_OUTPUT_INACTIVE);

		if (rc == 0) {
			de_ready = true;
		} else {
			LOG_WRN("COMBUS DE GPIO configure failed (%d)", rc);
		}
	} else {
		LOG_WRN("COMBUS DE GPIO not ready — HW auto-DE only");
	}
#endif

	de_set(false);
	drain_rx();

	t->tx = transport_tx;
	t->rx = transport_rx;
	t->ctx = NULL;

	LOG_INF("RS-485 ready on %s @ %u 8N1", uart_dev->name,
		DT_PROP(COMBUS_UART_NODE, current_speed));
	return 0;
}

bus_stats_t *bus_stats(void)
{
	return &stats;
}

int bus_send_frame(const combus_frame_t *frame)
{
	uint8_t wire[COMBUS_MAX_FRAME];
	int n;

	if (frame == NULL) {
		return COMBUS_ERR_NULL;
	}
	n = combus_frame_encode(frame, wire, sizeof(wire));
	if (n < 0) {
		return n;
	}
	return transport_tx(NULL, wire, (size_t)n);
}

int bus_recv_frame(combus_frame_t *frame, uint32_t timeout_ms)
{
	combus_frame_collector_t col;
	int64_t deadline;
	uint8_t b;
	int fed;

	if (frame == NULL) {
		return COMBUS_ERR_NULL;
	}

	combus_frame_collector_reset(&col);
	deadline = k_uptime_get() + (int64_t)timeout_ms;

	while (k_uptime_get() < deadline) {
		int n = transport_rx(NULL, &b, 1u, 2u);

		if (n <= 0) {
			continue;
		}
		fed = combus_frame_collector_feed(&col, b, frame);
		if (fed < 0) {
			stats.crc_errors++;
			combus_frame_collector_reset(&col);
			continue;
		}
		if (fed == 1) {
			stats.rx_frames++;
			return COMBUS_OK;
		}
	}
	stats.timeouts++;
	return COMBUS_ERR_TIMEOUT;
}

int bus_loopback_test(void)
{
	combus_frame_t req;
	combus_frame_t reply;
	int rc;

	memset(&req, 0, sizeof(req));
	req.addr = 10;
	req.cmd = COMBUS_CMD_POLL;
	req.len = 0;

	rc = bus_send_frame(&req);
	if (rc != 0) {
		return rc;
	}

	rc = bus_recv_frame(&reply, 50u);
	if (rc != COMBUS_OK) {
		return rc;
	}
	if (reply.addr != req.addr || combus_cmd_code(reply.cmd) != COMBUS_CMD_POLL) {
		return -EIO;
	}
	return 0;
}
