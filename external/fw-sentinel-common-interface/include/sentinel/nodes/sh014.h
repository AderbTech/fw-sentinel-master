/**
 * @file nodes/sh014.h
 * @brief SH014 Contact Plus — reed + shock + tilt (product id 14).
 *
 * Docs: "No telemetry blob." DRAFT header+endpoints for a stable Master API;
 * TELEM_READY unused unless a future DEC adds measurements.
 */
#ifndef SENTINEL_NODES_SH014_H
#define SENTINEL_NODES_SH014_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH014_TELEM_LEN     20u

#define SENTINEL_SH014_EP_OPENING    0x01u
#define SENTINEL_SH014_EP_SHOCK      0x02u
#define SENTINEL_SH014_EP_TILT       0x04u
#define SENTINEL_SH014_EP_TAMPER     0x08u
#define SENTINEL_SH014_ZONE_MASK     0x0Fu

#define SENTINEL_SH014_CAPS \
    (COMBUS_CAP_IMU)

typedef struct sentinel_sh014_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    uint8_t imu_present;        /* D4 DRAFT: 1 if WHO_AM_I ok */
    /* D5–D19 reserved 0 */
} sentinel_sh014_telemetry_t;

typedef struct sentinel_sh014_config {
    uint8_t  tilt_enable;       /* 0 on horizontal swing doors */
    uint8_t  shock_sensitivity; /* 0–255 DRAFT */
    uint16_t shock_debounce_ms;
    uint16_t tilt_debounce_ms;
} sentinel_sh014_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh014_telemetry_encode(const sentinel_sh014_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh014_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh014_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH014_H */
