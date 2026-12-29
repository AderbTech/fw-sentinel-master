/**
 * @file combus_telemetry.c
 * @brief SH008 / SH009 telemetry encode / decode.
 */
#include "sentinel/combus_telemetry.h"
#include "sentinel/combus_codec.h"

#include <string.h>

int combus_encode_telem_sh008(const combus_telem_sh008_t *t,
                              uint8_t *out, size_t cap)
{
    if (t == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < COMBUS_TELEM_LEN) {
        return COMBUS_ERR_BUF;
    }
    memset(out, 0, COMBUS_TELEM_LEN);
    out[0] = t->status;
    out[1] = t->fault;
    out[2] = t->ev_seq;
    out[3] = t->zone_bits;
    return (int)COMBUS_TELEM_LEN;
}

int combus_decode_telem_sh008(const uint8_t *buf, size_t len,
                              combus_telem_sh008_t *t)
{
    if (buf == NULL || t == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < 4u) {
        return COMBUS_ERR_LEN;
    }
    t->status = buf[0];
    t->fault = buf[1];
    t->ev_seq = buf[2];
    t->zone_bits = buf[3];
    return COMBUS_OK;
}

int combus_encode_telem_sh009(const combus_telem_sh009_t *t,
                              uint8_t *out, size_t cap)
{
    if (t == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (cap < COMBUS_TELEM_LEN) {
        return COMBUS_ERR_BUF;
    }
    memset(out, 0, COMBUS_TELEM_LEN);
    out[0] = t->status;
    out[1] = t->fault;
    out[2] = t->ev_seq;
    out[3] = t->zone;
    combus_put_i16le(&out[4], t->temp_c10);
    combus_put_u16le(&out[6], t->rh_10);
    combus_put_u24le(&out[8], t->pressure_pa & 0xFFFFFFu);
    combus_put_u24le(&out[11], t->lux & 0xFFFFFFu);
    combus_put_u16le(&out[14], t->sound_dB10);
    /* D16–19 already zero */
    return (int)COMBUS_TELEM_LEN;
}

int combus_decode_telem_sh009(const uint8_t *buf, size_t len,
                              combus_telem_sh009_t *t)
{
    if (buf == NULL || t == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < COMBUS_TELEM_LEN) {
        return COMBUS_ERR_LEN;
    }
    t->status = buf[0];
    t->fault = buf[1];
    t->ev_seq = buf[2];
    t->zone = buf[3];
    t->temp_c10 = combus_get_i16le(&buf[4]);
    t->rh_10 = combus_get_u16le(&buf[6]);
    t->pressure_pa = combus_get_u24le(&buf[8]);
    t->lux = combus_get_u24le(&buf[11]);
    t->sound_dB10 = combus_get_u16le(&buf[14]);
    return COMBUS_OK;
}
