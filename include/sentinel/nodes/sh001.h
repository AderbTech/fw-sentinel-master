/**
 * @file nodes/sh001.h
 * @brief SH001 Main controller (COMBUS host) — Workbench / host-side types.
 *
 * Not a COMBUS slave. No GET_TELEMETRY reply. Types describe panel state
 * for Workbench and higher layers.
 */
#ifndef SENTINEL_NODES_SH001_H
#define SENTINEL_NODES_SH001_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH001_ZONE_COUNT    8u
#define SENTINEL_SH001_PGM_COUNT     2u

/** Local DEOL zone endpoint bits (panel zones 1–8). */
#define SENTINEL_SH001_EP_ZONE1      0x01u
#define SENTINEL_SH001_EP_ZONE2      0x02u
#define SENTINEL_SH001_EP_ZONE3      0x04u
#define SENTINEL_SH001_EP_ZONE4      0x08u
#define SENTINEL_SH001_EP_ZONE5      0x10u
#define SENTINEL_SH001_EP_ZONE6      0x20u
#define SENTINEL_SH001_EP_ZONE7      0x40u
#define SENTINEL_SH001_EP_ZONE8      0x80u

typedef struct sentinel_sh001_status {
    uint8_t  zone_alarm;       /* bit n = zone n+1 alarm */
    uint8_t  zone_fault;       /* supervision fault mask */
    uint8_t  pgm;              /* bit0.. PGM outputs */
    uint8_t  siren_on;
    uint16_t vcom_mv;
    uint16_t enrolled_count;
    uint32_t uptime_s;
} sentinel_sh001_status_t;

/** Panel config snapshot (not a COMBUS wire layout). */
typedef struct sentinel_sh001_config {
    uint16_t entry_delay_s;
    uint16_t exit_delay_s;
    uint16_t siren_timeout_s;
    uint8_t  zone_types[SENTINEL_SH001_ZONE_COUNT]; /* app-defined */
} sentinel_sh001_config_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH001_H */
