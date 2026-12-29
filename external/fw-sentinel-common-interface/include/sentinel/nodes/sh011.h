/**
 * @file nodes/sh011.h
 * @brief SH011 Vector — dual beam (COMBUS on RX; product id 11).
 *
 * Telemetry: DRAFT — common header, endpoints, alignment quality.
 */
#ifndef SENTINEL_NODES_SH011_H
#define SENTINEL_NODES_SH011_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH011_TELEM_LEN     20u

#define SENTINEL_SH011_EP_BREAK      0x01u  /* dual AND */
#define SENTINEL_SH011_EP_ANTICRAWL  0x02u  /* single beam */
#define SENTINEL_SH011_EP_ALIGN_FLT  0x04u
#define SENTINEL_SH011_EP_TAMPER     0x08u
#define SENTINEL_SH011_ZONE_MASK     0x0Fu

#define SENTINEL_SH011_CAPS \
    (COMBUS_CAP_BEAM | COMBUS_CAP_TELEMETRY)

typedef struct sentinel_sh011_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    uint8_t alignment_q;        /* D4 0–100 DRAFT */
    uint8_t distance_dm;        /* D5 0.1 m steps DRAFT optional */
    /* D6–D19 reserved 0 */
} sentinel_sh011_telemetry_t;

typedef struct sentinel_sh011_config {
    uint8_t  dual_and_required; /* 1 = both beams */
    uint8_t  align_warn_pct;    /* below → ALIGN_FLT */
} sentinel_sh011_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh011_telemetry_encode(const sentinel_sh011_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh011_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh011_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH011_H */
