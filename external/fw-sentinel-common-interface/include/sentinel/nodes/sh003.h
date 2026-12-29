/**
 * @file nodes/sh003.h
 * @brief SH003 Display panel — not a COMBUS slave (link TBD, Phase 3).
 */
#ifndef SENTINEL_NODES_SH003_H
#define SENTINEL_NODES_SH003_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Host→display status payload (not COMBUS wire; DRAFT). */
typedef struct sentinel_sh003_status {
    uint8_t  armed;
    uint8_t  fault;
    uint8_t  lines_used;        /* how many text lines valid */
    char     line0[24];
    char     line1[24];
} sentinel_sh003_status_t;

typedef struct sentinel_sh003_config {
    uint8_t brightness;
    uint8_t contrast;
} sentinel_sh003_config_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH003_H */
