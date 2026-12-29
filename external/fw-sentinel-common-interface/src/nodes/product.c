/**
 * @file product.c
 * @brief Static product registry SH001–SH015.
 */
#include "sentinel/product.h"

/* Telem lengths are 20 for all draft/decided COMBUS layouts (DEC-59 budget). */
#define TELEM20 20u

static const sentinel_product_info_t k_products[] = {
    {
        SENTINEL_PRODUCT_SH001, "SH001", "Main controller",
        SENTINEL_LINK_HOST, 0, 0xFFu, 0, SENTINEL_LAYOUT_NONE,
        false, true, "COMBUS host; not a slave"
    },
    {
        SENTINEL_PRODUCT_SH002, "SH002", "Keypad (Halo)",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_KEYPAD, 0x0Fu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "DEC-48 COMBUS node; telem layout DRAFT"
    },
    {
        SENTINEL_PRODUCT_SH003, "SH003", "Display panel",
        SENTINEL_LINK_TBD, COMBUS_CAP_DISPLAY, 0, 0, SENTINEL_LAYOUT_NONE,
        false, false, "Phase 3; not COMBUS"
    },
    {
        SENTINEL_PRODUCT_SH004, "SH004", "Control center",
        SENTINEL_LINK_WL, COMBUS_CAP_WL, 0, 0, SENTINEL_LAYOUT_NONE,
        false, false, "WL host; Phase 3"
    },
    {
        SENTINEL_PRODUCT_SH005, "SH005", "Earlier panel (reference)",
        SENTINEL_LINK_NONE, 0, 0, 0, SENTINEL_LAYOUT_NONE,
        false, false, "Reference only"
    },
    {
        SENTINEL_PRODUCT_SH006, "SH006", "Contact (wireless)",
        SENTINEL_LINK_WL, COMBUS_CAP_WL | COMBUS_CAP_IMU, 0x1Fu,
        0, SENTINEL_LAYOUT_NONE,
        false, true, "WL twin of SH014; parked Phase 3"
    },
    {
        SENTINEL_PRODUCT_SH007, "SH007", "Glass",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_MIC, 0x07u,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "Acoustic glass-break; telem DRAFT header+EP"
    },
    {
        SENTINEL_PRODUCT_SH008, "SH008", "Expander",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_ZONES, 0xFFu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "8 DEOL zones; DEC-59 header + zone bits"
    },
    {
        SENTINEL_PRODUCT_SH009, "SH009", "Atmo",
        SENTINEL_LINK_COMBUS,
        COMBUS_CAP_CLIMATE | COMBUS_CAP_LEAK | COMBUS_CAP_TELEMETRY,
        0xF7u, TELEM20, SENTINEL_LAYOUT_DECIDED,
        true, false, "20-octet telem Decided DEC-58/59; Class B"
    },
    {
        SENTINEL_PRODUCT_SH010, "SH010", "Eye Dual",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_PIR_MW | COMBUS_CAP_ANTIMASK, 0x07u,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "PIR+MW; telem DRAFT"
    },
    {
        SENTINEL_PRODUCT_SH011, "SH011", "Vector",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_BEAM | COMBUS_CAP_TELEMETRY, 0x0Fu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "Dual beam RX; alignment telem DRAFT"
    },
    {
        SENTINEL_PRODUCT_SH012, "SH012", "Eye Pro",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_MMWAVE | COMBUS_CAP_TELEMETRY, 0x0Fu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "24 GHz occupancy; telem DRAFT"
    },
    {
        SENTINEL_PRODUCT_SH013, "SH013", "Flood",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_MMWAVE | COMBUS_CAP_LAMP, 0x0Fu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "No telem blob rev1; header+EP DRAFT shape"
    },
    {
        SENTINEL_PRODUCT_SH014, "SH014", "Contact Plus",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_IMU, 0x0Fu,
        TELEM20, SENTINEL_LAYOUT_DRAFT,
        true, true, "Reed+shock+tilt; no telem blob; header+EP DRAFT"
    },
    {
        SENTINEL_PRODUCT_SH015, "SH015", "Particle (reserved)",
        SENTINEL_LINK_COMBUS, COMBUS_CAP_TELEMETRY, 0, 0, SENTINEL_LAYOUT_NONE,
        true, false, "Reserved portfolio slot"
    },
};

const sentinel_product_info_t *sentinel_product_info(sentinel_product_id_t id)
{
    size_t i;
    for (i = 0; i < sizeof(k_products) / sizeof(k_products[0]); i++) {
        if (k_products[i].id == id) {
            return &k_products[i];
        }
    }
    return NULL;
}

bool sentinel_product_is_combus_slave(sentinel_product_id_t id)
{
    const sentinel_product_info_t *p = sentinel_product_info(id);
    return (p != NULL) && p->combus_slave;
}

const char *sentinel_product_short_name(sentinel_product_id_t id)
{
    const sentinel_product_info_t *p = sentinel_product_info(id);
    return (p != NULL) ? p->short_name : "?";
}
