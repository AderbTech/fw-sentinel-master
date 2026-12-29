/**
 * @file combus_codec.c
 * @brief COMBUS payload encoders / decoders.
 */
#include "sentinel/combus_codec.h"

#include <string.h>

int combus_encode_poll_reply(const combus_poll_reply_t *r,
                             uint8_t *out, size_t cap)
{
    if (r == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 3u) {
        return COMBUS_ERR_BUF;
    }
    out[0] = r->endpoints;
    out[1] = r->flags;
    out[2] = r->ev_seq;
    return 3;
}

int combus_decode_poll_reply(const uint8_t *buf, size_t len,
                             combus_poll_reply_t *r)
{
    if (buf == NULL || r == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 3u) {
        return COMBUS_ERR_LEN;
    }
    r->endpoints = buf[0];
    r->flags = buf[1];
    r->ev_seq = buf[2];
    return COMBUS_OK;
}

int combus_encode_identify_reply(const combus_identify_reply_t *r,
                                 uint8_t *out, size_t cap)
{
    if (r == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 20u) {
        return COMBUS_ERR_BUF;
    }
    out[0] = r->product_id;
    combus_put_u16le(&out[1], r->caps);
    out[3] = r->zone_mask;
    out[4] = r->fw_major;
    out[5] = r->fw_minor;
    out[6] = r->fw_patch;
    out[7] = r->hw_rev;
    memcpy(&out[8], r->uid, 12u);
    return 20;
}

int combus_decode_identify_reply(const uint8_t *buf, size_t len,
                                 combus_identify_reply_t *r)
{
    if (buf == NULL || r == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 20u) {
        return COMBUS_ERR_LEN;
    }
    r->product_id = buf[0];
    r->caps = combus_get_u16le(&buf[1]);
    r->zone_mask = buf[3];
    r->fw_major = buf[4];
    r->fw_minor = buf[5];
    r->fw_patch = buf[6];
    r->hw_rev = buf[7];
    memcpy(r->uid, &buf[8], 12u);
    return COMBUS_OK;
}

int combus_encode_events_reply(uint8_t count, const combus_event_t *ev,
                               uint8_t *out, size_t cap)
{
    size_t need;
    uint8_t i;

    if (out == NULL || (count > 0u && ev == NULL)) {
        return COMBUS_ERR_NULL;
    }
    if (count > 2u) {
        return COMBUS_ERR_PARAM;
    }
    need = 1u + (size_t)count * 7u;
    if (cap < need) {
        return COMBUS_ERR_BUF;
    }
    out[0] = count;
    for (i = 0; i < count; i++) {
        uint8_t *p = &out[1u + (size_t)i * 7u];
        p[0] = ev[i].seq;
        p[1] = ev[i].endpoint;
        p[2] = ev[i].kind;
        combus_put_u16le(&p[3], ev[i].value);
        combus_put_u16le(&p[5], ev[i].age_ms);
    }
    return (int)need;
}

int combus_decode_events_reply(const uint8_t *buf, size_t len,
                               uint8_t *count, combus_event_t *ev, size_t max_ev)
{
    uint8_t c;
    uint8_t i;

    if (buf == NULL || count == NULL || ev == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 1u) {
        return COMBUS_ERR_LEN;
    }
    c = buf[0];
    if (c > 2u || (size_t)c > max_ev) {
        return COMBUS_ERR_PARAM;
    }
    if (len < 1u + (size_t)c * 7u) {
        return COMBUS_ERR_LEN;
    }
    for (i = 0; i < c; i++) {
        const uint8_t *p = &buf[1u + (size_t)i * 7u];
        ev[i].seq = p[0];
        ev[i].endpoint = p[1];
        ev[i].kind = p[2];
        ev[i].value = combus_get_u16le(&p[3]);
        ev[i].age_ms = combus_get_u16le(&p[5]);
    }
    *count = c;
    return COMBUS_OK;
}

int combus_encode_diag_reply(const combus_diag_reply_t *r,
                             uint8_t *out, size_t cap)
{
    if (r == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 17u) {
        return COMBUS_ERR_BUF;
    }
    combus_put_u32le(&out[0], r->uptime_s);
    combus_put_u16le(&out[4], r->resets);
    out[6] = r->reset_cause;
    combus_put_u32le(&out[7], r->rx_ok);
    combus_put_u16le(&out[11], r->crc_err);
    combus_put_u16le(&out[13], r->vcom_mv);
    combus_put_i16le(&out[15], r->temp_c10);
    return 17;
}

int combus_decode_diag_reply(const uint8_t *buf, size_t len,
                             combus_diag_reply_t *r)
{
    if (buf == NULL || r == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 17u) {
        return COMBUS_ERR_LEN;
    }
    r->uptime_s = combus_get_u32le(&buf[0]);
    r->resets = combus_get_u16le(&buf[4]);
    r->reset_cause = buf[6];
    r->rx_ok = combus_get_u32le(&buf[7]);
    r->crc_err = combus_get_u16le(&buf[11]);
    r->vcom_mv = combus_get_u16le(&buf[13]);
    r->temp_c10 = combus_get_i16le(&buf[15]);
    return COMBUS_OK;
}

int combus_encode_cfg_assign_addr(uint16_t addr, uint8_t *chunk, size_t cap)
{
    if (chunk == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 2u) {
        return COMBUS_ERR_BUF;
    }
    if (addr < COMBUS_ADDR_FIRST_DEVICE) {
        return COMBUS_ERR_PARAM;
    }
    combus_put_u16le(chunk, addr);
    return 2;
}

int combus_encode_cfg_sound_cal(int16_t offset_dB10, uint16_t gain_q88,
                                uint8_t *chunk, size_t cap)
{
    if (chunk == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 4u) {
        return COMBUS_ERR_BUF;
    }
    combus_put_i16le(&chunk[0], offset_dB10);
    combus_put_u16le(&chunk[2], gain_q88);
    return 4;
}

int combus_decode_cfg_assign_addr(const uint8_t *chunk, size_t len, uint16_t *addr)
{
    if (chunk == NULL || addr == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 2u) {
        return COMBUS_ERR_LEN;
    }
    *addr = combus_get_u16le(chunk);
    return COMBUS_OK;
}

int combus_decode_cfg_sound_cal(const uint8_t *chunk, size_t len,
                                int16_t *offset_dB10, uint16_t *gain_q88)
{
    if (chunk == NULL || offset_dB10 == NULL || gain_q88 == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 4u) {
        return COMBUS_ERR_LEN;
    }
    *offset_dB10 = combus_get_i16le(&chunk[0]);
    *gain_q88 = combus_get_u16le(&chunk[2]);
    return COMBUS_OK;
}

int combus_encode_nack(uint8_t reason, uint8_t *out, size_t cap)
{
    if (out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < 1u) {
        return COMBUS_ERR_BUF;
    }
    out[0] = reason;
    return 1;
}

int combus_decode_nack(const uint8_t *buf, size_t len, uint8_t *reason)
{
    if (buf == NULL || reason == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 1u) {
        return COMBUS_ERR_LEN;
    }
    *reason = buf[0];
    return COMBUS_OK;
}
