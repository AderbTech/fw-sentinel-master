/**
 * @file combus_slave.c
 * @brief COMBUS slave state-machine / command dispatcher.
 */
#include "sentinel/combus_slave.h"
#include "sentinel/combus_codec.h"

#include <string.h>

void combus_slave_init(combus_slave_t *s, const combus_slave_ops_t *ops)
{
    if (s == NULL) {
        return;
    }
    memset(s, 0, sizeof(*s));
    s->addr = COMBUS_ADDR_UNENROLLED;
    s->enrolled = false;
    if (ops != NULL) {
        s->ops = *ops;
    }
    combus_frame_collector_reset(&s->collector);
}

void combus_slave_set_enrolled(combus_slave_t *s, uint16_t addr)
{
    if (s == NULL) {
        return;
    }
    s->addr = addr;
    s->enrolled = true;
}

void combus_slave_clear_enrolment(combus_slave_t *s)
{
    if (s == NULL) {
        return;
    }
    s->addr = COMBUS_ADDR_UNENROLLED;
    s->enrolled = false;
}

static bool slave_addressed(const combus_slave_t *s, uint16_t addr)
{
    if (addr == COMBUS_ADDR_GENERAL_CALL) {
        return true;
    }
    if (addr == COMBUS_ADDR_BROADCAST) {
        return s->enrolled;
    }
    if (addr == COMBUS_ADDR_UNENROLLED) {
        return !s->enrolled;
    }
    if (addr >= 4u && addr <= 9u) {
        return false; /* reserved specials — ignore */
    }
    return s->enrolled && (s->addr == addr);
}

static int reply_status(combus_slave_t *s, uint16_t addr, uint8_t cmd,
                        const uint8_t *payload, uint8_t plen,
                        uint8_t *reply_buf, size_t reply_cap)
{
    combus_frame_t fr;
    int n;

    memset(&fr, 0, sizeof(fr));
    /* ADDR rule: reply carries the node's own address */
    fr.addr = s->enrolled ? s->addr : COMBUS_ADDR_UNENROLLED;
    if (addr == COMBUS_ADDR_UNENROLLED && !s->enrolled) {
        fr.addr = COMBUS_ADDR_UNENROLLED;
    }
    /* After enrolment assign, reply may still be on addr 3 path — use assigned */
    (void)addr;
    fr.cmd = combus_cmd_reply(cmd);
    fr.len = plen;
    if (plen > 0u && payload != NULL) {
        memcpy(fr.payload, payload, plen);
    }
    n = combus_frame_encode(&fr, reply_buf, reply_cap);
    return n;
}

static int reply_nack(combus_slave_t *s, uint16_t addr, uint8_t reason,
                      uint8_t *reply_buf, size_t reply_cap)
{
    uint8_t p[1];
    (void)addr;
    p[0] = reason;
    return reply_status(s, s->addr, COMBUS_CMD_NACK, p, 1u, reply_buf, reply_cap);
}

