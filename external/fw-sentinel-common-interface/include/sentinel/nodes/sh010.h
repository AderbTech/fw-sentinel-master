/**
 * @file nodes/sh010.h
 * @brief SH010 Eye Dual — PIR + microwave antimask (product id 10).
 *
 * Telemetry: DRAFT — common header, endpoints, optional walk-test raw levels.
 */
#ifndef SENTINEL_NODES_SH010_H
#define SENTINEL_NODES_SH010_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH010_TELEM_LEN     20u

#define SENTINEL_SH010_EP_MOTION     0x01u  /* PIR ∧ MW */
#define SENTINEL_SH010_EP_ANTIMASK   0x02u
#define SENTINEL_SH010_EP_TAMPER     0x04u
#define SENTINEL_SH010_ZONE_MASK     0x07u

#define SENTINEL_SH010_CAPS \
    (COMBUS_CAP_PIR_MW | COMBUS_CAP_ANTIMASK)

typedef struct sentinel_sh010_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t endpoints;          /* D3 */
    uint8_t pir_level;          /* D4 0–100 walk-test DRAFT */
    uint8_t mw_level;           /* D5 0–100 walk-test DRAFT */
    /* D6–D19 reserved 0 */
} sentinel_sh010_telemetry_t;

typedef struct sentinel_sh010_config {
    uint8_t  pet_immunity;      /* 0 off, 1 on DRAFT */
    uint8_t  sensitivity;       /* 0–255 DRAFT */
    uint8_t  antimask_enable;
    uint16_t pulse_count;       /* DRAFT */
} sentinel_sh010_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh010_telemetry_encode(const sentinel_sh010_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh010_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh010_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH010_H */
