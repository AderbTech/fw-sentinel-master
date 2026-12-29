/**
 * @file nodes/sh004.h
 * @brief SH004 Control center — WL radio host (Phase 3); not COMBUS.
 */
#ifndef SENTINEL_NODES_SH004_H
#define SENTINEL_NODES_SH004_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct sentinel_sh004_status {
    uint8_t  wl_up;
    uint16_t wl_peers;
    uint16_t rssi_dbm_x10;      /* signed via cast when needed */
    uint8_t  fault;
} sentinel_sh004_status_t;

typedef struct sentinel_sh004_config {
    uint32_t wl_channel_hz;     /* TBD */
    uint8_t  tx_power;
} sentinel_sh004_config_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH004_H */
