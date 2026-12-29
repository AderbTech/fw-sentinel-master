/**
 * @file node_encode.c
 * @brief Per-node GET_TELEMETRY encode / decode (SH002, SH007–SH014).
 */
#include "sentinel/nodes.h"

#include <string.h>

/* ---- helpers ------------------------------------------------------------- */

static int encode_hdr_ep(const sentinel_telem_hdr_t *h, uint8_t ep,
                         uint8_t *out, size_t cap, size_t len)
{
    return sentinel_telem_encode_endpoints_only(h, ep, out, cap, len);
}

static int decode_hdr_ep(const uint8_t *buf, size_t len,
                         sentinel_telem_hdr_t *h, uint8_t *ep, size_t need)
{
    if (buf == NULL || h == NULL || ep == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < need) {
        return COMBUS_ERR_LEN;
    }
    sentinel_telem_hdr_decode(buf, h);
    *ep = buf[3];
    return COMBUS_OK;
}

/* ---- SH002 --------------------------------------------------------------- */

int sentinel_sh002_telemetry_encode(const sentinel_sh002_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    int n;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    n = encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH002_TELEM_LEN);
    if (n < 0) {
        return n;
    }
    out[4] = t->last_key;
    out[5] = t->key_flags;
    out[6] = t->backlight;
    return n;
}

int sentinel_sh002_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh002_telemetry_t *t)
{
    int rc;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    rc = decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (len > 4u) {
        t->last_key = buf[4];
    }
    if (len > 5u) {
        t->key_flags = buf[5];
    }
    if (len > 6u) {
        t->backlight = buf[6];
    }
    return COMBUS_OK;
}

/* ---- SH007 --------------------------------------------------------------- */

int sentinel_sh007_telemetry_encode(const sentinel_sh007_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    return encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH007_TELEM_LEN);
}

int sentinel_sh007_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh007_telemetry_t *t)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    return decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
}

/* ---- SH008 --------------------------------------------------------------- */

int sentinel_sh008_telemetry_encode(const sentinel_sh008_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    return encode_hdr_ep(&t->hdr, t->zone_bits, out, cap, SENTINEL_SH008_TELEM_LEN);
}

int sentinel_sh008_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh008_telemetry_t *t)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    return decode_hdr_ep(buf, len, &t->hdr, &t->zone_bits, 4u);
}

/* ---- SH009 --------------------------------------------------------------- */

int sentinel_sh009_telemetry_encode(const sentinel_sh009_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    if (t == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < SENTINEL_SH009_TELEM_LEN) {
        return COMBUS_ERR_BUF;
    }
    memset(out, 0, SENTINEL_SH009_TELEM_LEN);
    sentinel_telem_hdr_encode(&t->hdr, out);
    out[3] = t->zone;
    combus_put_i16le(&out[4], t->temp_c10);
    combus_put_u16le(&out[6], t->rh_10);
    combus_put_u24le(&out[8], t->pressure_pa & 0xFFFFFFu);
    combus_put_u24le(&out[11], t->lux & 0xFFFFFFu);
    combus_put_u16le(&out[14], t->sound_dB10);
    return (int)SENTINEL_SH009_TELEM_LEN;
}

int sentinel_sh009_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh009_telemetry_t *t)
{
    if (buf == NULL || t == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < SENTINEL_SH009_TELEM_LEN) {
        return COMBUS_ERR_LEN;
    }
    memset(t, 0, sizeof(*t));
    sentinel_telem_hdr_decode(buf, &t->hdr);
    t->zone = buf[3];
    t->temp_c10 = combus_get_i16le(&buf[4]);
    t->rh_10 = combus_get_u16le(&buf[6]);
    t->pressure_pa = combus_get_u24le(&buf[8]);
    t->lux = combus_get_u24le(&buf[11]);
    t->sound_dB10 = combus_get_u16le(&buf[14]);
    return COMBUS_OK;
}

/* ---- SH010 --------------------------------------------------------------- */

int sentinel_sh010_telemetry_encode(const sentinel_sh010_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    int n;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    n = encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH010_TELEM_LEN);
    if (n < 0) {
        return n;
    }
    out[4] = t->pir_level;
    out[5] = t->mw_level;
    return n;
}

int sentinel_sh010_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh010_telemetry_t *t)
{
    int rc;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    rc = decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (len > 4u) {
        t->pir_level = buf[4];
    }
    if (len > 5u) {
        t->mw_level = buf[5];
    }
    return COMBUS_OK;
}

/* ---- SH011 --------------------------------------------------------------- */

int sentinel_sh011_telemetry_encode(const sentinel_sh011_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    int n;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    n = encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH011_TELEM_LEN);
    if (n < 0) {
        return n;
    }
    out[4] = t->alignment_q;
    out[5] = t->distance_dm;
    return n;
}

int sentinel_sh011_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh011_telemetry_t *t)
{
    int rc;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    rc = decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (len > 4u) {
        t->alignment_q = buf[4];
    }
    if (len > 5u) {
        t->distance_dm = buf[5];
    }
    return COMBUS_OK;
}

/* ---- SH012 --------------------------------------------------------------- */

int sentinel_sh012_telemetry_encode(const sentinel_sh012_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    int n;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    n = encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH012_TELEM_LEN);
    if (n < 0) {
        return n;
    }
    out[4] = t->confidence;
    out[5] = t->direction;
    return n;
}

int sentinel_sh012_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh012_telemetry_t *t)
{
    int rc;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    rc = decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (len > 4u) {
        t->confidence = buf[4];
    }
    if (len > 5u) {
        t->direction = buf[5];
    }
    return COMBUS_OK;
}

/* ---- SH013 --------------------------------------------------------------- */

int sentinel_sh013_telemetry_encode(const sentinel_sh013_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    return encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH013_TELEM_LEN);
}

int sentinel_sh013_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh013_telemetry_t *t)
{
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    return decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
}

/* ---- SH014 --------------------------------------------------------------- */

int sentinel_sh014_telemetry_encode(const sentinel_sh014_telemetry_t *t,
                                    uint8_t *out, size_t cap)
{
    int n;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    n = encode_hdr_ep(&t->hdr, t->endpoints, out, cap, SENTINEL_SH014_TELEM_LEN);
    if (n < 0) {
        return n;
    }
    out[4] = t->imu_present;
    return n;
}

int sentinel_sh014_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh014_telemetry_t *t)
{
    int rc;
    if (t == NULL) {
        return COMBUS_ERR_NULL;
    }
    memset(t, 0, sizeof(*t));
    rc = decode_hdr_ep(buf, len, &t->hdr, &t->endpoints, 4u);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (len > 4u) {
        t->imu_present = buf[4];
    }
    return COMBUS_OK;
}
