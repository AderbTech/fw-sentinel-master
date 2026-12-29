/**
 * @file nodes/sh002.h
 * @brief SH002 Keypad (Halo) — COMBUS UI node.
 *
 * Telemetry layout: DRAFT (no DEC yet). Fits 20-octet data budget with
 * common DEC-59 header. Key matrix / display still TBD on the hardware page.
 */
#ifndef SENTINEL_NODES_SH002_H
#define SENTINEL_NODES_SH002_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH002_TELEM_LEN     20u

/** Endpoint bits (DRAFT — only tamper is Doc-implied). */
#define SENTINEL_SH002_EP_TAMPER     0x01u
#define SENTINEL_SH002_EP_KEY_EVENT  0x02u  /* queue has unread key */
#define SENTINEL_SH002_EP_RFID       0x04u  /* reserved for future RFID */
#define SENTINEL_SH002_EP_DURESS     0x08u

/** Last key code: 0=none, 1–9 digits, 10='*', 11='#', 12–15 function DRAFT. */
typedef struct sentinel_sh002_telemetry {
    sentinel_telem_hdr_t hdr;   /* D0–D2 */
    uint8_t  endpoints;         /* D3 */
    uint8_t  last_key;          /* D4 DRAFT */
    uint8_t  key_flags;         /* D5: bit0 long-press, bit1 arming DRAFT */
    uint8_t  backlight;         /* D6 0–100 % DRAFT */
    uint8_t  reserved[13];      /* D7–D19 = 0 */
} sentinel_sh002_telemetry_t;

typedef struct sentinel_sh002_config {
    uint8_t  backlight_pct;     /* 0–100 */
    uint8_t  beep_enable;
    uint16_t backlight_timeout_s;
    uint8_t  language;          /* app-defined */
} sentinel_sh002_config_t;

/** Key event for GET_EVENTS value field (DRAFT). */
typedef struct sentinel_sh002_key_event {
    uint8_t key_code;
    uint8_t flags;
} sentinel_sh002_key_event_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh002_telemetry_encode(const sentinel_sh002_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh002_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh002_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH002_H */
