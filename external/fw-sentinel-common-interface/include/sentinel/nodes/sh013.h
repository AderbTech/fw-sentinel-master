/**
 * @file nodes/sh013.h
 * @brief SH013 Flood — lamp + PIR + mmWave (product id 13).
 *
 * Docs: "No telemetry in rev 1." DRAFT encode still provides common header +
 * endpoints so Master/Workbench have a stable shape; TELEM_READY should stay
 * clear on rev1 firmware.
 */
#ifndef SENTINEL_NODES_SH013_H
#define SENTINEL_NODES_SH013_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH013_TELEM_LEN     20u

#define SENTINEL_SH013_EP_MOTION     0x01u
#define SENTINEL_SH013_EP_OCCUPIED   0x02u
#define SENTINEL_SH013_EP_LAMP       0x04u
#define SENTINEL_SH013_EP_TAMPER     0x08u
#define SENTINEL_SH013_ZONE_MASK     0x0Fu

#define SENTINEL_SH013_CAPS \
    (COMBUS_CAP_MMWAVE | COMBUS_CAP_LAMP)

typedef struct sentinel_sh013_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    /* D4–D19 reserved 0 — no measurement blob rev1 */
} sentinel_sh013_telemetry_t;

typedef struct sentinel_sh013_config {
    uint16_t lamp_timeout_s;    /* local; not POLL-commanded */
    uint16_t daylight_mv;       /* photocell threshold DRAFT */
    uint8_t  pir_and_mmwave;    /* 1 = AND for motion */
} sentinel_sh013_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh013_telemetry_encode(const sentinel_sh013_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh013_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh013_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH013_H */
