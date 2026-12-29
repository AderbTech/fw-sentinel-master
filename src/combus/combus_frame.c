/**
 * @file combus_frame.c
 * @brief COMBUS Rev 0.9 wire framing.
 */
#include "sentinel/combus_frame.h"
#include "sentinel/combus_crc.h"
#include "sentinel/combus_codec.h"

#include <string.h>

int combus_frame_encode(const combus_frame_t *frame, uint8_t *out, size_t out_cap)
{
    uint8_t hdr[COMBUS_HEADER_LEN];
    uint16_t crc;
    size_t total;

    if (frame == NULL || out == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (frame->len > COMBUS_MAX_PAYLOAD) {
        return COMBUS_ERR_LEN;
    }

    total = (size_t)COMBUS_SYNC_LEN + COMBUS_HEADER_LEN + frame->len + COMBUS_CRC_LEN;
    if (out_cap < total) {
        return COMBUS_ERR_BUF;
    }

    out[0] = COMBUS_SYNC0;
    out[1] = COMBUS_SYNC1;
    combus_put_u16le(&out[2], frame->addr);
    out[4] = frame->cmd;
    out[5] = frame->len;

    hdr[0] = out[2];
    hdr[1] = out[3];
    hdr[2] = out[4];
    hdr[3] = out[5];

    if (frame->len > 0u) {
        memcpy(&out[6], frame->payload, frame->len);
    }

    crc = combus_crc16_update(0xFFFFu, hdr, COMBUS_HEADER_LEN);
    if (frame->len > 0u) {
        crc = combus_crc16_update(crc, frame->payload, frame->len);
    }
    combus_put_u16le(&out[6u + frame->len], crc);

    return (int)total;
}

int combus_frame_decode(const uint8_t *buf, size_t len, combus_frame_t *frame)
{
    uint8_t plen;
    size_t total;
    uint16_t crc_rx;
    uint16_t crc_calc;

    if (buf == NULL || frame == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (len < COMBUS_OVERHEAD) {
        return COMBUS_ERR_LEN;
    }
    if (buf[0] != COMBUS_SYNC0 || buf[1] != COMBUS_SYNC1) {
        return COMBUS_ERR_SYNC;
    }

    plen = buf[5];
    if (plen > COMBUS_MAX_PAYLOAD) {
        return COMBUS_ERR_LEN;
    }
    total = (size_t)COMBUS_SYNC_LEN + COMBUS_HEADER_LEN + plen + COMBUS_CRC_LEN;
    if (len < total) {
        return COMBUS_ERR_LEN;
    }

    crc_rx = combus_get_u16le(&buf[6u + plen]);
    crc_calc = combus_crc16(&buf[2], (size_t)COMBUS_HEADER_LEN + plen);
    if (crc_rx != crc_calc) {
        return COMBUS_ERR_CRC;
    }

    frame->addr = combus_get_u16le(&buf[2]);
    frame->cmd = buf[4];
    frame->len = plen;
    if (plen > 0u) {
        memcpy(frame->payload, &buf[6], plen);
    }

    return COMBUS_OK;
}

void combus_frame_collector_reset(combus_frame_collector_t *c)
{
    if (c == NULL) {
        return;
    }
    c->idx = 0;
    c->expect = 0;
    c->sync_state = 0;
}

int combus_frame_collector_feed(combus_frame_collector_t *c, uint8_t byte,
                                combus_frame_t *frame)
{
    if (c == NULL || frame == NULL) {
        return COMBUS_ERR_NULL;
    }

    /* Hunt for sync A5 58 */
    if (c->sync_state == 0u) {
        if (byte == COMBUS_SYNC0) {
            c->buf[0] = byte;
            c->idx = 1;
            c->sync_state = 1;
        }
        return 0;
    }
    if (c->sync_state == 1u) {
        if (byte == COMBUS_SYNC1) {
            c->buf[1] = byte;
            c->idx = 2;
            c->expect = 0;
            c->sync_state = 2;
        } else if (byte == COMBUS_SYNC0) {
            c->buf[0] = byte;
            c->idx = 1;
            /* stay in sync_state 1 */
        } else {
            combus_frame_collector_reset(c);
        }
        return 0;
    }

    /* Collecting header + payload + CRC */
    if (c->idx >= COMBUS_MAX_FRAME) {
        combus_frame_collector_reset(c);
        return COMBUS_ERR_LEN;
    }
    c->buf[c->idx++] = byte;

    if (c->idx == (COMBUS_SYNC_LEN + COMBUS_HEADER_LEN) && c->expect == 0u) {
        uint8_t plen = c->buf[5];
        if (plen > COMBUS_MAX_PAYLOAD) {
            combus_frame_collector_reset(c);
            return COMBUS_ERR_LEN;
        }
        c->expect = (uint8_t)(COMBUS_SYNC_LEN + COMBUS_HEADER_LEN + plen + COMBUS_CRC_LEN);
    }

    if (c->expect != 0u && c->idx >= c->expect) {
        int rc = combus_frame_decode(c->buf, c->expect, frame);
        combus_frame_collector_reset(c);
        if (rc != COMBUS_OK) {
            return rc;
        }
        return 1;
    }

    return 0;
}
