/**
 * @file telemetry_dispatch.c
 * @brief Product-keyed telemetry encode / decode dispatcher.
 */
#include "sentinel/nodes/telemetry.h"

#include <string.h>

uint8_t sentinel_telemetry_len(sentinel_product_id_t product)
{
    const sentinel_product_info_t *info = sentinel_product_info(product);
    if (info == NULL) {
        return 0;
    }
    return info->telem_len;
}

int sentinel_telemetry_encode(sentinel_product_id_t product,
                              const sentinel_node_telemetry_t *in,
                              uint8_t *out, size_t cap)
{
    if (in == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }

    switch (product) {
    case SENTINEL_PRODUCT_SH002:
        return sentinel_sh002_telemetry_encode(&in->u.sh002, out, cap);
    case SENTINEL_PRODUCT_SH007:
        return sentinel_sh007_telemetry_encode(&in->u.sh007, out, cap);
    case SENTINEL_PRODUCT_SH008:
        return sentinel_sh008_telemetry_encode(&in->u.sh008, out, cap);
    case SENTINEL_PRODUCT_SH009:
        return sentinel_sh009_telemetry_encode(&in->u.sh009, out, cap);
    case SENTINEL_PRODUCT_SH010:
        return sentinel_sh010_telemetry_encode(&in->u.sh010, out, cap);
    case SENTINEL_PRODUCT_SH011:
        return sentinel_sh011_telemetry_encode(&in->u.sh011, out, cap);
    case SENTINEL_PRODUCT_SH012:
        return sentinel_sh012_telemetry_encode(&in->u.sh012, out, cap);
    case SENTINEL_PRODUCT_SH013:
        return sentinel_sh013_telemetry_encode(&in->u.sh013, out, cap);
    case SENTINEL_PRODUCT_SH014:
        return sentinel_sh014_telemetry_encode(&in->u.sh014, out, cap);
    default:
        return COMBUS_ERR_STATE;
    }
}

int sentinel_telemetry_decode(sentinel_product_id_t product,
                              const uint8_t *buf, size_t len,
                              sentinel_node_telemetry_t *out)
{
    int rc;

    if (buf == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(out, 0, sizeof(*out));
    out->product = product;

    switch (product) {
    case SENTINEL_PRODUCT_SH002:
        rc = sentinel_sh002_telemetry_decode(buf, len, &out->u.sh002);
        break;
    case SENTINEL_PRODUCT_SH007:
        rc = sentinel_sh007_telemetry_decode(buf, len, &out->u.sh007);
        break;
    case SENTINEL_PRODUCT_SH008:
        rc = sentinel_sh008_telemetry_decode(buf, len, &out->u.sh008);
        break;
    case SENTINEL_PRODUCT_SH009:
        rc = sentinel_sh009_telemetry_decode(buf, len, &out->u.sh009);
        break;
    case SENTINEL_PRODUCT_SH010:
        rc = sentinel_sh010_telemetry_decode(buf, len, &out->u.sh010);
        break;
    case SENTINEL_PRODUCT_SH011:
        rc = sentinel_sh011_telemetry_decode(buf, len, &out->u.sh011);
        break;
    case SENTINEL_PRODUCT_SH012:
        rc = sentinel_sh012_telemetry_decode(buf, len, &out->u.sh012);
        break;
    case SENTINEL_PRODUCT_SH013:
        rc = sentinel_sh013_telemetry_decode(buf, len, &out->u.sh013);
        break;
    case SENTINEL_PRODUCT_SH014:
        rc = sentinel_sh014_telemetry_decode(buf, len, &out->u.sh014);
        break;
    default:
        return COMBUS_ERR_STATE;
    }
    return rc;
}
