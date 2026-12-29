#include "app_master.h"
#include "bus_transport.h"
#include "poll_loop.h"
#include "sim_nodes.h"

#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_NODE_EXISTS(DT_ALIAS(led0))
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#endif

static app_master_t g_app;
static combus_master_transport_t g_transport;

int main(void)
{
	int rc;

	LOG_INF("Sentinel Master FW (shared combus) starting");

	sim_nodes_init();

	rc = bus_transport_init(&g_transport);
	if (rc != 0) {
		LOG_ERR("bus_transport_init failed: %d", rc);
	}

	app_master_init(&g_app, &g_transport);

#if DT_NODE_EXISTS(DT_ALIAS(led0))
	if (gpio_is_ready_dt(&led)) {
		gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	}
#endif

	poll_loop_init(&g_app);
	poll_loop_set_paused(true);
	poll_loop_start();

	LOG_INF("Shell ready — try: sentinel info | combus sim on | combus discover");

	while (1) {
#if DT_NODE_EXISTS(DT_ALIAS(led0))
		if (gpio_is_ready_dt(&led)) {
			gpio_pin_toggle_dt(&led);
		}
#endif
		k_sleep(K_MSEC(500));
	}
	return 0;
}
