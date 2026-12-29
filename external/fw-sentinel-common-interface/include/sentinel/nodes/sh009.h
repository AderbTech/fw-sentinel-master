/**
 * @file nodes/sh009.h
 * @brief SH009 Atmo — climate / IAQ / light / sound (product id 9).
 *
 * Telemetry layout Decided (DEC-58/59): 20 octets.
 */
#ifndef SENTINEL_NODES_SH009_H
#define SENTINEL_NODES_SH009_H

#include "sentinel/nodes/common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SENTINEL_SH009_TELEM_LEN     20u

#define SENTINEL_SH009_EP_FREEZE     0x01u
#define SENTINEL_SH009_EP_HEAT       0x02u
#define SENTINEL_SH009_EP_LEAK       0x04u
#define SENTINEL_SH009_EP_RESERVED3  0x08u
#define SENTINEL_SH009_EP_IAQ        0x10u
#define SENTINEL_SH009_EP_TX_CONTACT 0x20u
#define SENTINEL_SH009_EP_TAMPER     0x40u
#define SENTINEL_SH009_EP_BUS_FAULT  0x80u

/** Doc endpoints use bits 0,1,2,4,5,6,7 → mask 0xF7. */
#define SENTINEL_SH009_ZONE_MASK     0xF7u

#define SENTINEL_SH009_CAPS \
    (COMBUS_CAP_CLIMATE | COMBUS_CAP_LEAK | COMBUS_CAP_TELEMETRY)

#define SENTINEL_SH009_FAULT_SENS    COMBUS_FAULT_SENS_FLT
#define SENTINEL_SH009_FAULT_BUS     COMBUS_FAULT_BUS_FLT

typedef struct sentinel_sh009_telemetry {
    sentinel_telem_hdr_t hdr;
    uint8_t  zone;              /* D3 endpoint bits */
    int16_t  temp_c10;          /* D4–5 0.1 °C */
    uint16_t rh_10;             /* D6–7 0.1 %RH */
    uint32_t pressure_pa;       /* D8–10 u24 Pa */
    uint32_t lux;               /* D11–13 u24 lux */
    uint16_t sound_dB10;        /* D14–15 0.1 dB SPL */
    /* D16–19 reserved 0 */
} sentinel_sh009_telemetry_t;

typedef struct sentinel_sh009_config {
    int16_t  freeze_c10;
    int16_t  heat_c10;
    uint8_t  iaq_threshold;     /* 1–5 AQI step */
    uint16_t telem_interval_s;  /* default 60 */
    int16_t  sound_offset_dB10; /* DEC-154 */
    uint16_t sound_gain_q88;    /* DEC-154; 0x0100 = 1.0 */
} sentinel_sh009_config_t;

/** Encode Decided 20-octet SH009 body. @return 20 or negative status. */
int sentinel_sh009_telemetry_encode(const sentinel_sh009_telemetry_t *t,
                                    uint8_t *out, size_t cap);
int sentinel_sh009_telemetry_decode(const uint8_t *buf, size_t len,
                                    sentinel_sh009_telemetry_t *t);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_NODES_SH009_H */
