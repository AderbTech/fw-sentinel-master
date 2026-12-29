/**
 * @file combus_telemetry.h
 * @brief SH008 / SH009 GET_TELEMETRY encoders (SEN-PRO-001 §5.5, DEC-59).
 *
 * Prefer the portfolio types in sentinel/nodes/ for new code. These flat
 * structs remain for existing Master/Workbench call sites.
 */
#ifndef SENTINEL_COMBUS_TELEMETRY_H
#define SENTINEL_COMBUS_TELEMETRY_H

#include "sentinel/combus_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COMBUS_TELEM_LEN             20u

/**
 * SH008 Expander telemetry (4 octets used of common layout):
 *   D0 STATUS, D1 FAULT, D2 EV_SEQ, D3 zone bits (alarm per zone),
 *   remaining octets 0. Zone supervision detail is in events/diag.
 * Wire-compatible with sentinel_sh008_telemetry_t.
 */
typedef struct combus_telem_sh008 {
    uint8_t status;
    uint8_t fault;
    uint8_t ev_seq;
    uint8_t zone_bits;   /* bit n = zone n+1 in ALARM */
} combus_telem_sh008_t;

/**
 * SH009 Atmo 20-octet telemetry (DEC-58/59):
 *   D0 STATUS, D1 FAULT, D2 EV_SEQ, D3 zone,
 *   D4–5 temp i16 0.1°C, D6–7 rh u16 0.1%RH,
 *   D8–10 pressure u24 Pa, D11–13 lux u24 lux,
 *   D14–15 sound u16 0.1 dB SPL, D16–19 reserved 0.
 * Wire-compatible with sentinel_sh009_telemetry_t.
 */
typedef struct combus_telem_sh009 {
    uint8_t  status;
    uint8_t  fault;
    uint8_t  ev_seq;
    uint8_t  zone;
    int16_t  temp_c10;
    uint16_t rh_10;
    uint32_t pressure_pa;  /* 24-bit used */
    uint32_t lux;          /* 24-bit used */
    uint16_t sound_dB10;
} combus_telem_sh009_t;

int combus_encode_telem_sh008(const combus_telem_sh008_t *t,
                              uint8_t *out, size_t cap);
int combus_decode_telem_sh008(const uint8_t *buf, size_t len,
                              combus_telem_sh008_t *t);

int combus_encode_telem_sh009(const combus_telem_sh009_t *t,
                              uint8_t *out, size_t cap);
int combus_decode_telem_sh009(const uint8_t *buf, size_t len,
                              combus_telem_sh009_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_TELEMETRY_H */
