#include "sim_nodes.h"

#include "sentinel/combus_slave.h"
#include "sentinel/combus_codec.h"
#include "sentinel/combus_frame.h"

#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

#include <string.h>

/*
 * Virtual responders (shared slave engine):
 *  - unenrolled@3  (SH009-like) for discovery / enrolment
 *  - SH008 expander @10
 *  - SH009 atmo @11
 */

#define SIM_BYTE_Q 128

typedef struct {
	combus_slave_t slave;
	uint8_t product_id;
	uint8_t uid[12];
	uint8_t endpoints;
	uint8_t flags;
	uint8_t ev_seq;
	bool boot_cleared;
} sim_unit_t;

static bool sim_on;
static sim_unit_t unit_unenrolled;
static sim_unit_t unit_sh008;
static sim_unit_t unit_sh009;

static uint8_t byte_q[SIM_BYTE_Q];
static uint8_t q_head;
static uint8_t q_tail;
static uint8_t q_count;
static struct k_mutex q_lock;

static void q_push_bytes(const uint8_t *data, size_t len)
{
	size_t i;

	k_mutex_lock(&q_lock, K_FOREVER);
	for (i = 0; i < len; i++) {
		if (q_count >= SIM_BYTE_Q) {
			break;
		}
		byte_q[q_tail] = data[i];
		q_tail = (uint8_t)((q_tail + 1u) % SIM_BYTE_Q);
		q_count++;
	}
	k_mutex_unlock(&q_lock);
}

static int on_poll(void *ctx, combus_poll_reply_t *out)
{
	sim_unit_t *u = ctx;

	out->endpoints = u->endpoints;
	out->flags = u->flags;
	out->ev_seq = u->ev_seq;
	if (!u->boot_cleared) {
		u->flags &= (uint8_t)~COMBUS_FLAG_BOOT;
		u->boot_cleared = true;
	}
	return COMBUS_OK;
}

static int on_identify(void *ctx, combus_identify_reply_t *out)
{
	sim_unit_t *u = ctx;

	out->product_id = u->product_id;
	if (u->product_id == COMBUS_PRODUCT_SH009) {
		out->caps = (uint16_t)(COMBUS_CAP_CLIMATE | COMBUS_CAP_TELEMETRY);
	} else {
		out->caps = COMBUS_CAP_ZONES;
	}
	out->zone_mask = 0xFF;
	out->fw_major = 0;
	out->fw_minor = 1;
	out->fw_patch = 0;
	out->hw_rev = 1;
	memcpy(out->uid, u->uid, 12u);
	return COMBUS_OK;
}

static int on_get_telemetry(void *ctx, uint8_t *buf, size_t cap, uint8_t *len)
{
	sim_unit_t *u = ctx;

	if (cap < 3u) {
		return COMBUS_ERR_BUF;
	}
	/* Minimal DEC-59 header: STATUS/FAULT/EV_SEQ */
	buf[0] = u->slave.enrolled ? COMBUS_STATUS_ENROLLED : 0u;
	buf[1] = 0;
	buf[2] = u->ev_seq;
	*len = 3;
	return COMBUS_OK;
}

static int on_locate(void *ctx, uint8_t seconds)
{
	ARG_UNUSED(ctx);
	ARG_UNUSED(seconds);
	return COMBUS_OK;
}

static int on_assign_addr(void *ctx, uint16_t addr)
{
	sim_unit_t *u = ctx;

	ARG_UNUSED(addr);
	u->flags |= COMBUS_FLAG_BOOT;
	u->boot_cleared = false;
	return COMBUS_OK;
}

static void unit_init(sim_unit_t *u, uint8_t product, const uint8_t uid[12],
		      bool enrolled, uint16_t addr)
{
	combus_slave_ops_t ops;

	memset(u, 0, sizeof(*u));
	u->product_id = product;
	memcpy(u->uid, uid, 12u);
	u->endpoints = 0;
	u->flags = enrolled ? COMBUS_FLAG_BOOT : COMBUS_FLAG_BOOT;
	u->ev_seq = 0;

	memset(&ops, 0, sizeof(ops));
	ops.on_poll = on_poll;
	ops.on_identify = on_identify;
	ops.on_get_telemetry = on_get_telemetry;
	ops.on_locate = on_locate;
	ops.on_assign_addr = on_assign_addr;
	ops.ctx = u;

	combus_slave_init(&u->slave, &ops);
	if (enrolled) {
		combus_slave_set_enrolled(&u->slave, addr);
	}
}

void sim_nodes_init(void)
{
	static const uint8_t uid3[12] = {
		0xD3, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x9A, 0x01
	};
	static const uint8_t uid8[12] = {
		0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08
	};
	static const uint8_t uid9[12] = {
		0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09
	};

	k_mutex_init(&q_lock);
	sim_on = false;
	q_head = q_tail = q_count = 0;

	unit_init(&unit_unenrolled, COMBUS_PRODUCT_SH009, uid3, false, 0);
	unit_init(&unit_sh008, COMBUS_PRODUCT_SH008, uid8, true, 10);
	unit_init(&unit_sh009, COMBUS_PRODUCT_SH009, uid9, true, 11);
}

void sim_nodes_set_enabled(bool on)
{
	sim_on = on;
	if (!on) {
		k_mutex_lock(&q_lock, K_FOREVER);
		q_head = q_tail = q_count = 0;
		k_mutex_unlock(&q_lock);
	}
}

bool sim_nodes_enabled(void)
{
	return sim_on;
}

void sim_nodes_on_wire_tx(const uint8_t *data, size_t len)
{
	combus_frame_t req;
	uint8_t reply[COMBUS_MAX_FRAME];
	sim_unit_t *units[3];
	size_t i;
	int n;

	if (!sim_on || data == NULL || len == 0u) {
		return;
	}
	if (combus_frame_decode(data, len, &req) != COMBUS_OK) {
		return;
	}

	units[0] = &unit_unenrolled;
	units[1] = &unit_sh008;
	units[2] = &unit_sh009;

	for (i = 0; i < 3u; i++) {
		n = combus_slave_handle(&units[i]->slave, &req, reply, sizeof(reply));
		if (n > 0) {
			q_push_bytes(reply, (size_t)n);
			/* Only one node should answer a given ADDR */
			break;
		}
	}
}

int sim_nodes_try_rx_byte(uint8_t *out)
{
	if (!sim_on || out == NULL) {
		return -1;
	}

	k_mutex_lock(&q_lock, K_FOREVER);
	if (q_count == 0u) {
		k_mutex_unlock(&q_lock);
		return -1;
	}
	*out = byte_q[q_head];
	q_head = (uint8_t)((q_head + 1u) % SIM_BYTE_Q);
	q_count--;
	k_mutex_unlock(&q_lock);
	return 0;
}
