/**
 * @file combus_master.c
 * @brief COMBUS master transaction / polling / enrolment engine.
 */
#include "sentinel/combus_master.h"
#include "sentinel/combus_codec.h"

#include <string.h>

void combus_master_init(combus_master_t *m, const combus_master_transport_t *t)
{
    if (m == NULL) {
        return;
    }
    memset(m, 0, sizeof(*m));
    if (t != NULL) {
        m->transport = *t;
    }
    m->next_free_addr = COMBUS_ADDR_FIRST_DEVICE;
    m->reply_timeout_ms = COMBUS_REPLY_TIMEOUT_MS;
    m->max_retries = COMBUS_MAX_RETRIES;
}

uint16_t combus_master_alloc_addr(combus_master_t *m)
{
    uint16_t cand;
    uint16_t i;
    bool used;

    if (m == NULL) {
        return 0;
    }
    cand = m->next_free_addr;
    if (cand < COMBUS_ADDR_FIRST_DEVICE) {
        cand = COMBUS_ADDR_FIRST_DEVICE;
    }
    for (;;) {
        used = false;
        for (i = 0; i < m->node_count; i++) {
            if (m->nodes[i].addr == cand) {
                used = true;
                break;
            }
        }
        if (!used) {
            m->next_free_addr = (uint16_t)(cand + 1u);
            return cand;
        }
        cand++;
        if (cand == 0u) {
            return 0; /* wrapped — exhausted */
        }
    }
}

int combus_master_add_node(combus_master_t *m, const combus_enrolled_node_t *n)
{
    if (m == NULL || n == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (m->node_count >= COMBUS_MASTER_MAX_NODES) {
        return COMBUS_ERR_BUF;
    }
    m->nodes[m->node_count++] = *n;
    if (n->addr >= m->next_free_addr) {
        m->next_free_addr = (uint16_t)(n->addr + 1u);
    }
    return COMBUS_OK;
}

static int master_rx_frame(combus_master_t *m, uint16_t expect_addr,
                           uint8_t expect_cmd, combus_frame_t *reply)
{
    uint8_t buf[COMBUS_MAX_FRAME];
    combus_frame_collector_t col;
    uint32_t waited = 0;
    const uint32_t slice = 2u;

    combus_frame_collector_reset(&col);

    while (waited < m->reply_timeout_ms) {
        int n = m->transport.rx(m->transport.ctx, buf, 1u, slice);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            waited += slice;
            continue;
        }
        {
            int fed = combus_frame_collector_feed(&col, buf[0], reply);
            if (fed < 0) {
                combus_frame_collector_reset(&col);
                continue; /* discard bad frame, keep waiting */
            }
            if (fed == 1) {
                if (reply->addr != expect_addr) {
                    continue; /* late / mismatched */
                }
                if (combus_cmd_code(reply->cmd) == COMBUS_CMD_NACK) {
                    return COMBUS_ERR_NACK;
                }
                if (combus_cmd_code(reply->cmd) != combus_cmd_code(expect_cmd)) {
                    continue;
                }
                if (!combus_cmd_is_reply(reply->cmd)) {
                    continue;
                }
                return COMBUS_OK;
            }
        }
    }
    return COMBUS_ERR_TIMEOUT;
}

int combus_master_transact(combus_master_t *m,
                           uint16_t addr, uint8_t cmd,
                           const uint8_t *req_payload, uint8_t req_len,
                           combus_frame_t *reply)
{
    combus_frame_t req;
    uint8_t wire[COMBUS_MAX_FRAME];
    int wlen;
    uint8_t attempt;
    bool want_reply;

    if (m == NULL || m->transport.tx == NULL || m->transport.rx == NULL) {
        return COMBUS_ERR_NULL;
    }
    if (req_len > COMBUS_MAX_PAYLOAD) {
        return COMBUS_ERR_LEN;
    }

    want_reply = (addr != COMBUS_ADDR_GENERAL_CALL);

    memset(&req, 0, sizeof(req));
    req.addr = addr;
    req.cmd = (uint8_t)(cmd & COMBUS_CMD_CODE_MASK);
    req.len = req_len;
    if (req_len > 0u && req_payload != NULL) {
        memcpy(req.payload, req_payload, req_len);
    }

    wlen = combus_frame_encode(&req, wire, sizeof(wire));
    if (wlen < 0) {
        return wlen;
    }

    for (attempt = 0; attempt <= m->max_retries; attempt++) {
        int rc = m->transport.tx(m->transport.ctx, wire, (size_t)wlen);
        if (rc < 0) {
            return rc;
        }
        if (!want_reply) {
            return COMBUS_OK;
        }
        if (reply == NULL) {
            return COMBUS_ERR_NULL;
        }
        rc = master_rx_frame(m, addr, cmd, reply);
        if (rc == COMBUS_OK || rc == COMBUS_ERR_NACK) {
            return rc;
        }
        /* timeout → retry */
    }
    return COMBUS_ERR_TIMEOUT;
}

