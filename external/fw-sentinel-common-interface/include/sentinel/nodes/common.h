/**
 * @file nodes/common.h
 * @brief Shared node telemetry header (DEC-59) and helpers.
 *
 * Every COMBUS GET_TELEMETRY body starts with STATUS / FAULT / EV_SEQ.
 * Draft layouts typically zero-fill to 20 octets after the product fields.
 */
#ifndef SENTINEL_NODES_COMMON_H
#define SENTINEL_NODES_COMMON_H

#include "sentinel/combus_types.h"
#include "sentinel/combus_codec.h"
#include "sentinel/product.h"

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Common GET_TELEMETRY header on every COMBUS node (DEC-59). */
typedef struct sentinel_telem_hdr {
    uint8_t status;  /* D0 — COMBUS_STATUS_* */
    uint8_t fault;   /* D1 — COMBUS_FAULT_* */
    uint8_t ev_seq;  /* D2 */
} sentinel_telem_hdr_t;

/** Default GET_TELEMETRY size used by draft layouts (20-octet data budget). */
#define SENTINEL_TELEM_LEN_DEFAULT   20u

static inline void sentinel_telem_hdr_encode(const sentinel_telem_hdr_t *h,
                                             uint8_t *out)
{
    out[0] = h->status;
    out[1] = h->fault;
    out[2] = h->ev_seq;
}

static inline void sentinel_telem_hdr_decode(const uint8_t *buf,
                                             sentinel_telem_hdr_t *h)
{
    h->status = buf[0];
    h->fault = buf[1];
    h->ev_seq = buf[2];
}

/** Zero-fill @p out to @p len then write common header + D3 endpoints. */
static inline int sentinel_telem_encode_endpoints_only(
    const sentinel_telem_hdr_t *h, uint8_t endpoints,
    uint8_t *out, size_t cap, size_t len)
{
    if (h == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < len || len < 4u) {
        return COMBUS_ERR_BUF;
    }
    memset(out, 0, len);
    sentinel_telem_hdr_encode(h, out);
    out[3] = endpoints;
    return (int)len;
}

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_COMMON_H */
