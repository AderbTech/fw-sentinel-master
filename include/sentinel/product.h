/**
 * @file product.h
 * @brief Sentinel product registry (SH001–SH014) — IDs, caps, metadata.
 *
 * Product IDs 7–14 are Decided for COMBUS slaves (SEN-PRO-001 §5.3).
 * IDs 1–6 are reserved in §5.3, but SH002 is a COMBUS node (DEC-48) so id 2
 * is used for the keypad; SH001/3/4/5/6 remain non-slave / reference / WL.
 */
#ifndef SENTINEL_PRODUCT_H
#define SENTINEL_PRODUCT_H

#include "sentinel/combus_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Typed product identifier (matches IDENTIFY product_id octet). */
typedef enum sentinel_product_id {
    SENTINEL_PRODUCT_NONE   = 0,
    SENTINEL_PRODUCT_SH001  = COMBUS_PRODUCT_SH001, /* Panel / COMBUS host */
    SENTINEL_PRODUCT_SH002  = COMBUS_PRODUCT_SH002, /* Keypad (Halo) — COMBUS */
    SENTINEL_PRODUCT_SH003  = COMBUS_PRODUCT_SH003, /* Display — not COMBUS */
    SENTINEL_PRODUCT_SH004  = COMBUS_PRODUCT_SH004, /* Control center — WL host */
    SENTINEL_PRODUCT_SH005  = COMBUS_PRODUCT_SH005, /* Reference-only panel set */
    SENTINEL_PRODUCT_SH006  = COMBUS_PRODUCT_SH006, /* Wireless contact — WL */
    SENTINEL_PRODUCT_SH007  = COMBUS_PRODUCT_SH007, /* Glass-break */
    SENTINEL_PRODUCT_SH008  = COMBUS_PRODUCT_SH008, /* 8-zone expander */
    SENTINEL_PRODUCT_SH009  = COMBUS_PRODUCT_SH009, /* Atmo */
    SENTINEL_PRODUCT_SH010  = COMBUS_PRODUCT_SH010, /* Eye Dual */
    SENTINEL_PRODUCT_SH011  = COMBUS_PRODUCT_SH011, /* Vector */
    SENTINEL_PRODUCT_SH012  = COMBUS_PRODUCT_SH012, /* Eye Pro */
    SENTINEL_PRODUCT_SH013  = COMBUS_PRODUCT_SH013, /* Flood */
    SENTINEL_PRODUCT_SH014  = COMBUS_PRODUCT_SH014, /* Contact Plus */
    SENTINEL_PRODUCT_SH015  = 15,                   /* Particle — reserved */
    SENTINEL_PRODUCT_COUNT  = 16
} sentinel_product_id_t;

/** How the product attaches to the system. */
typedef enum sentinel_link_kind {
    SENTINEL_LINK_NONE = 0,     /* reference / not a live product */
    SENTINEL_LINK_HOST,         /* COMBUS master (SH001) */
    SENTINEL_LINK_COMBUS,       /* COMBUS slave node */
    SENTINEL_LINK_WL,           /* wireless 869 MHz */
    SENTINEL_LINK_TBD           /* link not decided */
} sentinel_link_kind_t;

/** Telemetry layout maturity. */
typedef enum sentinel_layout_status {
    SENTINEL_LAYOUT_NONE = 0,   /* no GET_TELEMETRY body (or non-slave) */
    SENTINEL_LAYOUT_DECIDED,    /* wire offsets locked (SH009) */
    SENTINEL_LAYOUT_DRAFT       /* proposed under 20/24-octet budget */
} sentinel_layout_status_t;

typedef struct sentinel_product_info {
    sentinel_product_id_t   id;
    const char             *short_name;      /* e.g. "SH009" */
    const char             *name;            /* e.g. "Atmo" */
    sentinel_link_kind_t    link;
    uint16_t                default_caps;
    uint8_t                 default_zone_mask;
    uint8_t                 telem_len;       /* GET_TELEMETRY payload octets */
    sentinel_layout_status_t layout;
    bool                    combus_slave;
    bool                    class_a;         /* alarm-class poll every cycle */
    const char             *notes;           /* brief; may mention DRAFT */
} sentinel_product_info_t;

/** Look up static metadata; returns NULL if id unknown. */
const sentinel_product_info_t *sentinel_product_info(sentinel_product_id_t id);

/** True if @p id is a COMBUS slave that may answer IDENTIFY/POLL. */
bool sentinel_product_is_combus_slave(sentinel_product_id_t id);

/** Short name or "?" */
const char *sentinel_product_short_name(sentinel_product_id_t id);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_PRODUCT_H */
