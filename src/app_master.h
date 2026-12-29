/**
 * @file app_master.h
 * @brief Thin app layer around shared combus_master (stats, pause, direct enrol).
 *
 * Gaps vs shared library (kept local):
 *  - Direct serial-number enrol without a live addr-3 IDENTIFY
 *  - Prefer-addr enrol for CLI
 *  - Background poll cursor + pause
 *  - Last POLL snapshot (endpoints/flags/ev_seq) + link state for CLI
 */
#ifndef SENTINEL_APP_MASTER_H
#define SENTINEL_APP_MASTER_H

#include "sentinel/combus_master.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum app_link_state {
	APP_LINK_UNKNOWN = 0,
	APP_LINK_ONLINE,
	APP_LINK_OFFLINE,
} app_link_state_t;

typedef struct app_node_view {
	uint16_t addr;
	uint8_t  product_id;
	uint8_t  uid[12];
	uint8_t  last_endpoints;
	uint8_t  last_flags;
	uint8_t  last_ev_seq;
	app_link_state_t link;
	uint8_t  miss_count;
	bool     in_use;
} app_node_view_t;

typedef struct app_master {
	combus_master_t master;
	app_node_view_t views[COMBUS_MASTER_MAX_NODES];
	size_t          poll_index;
	bool            poll_paused;
} app_master_t;

void app_master_init(app_master_t *app, const combus_master_transport_t *t);

combus_master_t *app_master_engine(app_master_t *app);

/** Next enrolled address for background poll (DEC-72). */
bool app_master_next_poll_addr(app_master_t *app, uint16_t *addr_out);

void app_master_note_poll_ok(app_master_t *app, uint16_t addr,
			     const combus_poll_reply_t *pr);
void app_master_note_poll_fail(app_master_t *app, uint16_t addr);

/**
 * Direct serial entry (DEC-123): store UID→addr locally.
 * If prefer_addr==0, allocate next free >= 10.
 * Does not require a live node on address 3.
 */
int app_master_enrol_uid(app_master_t *app, const uint8_t uid[12],
			 uint8_t product_id, uint16_t prefer_addr,
			 uint16_t *assigned_out);

/** Format 12-byte UID as 24 lowercase hex chars (need 25-byte buffer). */
void app_uid_to_hex(const uint8_t uid[12], char out[25]);

/** Parse 24 hex chars (optional separators) into uid[12]. */
int app_uid_from_hex(const char *hex, uint8_t uid[12]);

app_node_view_t *app_master_find_view(app_master_t *app, uint16_t addr);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_APP_MASTER_H */