int combus_master_poll(combus_master_t *m, uint16_t addr,
                       combus_poll_reply_t *out)
{
    combus_frame_t reply;
    int rc;

    if (out == NULL) {
        return COMBUS_ERR_NULL;
    }
    rc = combus_master_transact(m, addr, COMBUS_CMD_POLL, NULL, 0, &reply);
    if (rc != COMBUS_OK) {
        return rc;
    }
    return combus_decode_poll_reply(reply.payload, reply.len, out);
}

int combus_master_identify(combus_master_t *m, uint16_t addr,
                           combus_identify_reply_t *out)
{
    combus_frame_t reply;
    int rc;

    if (out == NULL) {
        return COMBUS_ERR_NULL;
    }
    rc = combus_master_transact(m, addr, COMBUS_CMD_IDENTIFY, NULL, 0, &reply);
    if (rc != COMBUS_OK) {
        return rc;
    }
    return combus_decode_identify_reply(reply.payload, reply.len, out);
}

int combus_master_get_telemetry(combus_master_t *m, uint16_t addr,
                                uint8_t *out, size_t cap, uint8_t *out_len)
{
    combus_frame_t reply;
    int rc;

    if (out == NULL || out_len == NULL) {
        return COMBUS_ERR_NULL;
    }
    rc = combus_master_transact(m, addr, COMBUS_CMD_GET_TELEMETRY, NULL, 0, &reply);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if ((size_t)reply.len > cap) {
        return COMBUS_ERR_BUF;
    }
    memcpy(out, reply.payload, reply.len);
    *out_len = reply.len;
    return COMBUS_OK;
}

int combus_master_locate(combus_master_t *m, uint16_t addr, uint8_t seconds)
{
    combus_frame_t reply;
    return combus_master_transact(m, addr, COMBUS_CMD_LOCATE, &seconds, 1u, &reply);
}

int combus_master_sync_time(combus_master_t *m, uint32_t unix_s, uint16_t ms)
{
    uint8_t payload[6];

    combus_put_u32le(&payload[0], unix_s);
    combus_put_u16le(&payload[4], ms);
    return combus_master_transact(m, COMBUS_ADDR_GENERAL_CALL,
                                  COMBUS_CMD_SYNC_TIME, payload, 6u, NULL);
}

int combus_master_enrol(combus_master_t *m,
                        const uint8_t expected_uid[12],
                        uint16_t *assigned_addr,
                        combus_identify_reply_t *ident)
{
    combus_identify_reply_t id;
    combus_frame_t reply;
    uint8_t cfg[4]; /* offset(2) + addr(2) */
    uint16_t addr;
    int rc;
    combus_enrolled_node_t node;

    if (m == NULL || assigned_addr == NULL || ident == NULL) {
        return COMBUS_ERR_NULL;
    }

    rc = combus_master_identify(m, COMBUS_ADDR_UNENROLLED, &id);
    if (rc != COMBUS_OK) {
        return rc;
    }

    if (expected_uid != NULL) {
        if (memcmp(expected_uid, id.uid, 12u) != 0) {
            return COMBUS_ERR_PARAM;
        }
    }

    addr = combus_master_alloc_addr(m);
    if (addr < COMBUS_ADDR_FIRST_DEVICE) {
        return COMBUS_ERR_STATE;
    }

    combus_put_u16le(&cfg[0], COMBUS_CFG_OFF_ADDR);
    combus_put_u16le(&cfg[2], addr);

    rc = combus_master_transact(m, COMBUS_ADDR_UNENROLLED, COMBUS_CMD_SET_CONFIG,
                                cfg, 4u, &reply);
    if (rc != COMBUS_OK) {
        return rc;
    }
    if (reply.len < 1u || reply.payload[0] != 0u) {
        return COMBUS_ERR_STATE;
    }

    memset(&node, 0, sizeof(node));
    node.addr = addr;
    node.product_id = id.product_id;
    node.caps = id.caps;
    memcpy(node.uid, id.uid, 12u);
    node.class_a = (id.caps & COMBUS_CAP_ZONES) != 0u
                || id.product_id == COMBUS_PRODUCT_SH008;
    node.present = true;
    rc = combus_master_add_node(m, &node);
    if (rc != COMBUS_OK) {
        return rc;
    }

    *assigned_addr = addr;
    *ident = id;
    return COMBUS_OK;
}
