/**
 * @file combus_codec.h
 * @brief Little-endian encoders / decoders for COMBUS command payloads.
 *
 * Safe unaligned put/get helpers plus POLL, IDENTIFY, event, SET/GET_CONFIG,
 * LOCATE, GET_DIAG, NACK, and SYNC_TIME codecs. Telemetry bodies live in
 * @c nodes/ and @c combus_telemetry.h.
 */
#ifndef SENTINEL_COMBUS_CODEC_H
#define SENTINEL_COMBUS_CODEC_H

#include "sentinel/combus_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- LE helpers (safe, unaligned) ---------------------------------------- */

static inline void combus_put_u16le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
}

static inline void combus_put_u24le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
}

static inline void combus_put_u32le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static inline void combus_put_i16le(uint8_t *p, int16_t v)
{
    combus_put_u16le(p, (uint16_t)v);
}

static inline uint16_t combus_get_u16le(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static inline uint32_t combus_get_u24le(const uint8_t *p)
{
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16);
}

static inline uint32_t combus_get_u32le(const uint8_t *p)
{
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

static inline int16_t combus_get_i16le(const uint8_t *p)
{
    return (int16_t)combus_get_u16le(p);
}

/* ---- POLL ---------------------------------------------------------------- */

int combus_encode_poll_reply(const combus_poll_reply_t *r,
                             uint8_t *out, size_t cap);
int combus_decode_poll_reply(const uint8_t *buf, size_t len,
                             combus_poll_reply_t *r);

/* ---- IDENTIFY ------------------------------------------------------------ */

int combus_encode_identify_reply(const combus_identify_reply_t *r,
                                 uint8_t *out, size_t cap);
int combus_decode_identify_reply(const uint8_t *buf, size_t len,
                                 combus_identify_reply_t *r);

/* ---- Events -------------------------------------------------------------- */

int combus_encode_events_reply(uint8_t count, const combus_event_t *ev,
                               uint8_t *out, size_t cap);
int combus_decode_events_reply(const uint8_t *buf, size_t len,
                               uint8_t *count, combus_event_t *ev, size_t max_ev);

/* ---- Diag ---------------------------------------------------------------- */

int combus_encode_diag_reply(const combus_diag_reply_t *r,
                             uint8_t *out, size_t cap);
int combus_decode_diag_reply(const uint8_t *buf, size_t len,
                             combus_diag_reply_t *r);

/* ---- SET_CONFIG helpers -------------------------------------------------- */

/** Encode address-assignment chunk (offset 0, 2 octets). */
int combus_encode_cfg_assign_addr(uint16_t addr, uint8_t *chunk, size_t cap);

/** Encode sound calibration chunk (offset, gain). */
int combus_encode_cfg_sound_cal(int16_t offset_dB10, uint16_t gain_q88,
                                uint8_t *chunk, size_t cap);

int combus_decode_cfg_assign_addr(const uint8_t *chunk, size_t len, uint16_t *addr);
int combus_decode_cfg_sound_cal(const uint8_t *chunk, size_t len,
                                int16_t *offset_dB10, uint16_t *gain_q88);

/* ---- NACK ---------------------------------------------------------------- */

int combus_encode_nack(uint8_t reason, uint8_t *out, size_t cap);
int combus_decode_nack(const uint8_t *buf, size_t len, uint8_t *reason);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_CODEC_H */
