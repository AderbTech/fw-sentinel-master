/**
 * @file nodes/sh008.h
 * @brief SH008 Expander — 8 DEOL zones (product id 8, MVP).
 *
 * Telemetry follows DEC-59 common header + zone alarm bits (D3).
 * HW-008 says "no product telemetry"; supervision detail stays in events/diag.
 * Layout status: DRAFT (aligned with existing combus_telem_sh008).
 */
#ifndef SENTINEL_NODES_SH008_H
#define SENTINEL_NODES_SH008_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH008_TELEM_LEN     20u
#define SENTINEL_SH008_ZONE_COUNT    8u
#define SENTINEL_SH008_ZONE_MASK     0xFFu

#define SENTINEL_SH008_CAPS \
    (COMBUS_CAP_ZONES)

/** PGM bits if fitted later (user ask mentioned 2-PGM); reserved in config. */
#define SENTINEL_SH008_PGM_COUNT     2u

typedef struct sentinel_sh008_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t zone_bits;          /* D3: bit n = zone n+1 ALARM */
} sentinel_sh008_telemetry_t;

typedef struct sentinel_sh008_config {
    uint16_t short_mv;          /* default 500 */
    uint16_t alarm_mv;          /* default 1500 */
    uint16_t normal_mv;         /* default 2650 */
    uint32_t debounce_ms;       /* default 300 */
    uint8_t  pgm_mode[SENTINEL_SH008_PGM_COUNT]; /* DRAFT / future */
} sentinel_sh008_config_t;

/** @return bytes written (20) or negative @c combus_status_t. */
int sentinel_sh008_telemetry_encode(const sentinel_sh008_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh008_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh008_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH008_H */
