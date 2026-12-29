/**
 * @file nodes/sh007.h
 * @brief SH007 Glass — acoustic glass-break COMBUS node (product id 7).
 *
 * Telemetry: DRAFT header + endpoints only (no measurement blob in docs).
 */
#ifndef SENTINEL_NODES_SH007_H
#define SENTINEL_NODES_SH007_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH007_TELEM_LEN     20u

#define SENTINEL_SH007_EP_BREAK      0x01u
#define SENTINEL_SH007_EP_WALKTEST   0x02u
#define SENTINEL_SH007_EP_TAMPER     0x04u
#define SENTINEL_SH007_ZONE_MASK     0x07u

#define SENTINEL_SH007_CAPS \
    (COMBUS_CAP_MIC)

typedef struct sentinel_sh007_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    /* D4–D19 reserved 0 (DRAFT) */
} sentinel_sh007_telemetry_t;

typedef struct sentinel_sh007_config {
    uint8_t  sensitivity;       /* 0–255 DRAFT classifier */
    uint8_t  walk_test_enable;
    uint16_t hold_ms;           /* break latch DRAFT */
} sentinel_sh007_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh007_telemetry_encode(const sentinel_sh007_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh007_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh007_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH007_H */
