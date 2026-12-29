/**
 * @file combus_frame.h
 * @brief COMBUS Rev 0.9 wire framing encode / decode.
 */
#ifndef SENTINEL_COMBUS_FRAME_H
#define SENTINEL_COMBUS_FRAME_H

#include "sentinel/combus_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Encode @p frame into @p out (up to COMBUS_MAX_FRAME bytes).
 * @return number of bytes written, or negative combus_status_t.
 */
int combus_frame_encode(const combus_frame_t *frame, uint8_t *out, size_t out_cap);

/**
 * Decode a complete wire buffer into @p frame.
 * Validates sync and CRC.
 * @return COMBUS_OK or negative combus_status_t.
 */
int combus_frame_decode(const uint8_t *buf, size_t len, combus_frame_t *frame);

/**
 * Streaming byte feeder: feed one octet; returns 1 when a full valid frame
 * is ready in @p frame, 0 while collecting, negative on hard error (CRC etc.
 * after a candidate frame is assembled — collector resets).
 */
typedef struct combus_frame_collector {
    uint8_t  buf[COMBUS_MAX_FRAME];
    uint8_t  idx;
    uint8_t  expect;   /* 0 until LEN known, then total frame length */
    uint8_t  sync_state;
} combus_frame_collector_t;

void combus_frame_collector_reset(combus_frame_collector_t *c);
int  combus_frame_collector_feed(combus_frame_collector_t *c, uint8_t byte,
                                 combus_frame_t *frame);

/** True if CMD has the reply direction bit set. */
static inline bool combus_cmd_is_reply(uint8_t cmd)
{
    return (cmd & COMBUS_CMD_DIR_REPLY) != 0;
}

/** Build reply CMD from request code. */
static inline uint8_t combus_cmd_reply(uint8_t code)
{
    return (uint8_t)((code & COMBUS_CMD_CODE_MASK) | COMBUS_CMD_DIR_REPLY);
}

/** Strip direction bit. */
static inline uint8_t combus_cmd_code(uint8_t cmd)
{
    return (uint8_t)(cmd & COMBUS_CMD_CODE_MASK);
}

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_FRAME_H */
