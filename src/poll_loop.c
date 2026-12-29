#include "poll_loop.h"
#include "bus_transport.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(poll_loop, CONFIG_LOG_DEFAULT_LEVEL);

static app_master_t *g_app;
static struct k_thread poll_thread;
static K_THREAD_STACK_DEFINE(poll_stack, 4096);
static k_tid_t poll_tid;

static void poll_thread_fn(void *a, void *b, void *c)
{
	ARG_UNUSED(a);
	ARG_UNUSED(b);
	ARG_UNUSED(c);

	while (1) {
		uint16_t addr;
		combus_poll_reply_t pr;
		int rc;
		bus_stats_t *st = bus_stats();

		if (g_app == NULL || g_app->poll_paused) {
			k_sleep(K_MSEC(50));
			continue;
		}

		if (!app_master_next_poll_addr(g_app, &addr)) {
			k_sleep(K_MSEC(20));
			continue;
		}

		rc = combus_master_poll(&g_app->master, addr, &pr);
		if (rc == COMBUS_OK) {
			st->rx_frames++;
			app_master_note_poll_ok(g_app, addr, &pr);
		} else if (rc == COMBUS_ERR_NACK) {
			st->nacks++;
			app_master_note_poll_fail(g_app, addr);
		} else if (rc == COMBUS_ERR_TIMEOUT) {
			st->timeouts++;
			app_master_note_poll_fail(g_app, addr);
		} else {
			app_master_note_poll_fail(g_app, addr);
		}

		k_sleep(K_MSEC(5));
	}
}

void poll_loop_init(app_master_t *app)
{
	g_app = app;
}

void poll_loop_start(void)
{
	poll_tid = k_thread_create(&poll_thread, poll_stack,
				   K_THREAD_STACK_SIZEOF(poll_stack),
				   poll_thread_fn, NULL, NULL, NULL,
				   K_PRIO_PREEMPT(8), 0, K_NO_WAIT);
	k_thread_name_set(poll_tid, "combus_poll");
}

void poll_loop_set_paused(bool paused)
{
	if (g_app != NULL) {
		g_app->poll_paused = paused;
	}
}

bool poll_loop_is_paused(void)
{
	return g_app != NULL && g_app->poll_paused;
}

app_master_t *poll_loop_app(void)
{
	return g_app;
}
