/**
 * @file nodes/sh012.h
 * @brief SH012 Eye Pro — 24 GHz occupancy (product id 12).
 *
 * Telemetry: DRAFT — common header, endpoints, confidence, direction.
 */
#ifndef SENTINEL_NODES_SH012_H
#define SENTINEL_NODES_SH012_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH012_TELEM_LEN     20u

#define SENTINEL_SH012_EP_MOTION     0x01u
#define SENTINEL_SH012_EP_OCCUPIED   0x02u
#define SENTINEL_SH012_EP_DIRECTION  0x04u  /* edge flag; sense in value */
#define SENTINEL_SH012_EP_TAMPER     0x08u
#define SENTINEL_SH012_ZONE_MASK     0x0Fu

#define SENTINEL_SH012_CAPS \
    (COMBUS_CAP_MMWAVE | COMBUS_CAP_TELEMETRY)

/** Direction codes in D5 (DRAFT). */
#define SENTINEL_SH012_DIR_NONE      0u
#define SENTINEL_SH012_DIR_IN        1u
#define SENTINEL_SH012_DIR_OUT       2u

typedef struct sentinel_sh012_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    uint8_t confidence;         /* D4 0–100 DRAFT */
    uint8_t direction;          /* D5 SENTINEL_SH012_DIR_* */
    /* D6–D19 reserved 0 */
} sentinel_sh012_telemetry_t;

typedef struct sentinel_sh012_config {
    uint8_t  mount_mode;        /* 0 ceiling, 1 wall DRAFT */
    uint8_t  sensitivity;
    uint8_t  occupied_hold_s;
} sentinel_sh012_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh012_telemetry_encode(const sentinel_sh012_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh012_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh012_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH012_H */
