/**
 * Host tests for thin local shims around the shared combus_master.
 */
#include "app_master.h"

#include "sentinel/combus_codec.h"

#include <stdio.h>
#include <string.h>

static int failures;

static void expect_true(const char *name, int cond)
{
	if (!cond) {
		fprintf(stderr, "FAIL %s\n", name);
		failures++;
	} else {
		printf("PASS %s\n", name);
	}
}

/* Null transport — shim tests never call transact */
static int null_tx(void *ctx, const uint8_t *data, size_t len)
{
	(void)ctx;
	(void)data;
	(void)len;
	return COMBUS_ERR_STATE;
}

static int null_rx(void *ctx, uint8_t *buf, size_t cap, uint32_t timeout_ms)
{
	(void)ctx;
	(void)buf;
	(void)cap;
	(void)timeout_ms;
	return 0;
}

int main(void)
{
	app_master_t app;
	combus_master_transport_t t = {
		.tx = null_tx,
		.rx = null_rx,
		.ctx = NULL,
	};
	uint8_t uid[12];
	uint16_t addr = 0;
	uint16_t poll_addr = 0;
	char hex[25];
	combus_poll_reply_t pr;

	memset(uid, 0x11, sizeof(uid));
	app_master_init(&app, &t);

	expect_true("no poll when empty", !app_master_next_poll_addr(&app, &poll_addr));

	expect_true("uid parse",
		    app_uid_from_hex("00112233445566778899aabb", uid) == 0);
	app_uid_to_hex(uid, hex);
	expect_true("uid hex", strcmp(hex, "00112233445566778899aabb") == 0);

	expect_true("enrol first >=10",
		    app_master_enrol_uid(&app, uid, COMBUS_PRODUCT_SH008, 0, &addr) == COMBUS_OK &&
		    addr == 10);

	{
		uint8_t uid2[12];
		uint16_t a2 = 0;

		memset(uid2, 0x22, sizeof(uid2));
		expect_true("prefer 15",
			    app_master_enrol_uid(&app, uid2, COMBUS_PRODUCT_SH009, 15, &a2) ==
				    COMBUS_OK &&
			    a2 == 15);
	}

	{
		uint16_t again = 0;

		expect_true("idempotent enrol",
			    app_master_enrol_uid(&app, uid, COMBUS_PRODUCT_SH008, 0, &again) ==
				    COMBUS_OK &&
			    again == 10);
		expect_true("count 2", app.master.node_count == 2);
	}

	app.poll_paused = false;
	expect_true("poll enrolled", app_master_next_poll_addr(&app, &poll_addr));
	expect_true("not addr3", poll_addr != COMBUS_ADDR_UNENROLLED);

	memset(&pr, 0, sizeof(pr));
	pr.endpoints = 0x04;
	pr.flags = COMBUS_FLAG_EVENT_PENDING;
	pr.ev_seq = 7;
	app_master_note_poll_ok(&app, 10, &pr);
	{
		app_node_view_t *v = app_master_find_view(&app, 10);

		expect_true("view online",
			    v != NULL && v->link == APP_LINK_ONLINE && v->last_ev_seq == 7);
	}

	/* Shared assign encoding: offset 0 + addr LE */
	{
		uint8_t chunk[4];
		uint16_t decoded = 0;

		expect_true("cfg assign encode",
			    combus_encode_cfg_assign_addr(10, chunk, sizeof(chunk)) == 2);
		/* Full SET_CONFIG payload is offset||chunk — tested via codec helper */
		combus_put_u16le(chunk, COMBUS_CFG_OFF_ADDR);
		combus_put_u16le(chunk + 2, 10);
		expect_true("cfg offset is 0 not 0xFF00",
			    COMBUS_CFG_OFF_ADDR == 0u && chunk[0] == 0 && chunk[1] == 0);
		expect_true("decode assign",
			    combus_decode_cfg_assign_addr(chunk + 2, 2, &decoded) == COMBUS_OK &&
			    decoded == 10);
	}

	return failures == 0 ? 0 : 1;
}
