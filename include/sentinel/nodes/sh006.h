/**
 * @file nodes/sh006.h
 * @brief SH006 Contact (wireless) — STM32WL33 / WL 869 MHz (parked Phase 3).
 *
 * Sensing twin of SH014. Not a COMBUS slave. Endpoint model matches SH014
 * for Workbench / WL frame reuse; no COMBUS GET_TELEMETRY.
 */
#ifndef SENTINEL_NODES_SH006_H
#define SENTINEL_NODES_SH006_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH006_EP_OPENING    0x01u
#define SENTINEL_SH006_EP_SHOCK      0x02u
#define SENTINEL_SH006_EP_TILT       0x04u
#define SENTINEL_SH006_EP_TAMPER     0x08u
#define SENTINEL_SH006_EP_EXT_NC     0x10u  /* optional external NC */

#define SENTINEL_SH006_ZONE_MASK     0x1Fu

typedef struct sentinel_sh006_state {
    uint8_t endpoints;
    uint8_t battery_pct;        /* 0–100; WL path */
    int8_t  rssi_dbm;
    uint8_t imu_present;        /* 0 if DNP */
} sentinel_sh006_state_t;

typedef struct sentinel_sh006_config {
    uint8_t  tilt_enable;
    uint8_t  shock_sensitivity; /* 0–255 DRAFT */
    uint16_t shock_debounce_ms;
    uint16_t report_period_s;
} sentinel_sh006_config_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH006_H */
