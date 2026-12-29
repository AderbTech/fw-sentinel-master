/**
 * @file nodes/telemetry.h
 * @brief Tagged-union GET_TELEMETRY for all known COMBUS nodes.
 *
 * @c sentinel_telemetry_encode / @c decode dispatch on @c product to the
 * matching @c sentinel_sh0xx_telemetry_* codec. Non-COMBUS products return
 * @c COMBUS_ERR_STATE.
 */
#ifndef SENTINEL_NODES_TELEMETRY_H
#define SENTINEL_NODES_TELEMETRY_H

#include "sentinel/nodes/sh002.h"
#include "sentinel/nodes/sh007.h"
#include "sentinel/nodes/sh008.h"
#include "sentinel/nodes/sh009.h"
#include "sentinel/nodes/sh010.h"
#include "sentinel/nodes/sh011.h"
#include "sentinel/nodes/sh012.h"
#include "sentinel/nodes/sh013.h"
#include "sentinel/nodes/sh014.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Product-keyed telemetry union.
 * Non-COMBUS / no-layout products leave @c product set and use @c raw only
 * when a future layout is assigned.
 */
typedef struct sentinel_node_telemetry {
    sentinel_product_id_t product;
    union {
        sentinel_sh002_telemetry_t sh002;
        sentinel_sh007_telemetry_t sh007;
        sentinel_sh008_telemetry_t sh008;
        sentinel_sh009_telemetry_t sh009;
        sentinel_sh010_telemetry_t sh010;
        sentinel_sh011_telemetry_t sh011;
        sentinel_sh012_telemetry_t sh012;
        sentinel_sh013_telemetry_t sh013;
        sentinel_sh014_telemetry_t sh014;
        uint8_t raw[COMBUS_MAX_PAYLOAD];
    } u;
} sentinel_node_telemetry_t;

/**
 * Encode telemetry for @p product into @p out.
 * @return bytes written, or negative combus_status_t.
 *         COMBUS_ERR_STATE if product has no COMBUS telem layout.
 */
int sentinel_telemetry_encode(sentinel_product_id_t product,
                              const sentinel_node_telemetry_t *in,
                              uint8_t *out, size_t cap);

/**
 * Decode @p buf as telemetry for @p product into @p out (sets out->product).
 */
int sentinel_telemetry_decode(sentinel_product_id_t product,
                              const uint8_t *buf, size_t len,
                              sentinel_node_telemetry_t *out);

/** Expected payload length for @p product (0 if none). */
uint8_t sentinel_telemetry_len(sentinel_product_id_t product);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_TELEMETRY_H */
