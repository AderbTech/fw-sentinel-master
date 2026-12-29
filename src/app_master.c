#include "app_master.h"

#include <ctype.h>
#include <string.h>

void app_master_init(app_master_t *app, const combus_master_transport_t *t)
{
	if (app == NULL) {
		return;
	}
	memset(app, 0, sizeof(*app));
	combus_master_init(&app->master, t);
	app->poll_paused = true;
}

combus_master_t *app_master_engine(app_master_t *app)
{
	return app != NULL ? &app->master : NULL;
}

static app_node_view_t *view_slot_for_addr(app_master_t *app, uint16_t addr)
{
	size_t i;

	for (i = 0; i < COMBUS_MASTER_MAX_NODES; i++) {
		if (app->views[i].in_use && app->views[i].addr == addr) {
			return &app->views[i];
		}
	}
	for (i = 0; i < COMBUS_MASTER_MAX_NODES; i++) {
		if (!app->views[i].in_use) {
			return &app->views[i];
		}
	}
	return NULL;
}

static void sync_view_from_node(app_master_t *app, const combus_enrolled_node_t *n)
{
	app_node_view_t *v = view_slot_for_addr(app, n->addr);

	if (v == NULL) {
		return;
	}
	if (!v->in_use) {
		memset(v, 0, sizeof(*v));
		v->in_use = true;
		v->link = APP_LINK_UNKNOWN;
	}
	v->addr = n->addr;
	v->product_id = n->product_id;
	memcpy(v->uid, n->uid, 12u);
}

bool app_master_next_poll_addr(app_master_t *app, uint16_t *addr_out)
{
	size_t scanned;

	if (app == NULL || addr_out == NULL || app->poll_paused ||
	    app->master.node_count == 0u) {
		return false;
	}

	for (scanned = 0; scanned < app->master.node_count; scanned++) {
		size_t idx = (app->poll_index + scanned) % app->master.node_count;
		combus_enrolled_node_t *n = &app->master.nodes[idx];

		*addr_out = n->addr;
		app->poll_index = (idx + 1u) % app->master.node_count;
		sync_view_from_node(app, n);
		return true;
	}
	return false;
}

void app_master_note_poll_ok(app_master_t *app, uint16_t addr,
			     const combus_poll_reply_t *pr)
{
	app_node_view_t *v;
	uint16_t i;

	if (app == NULL || pr == NULL) {
		return;
	}
	for (i = 0; i < app->master.node_count; i++) {
		if (app->master.nodes[i].addr == addr) {
			app->master.nodes[i].fail_cycles = 0;
			app->master.nodes[i].present = true;
			break;
		}
	}
	v = app_master_find_view(app, addr);
	if (v == NULL) {
		v = view_slot_for_addr(app, addr);
		if (v != NULL) {
			memset(v, 0, sizeof(*v));
			v->in_use = true;
			v->addr = addr;
		}
	}
	if (v != NULL) {
		v->last_endpoints = pr->endpoints;
		v->last_flags = pr->flags;
		v->last_ev_seq = pr->ev_seq;
		v->miss_count = 0;
		v->link = APP_LINK_ONLINE;
	}
}

void app_master_note_poll_fail(app_master_t *app, uint16_t addr)
{
	app_node_view_t *v;
	uint16_t i;

	if (app == NULL) {
		return;
	}
	for (i = 0; i < app->master.node_count; i++) {
		if (app->master.nodes[i].addr == addr) {
			if (app->master.nodes[i].fail_cycles < 255u) {
				app->master.nodes[i].fail_cycles++;
			}
			if (app->master.nodes[i].fail_cycles >= COMBUS_MISSING_CYCLES) {
				app->master.nodes[i].present = false;
			}
			break;
		}
	}
	v = app_master_find_view(app, addr);
	if (v != NULL) {
		if (v->miss_count < 255u) {
			v->miss_count++;
		}
		if (v->miss_count >= COMBUS_MISSING_CYCLES) {
			v->link = APP_LINK_OFFLINE;
		}
	}
}

int app_master_enrol_uid(app_master_t *app, const uint8_t uid[12],
			 uint8_t product_id, uint16_t prefer_addr,
			 uint16_t *assigned_out)
{
	combus_enrolled_node_t node;
	uint16_t i;
	uint16_t addr;
	int rc;

	if (app == NULL || uid == NULL || assigned_out == NULL) {
		return COMBUS_ERR_NULL;
	}

	/* Idempotent: same UID returns existing address */
	for (i = 0; i < app->master.node_count; i++) {
		if (memcmp(app->master.nodes[i].uid, uid, 12u) == 0) {
			*assigned_out = app->master.nodes[i].addr;
			sync_view_from_node(app, &app->master.nodes[i]);
			return COMBUS_OK;
		}
	}

	if (prefer_addr != 0u) {
		if (prefer_addr < COMBUS_ADDR_FIRST_DEVICE) {
			return COMBUS_ERR_PARAM;
		}
		for (i = 0; i < app->master.node_count; i++) {
			if (app->master.nodes[i].addr == prefer_addr) {
				return COMBUS_ERR_STATE;
			}
		}
		addr = prefer_addr;
	} else {
		addr = combus_master_alloc_addr(&app->master);
		if (addr < COMBUS_ADDR_FIRST_DEVICE) {
			return COMBUS_ERR_STATE;
		}
	}

	memset(&node, 0, sizeof(node));
	node.addr = addr;
	node.product_id = product_id;
	memcpy(node.uid, uid, 12u);
	node.class_a = (product_id == COMBUS_PRODUCT_SH008);
	node.present = false;
	rc = combus_master_add_node(&app->master, &node);
	if (rc != COMBUS_OK) {
		return rc;
	}
	sync_view_from_node(app, &node);
	*assigned_out = addr;
	return COMBUS_OK;
}

app_node_view_t *app_master_find_view(app_master_t *app, uint16_t addr)
{
	size_t i;

	if (app == NULL) {
		return NULL;
	}
	for (i = 0; i < COMBUS_MASTER_MAX_NODES; i++) {
		if (app->views[i].in_use && app->views[i].addr == addr) {
			return &app->views[i];
		}
	}
	return NULL;
}

void app_uid_to_hex(const uint8_t uid[12], char out[25])
{
	static const char *digits = "0123456789abcdef";
	size_t i;

	for (i = 0; i < 12u; i++) {
		out[i * 2u] = digits[(uid[i] >> 4) & 0x0Fu];
		out[i * 2u + 1u] = digits[uid[i] & 0x0Fu];
	}
	out[24] = '\0';
}

int app_uid_from_hex(const char *hex, uint8_t uid[12])
{
	size_t i = 0;
	const char *p = hex;

	if (hex == NULL || uid == NULL) {
		return -1;
	}
	memset(uid, 0, 12u);
	while (*p != '\0' && i < 12u) {
		int hi;
		int lo;

		if (*p == ':' || *p == '-' || *p == ' ') {
			p++;
			continue;
		}
		if (!isxdigit((unsigned char)p[0]) || !isxdigit((unsigned char)p[1])) {
			return -1;
		}
		hi = isdigit((unsigned char)p[0]) ? p[0] - '0'
		     : 10 + (tolower((unsigned char)p[0]) - 'a');
		lo = isdigit((unsigned char)p[1]) ? p[1] - '0'
		     : 10 + (tolower((unsigned char)p[1]) - 'a');
		uid[i++] = (uint8_t)((hi << 4) | lo);
		p += 2;
	}
	while (*p == ':' || *p == '-' || *p == ' ') {
		p++;
	}
	return (i == 12u && *p == '\0') ? 0 : -1;
}