int combus_slave_handle(combus_slave_t *s, const combus_frame_t *req,
                        uint8_t *reply_buf, size_t reply_cap)
{
    uint8_t code;
    uint8_t out[COMBUS_MAX_PAYLOAD];
    int olen;
    uint8_t status_byte;

    if (s == NULL || req == NULL || reply_buf == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (combus_cmd_is_reply(req->cmd)) {
        return 0; /* ignore peer replies */
    }
    if (!slave_addressed(s, req->addr)) {
        return 0;
    }

    code = combus_cmd_code(req->cmd);

    /* General call: never answered */
    if (req->addr == COMBUS_ADDR_GENERAL_CALL) {
        if (code == COMBUS_CMD_SYNC_TIME && s->ops.on_sync_time != NULL
            && req->len >= 6u) {
            uint32_t unix_s = combus_get_u32le(&req->payload[0]);
            uint16_t ms = combus_get_u16le(&req->payload[4]);
            (void)s->ops.on_sync_time(s->ops.ctx, unix_s, ms);
        } else if (code == COMBUS_CMD_LOCATE && s->ops.on_locate != NULL
                   && req->len >= 1u) {
            (void)s->ops.on_locate(s->ops.ctx, req->payload[0]);
        }
        return 0;
    }

    switch (code) {
    case COMBUS_CMD_POLL:
        if (s->ops.on_poll == NULL) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
        }
        {
            combus_poll_reply_t pr;
            memset(&pr, 0, sizeof(pr));
            if (s->ops.on_poll(s->ops.ctx, &pr) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            olen = combus_encode_poll_reply(&pr, out, sizeof(out));
            if (olen < 0) {
                return olen;
            }
            return reply_status(s, req->addr, code, out, (uint8_t)olen,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_IDENTIFY:
        if (s->ops.on_identify == NULL) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
        }
        {
            combus_identify_reply_t id;
            memset(&id, 0, sizeof(id));
            if (s->ops.on_identify(s->ops.ctx, &id) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            olen = combus_encode_identify_reply(&id, out, sizeof(out));
            if (olen < 0) {
                return olen;
            }
            return reply_status(s, req->addr, code, out, (uint8_t)olen,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_GET_TELEMETRY:
        if (s->ops.on_get_telemetry == NULL) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
        }
        {
            uint8_t tlen = 0;
            if (s->ops.on_get_telemetry(s->ops.ctx, out, sizeof(out), &tlen) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            return reply_status(s, req->addr, code, out, tlen, reply_buf, reply_cap);
        }

    case COMBUS_CMD_GET_EVENTS:
        if (s->ops.on_get_events == NULL || req->len < 1u) {
            return reply_nack(s, req->addr,
                              req->len < 1u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        {
            combus_event_t ev[2];
            uint8_t count = 0;
            if (s->ops.on_get_events(s->ops.ctx, req->payload[0],
                                     &count, ev, 2u) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            olen = combus_encode_events_reply(count, ev, out, sizeof(out));
            if (olen < 0) {
                return olen;
            }
            return reply_status(s, req->addr, code, out, (uint8_t)olen,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_SET_CONFIG:
        if (req->len < 2u) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_LEN, reply_buf, reply_cap);
        }
        {
            uint16_t offset = combus_get_u16le(&req->payload[0]);
            const uint8_t *chunk = &req->payload[2];
            uint8_t clen = (uint8_t)(req->len - 2u);
            uint8_t nack = 0;

            /* Enrolment address assignment at offset 0.
             * Reply still uses address 3 so the master can match the
             * outstanding transaction; enrolment commits after the ACK. */
            if (offset == COMBUS_CFG_OFF_ADDR && clen >= 2u && !s->enrolled) {
                uint16_t new_addr = combus_get_u16le(chunk);
                int n;
                if (new_addr < COMBUS_ADDR_FIRST_DEVICE) {
                    return reply_nack(s, req->addr, COMBUS_NACK_BAD_PARAM,
                                      reply_buf, reply_cap);
                }
                if (s->ops.on_assign_addr != NULL) {
                    if (s->ops.on_assign_addr(s->ops.ctx, new_addr) != COMBUS_OK) {
                        return reply_nack(s, req->addr, COMBUS_NACK_STATE,
                                          reply_buf, reply_cap);
                    }
                }
                status_byte = 0;
                n = reply_status(s, req->addr, code, &status_byte, 1u,
                                 reply_buf, reply_cap);
                combus_slave_set_enrolled(s, new_addr);
                return n;
            }

            if (s->ops.on_set_config == NULL) {
                return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD,
                                  reply_buf, reply_cap);
            }
            if (s->ops.on_set_config(s->ops.ctx, offset, chunk, clen, &nack) != COMBUS_OK) {
                return reply_nack(s, req->addr,
                                  nack != 0u ? nack : COMBUS_NACK_STATE,
                                  reply_buf, reply_cap);
            }
            status_byte = 0;
            return reply_status(s, req->addr, code, &status_byte, 1u,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_GET_CONFIG:
        if (s->ops.on_get_config == NULL || req->len < 3u) {
            return reply_nack(s, req->addr,
                              req->len < 3u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        {
            uint16_t offset = combus_get_u16le(&req->payload[0]);
            uint8_t rlen = req->payload[2];
            uint8_t got = 0;
            if (s->ops.on_get_config(s->ops.ctx, offset, rlen, out, &got) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            return reply_status(s, req->addr, code, out, got, reply_buf, reply_cap);
        }

    case COMBUS_CMD_LOCATE:
        if (req->len < 1u) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_LEN, reply_buf, reply_cap);
        }
        s->locate_remaining_s = req->payload[0];
        if (s->ops.on_locate != NULL) {
            (void)s->ops.on_locate(s->ops.ctx, req->payload[0]);
        }
        status_byte = 0;
        return reply_status(s, req->addr, code, &status_byte, 1u, reply_buf, reply_cap);

    case COMBUS_CMD_GET_DIAG:
        if (s->ops.on_get_diag == NULL) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
        }
        {
            combus_diag_reply_t d;
            memset(&d, 0, sizeof(d));
            if (s->ops.on_get_diag(s->ops.ctx, &d) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            olen = combus_encode_diag_reply(&d, out, sizeof(out));
            if (olen < 0) {
                return olen;
            }
            return reply_status(s, req->addr, code, out, (uint8_t)olen,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_RESET:
        if (req->len < 1u || s->ops.on_reset == NULL) {
            return reply_nack(s, req->addr,
                              req->len < 1u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        status_byte = 0;
        {
            int n = reply_status(s, req->addr, code, &status_byte, 1u,
                                 reply_buf, reply_cap);
            (void)s->ops.on_reset(s->ops.ctx, req->payload[0]);
            return n;
        }

    case COMBUS_CMD_FW_BEGIN:
        if (s->ops.on_fw_begin == NULL || req->len < 15u) {
            return reply_nack(s, req->addr,
                              req->len < 15u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        {
            uint32_t size = combus_get_u32le(&req->payload[0]);
            if (s->ops.on_fw_begin(s->ops.ctx, size, &req->payload[4],
                                   &req->payload[7]) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            status_byte = 0;
            return reply_status(s, req->addr, code, &status_byte, 1u,
                                reply_buf, reply_cap);
        }

    case COMBUS_CMD_FW_BLOCK:
        if (s->ops.on_fw_block == NULL || req->len < 18u) {
            return reply_nack(s, req->addr,
                              req->len < 18u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        {
            uint16_t bno = combus_get_u16le(&req->payload[0]);
            if (s->ops.on_fw_block(s->ops.ctx, bno, &req->payload[2]) != COMBUS_OK) {
                return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
            }
            out[0] = 0;
            combus_put_u16le(&out[1], bno);
            return reply_status(s, req->addr, code, out, 3u, reply_buf, reply_cap);
        }

    case COMBUS_CMD_FW_END:
        if (s->ops.on_fw_end == NULL || req->len < 8u) {
            return reply_nack(s, req->addr,
                              req->len < 8u ? COMBUS_NACK_BAD_LEN : COMBUS_NACK_BAD_CMD,
                              reply_buf, reply_cap);
        }
        if (s->ops.on_fw_end(s->ops.ctx, req->payload) != COMBUS_OK) {
            return reply_nack(s, req->addr, COMBUS_NACK_STATE, reply_buf, reply_cap);
        }
        status_byte = 0;
        return reply_status(s, req->addr, code, &status_byte, 1u, reply_buf, reply_cap);

    case COMBUS_CMD_FW_ACTIVATE:
        if (s->ops.on_fw_activate == NULL) {
            return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
        }
        status_byte = 0;
        {
            int n = reply_status(s, req->addr, code, &status_byte, 1u,
                                 reply_buf, reply_cap);
            (void)s->ops.on_fw_activate(s->ops.ctx);
            return n;
        }

    default:
        return reply_nack(s, req->addr, COMBUS_NACK_BAD_CMD, reply_buf, reply_cap);
    }
}

int combus_slave_feed(combus_slave_t *s, uint8_t byte,
                      uint8_t *reply_buf, size_t reply_cap)
{
    combus_frame_t req;
    int fed;

    if (s == NULL) {
        return COMBUS_ERR_NULL;
    }
    fed = combus_frame_collector_feed(&s->collector, byte, &req);
    if (fed <= 0) {
        return fed < 0 ? 0 : 0; /* swallow CRC errors, wait for next frame */
    }
    return combus_slave_handle(s, &req, reply_buf, reply_cap);
}
