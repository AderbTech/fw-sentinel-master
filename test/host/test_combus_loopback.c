/**
 * Master ↔ slave loopback over a shared byte pipe (no UART hardware).
 */
#include "sentinel/combus_master.h"
#include "sentinel/combus_slave.h"
#include "sentinel/combus_telemetry.h"
#include "sentinel/combus_codec.h"

#include <stdio.h>
#include <string.h>

static int failures;

static void check(const char *name, int cond)
{
    if (!cond) {
        fprintf(stderr, "FAIL %s\n", name);
        failures++;
    } else {
        printf("PASS %s\n", name);
    }
}

/* Shared pipe: master TX → slave feed → slave reply → master RX */
typedef struct pipe {
    uint8_t buf[256];
    size_t  len;
    size_t  pos;
    combus_slave_t *slave;
} pipe_t;

static pipe_t g_pipe;
static uint8_t g_uid[12] = {
    0xAA,0xBB,0xCC,0xDD,0xEE,0xFF,0x11,0x22,0x33,0x44,0x55,0x66
};
static bool g_located;
static combus_telem_sh009_t g_telem = {
    .status = COMBUS_STATUS_ENROLLED,
    .ev_seq = 5,
    .temp_c10 = 234,
    .rh_10 = 300,
    .pressure_pa = 50000,
    .lux = 1000,
    .sound_dB10 = 300
};

static int pipe_tx(void *ctx, const uint8_t *data, size_t len)
{
    pipe_t *p = ctx;
    size_t i;
    uint8_t reply[64];
    p->len = 0;
    p->pos = 0;
    for (i = 0; i < len; i++) {
        int n = combus_slave_feed(p->slave, data[i], reply, sizeof(reply));
        if (n > 0) {
            if ((size_t)n > sizeof(p->buf)) {
                return -1;
            }
            memcpy(p->buf, reply, (size_t)n);
            p->len = (size_t)n;
            p->pos = 0;
        }
    }
    return 0;
}

static int pipe_rx(void *ctx, uint8_t *buf, size_t cap, uint32_t timeout_ms)
{
    pipe_t *p = ctx;
    (void)timeout_ms;
    if (p->pos >= p->len) {
        return 0;
    }
    if (cap < 1u) {
        return 0;
    }
    buf[0] = p->buf[p->pos++];
    return 1;
}

static int on_poll(void *ctx, combus_poll_reply_t *out)
{
    (void)ctx;
    out->endpoints = 0;
    out->flags = COMBUS_FLAG_TELEM_READY;
    out->ev_seq = 5;
    return COMBUS_OK;
}

static int on_identify(void *ctx, combus_identify_reply_t *out)
{
    (void)ctx;
    out->product_id = COMBUS_PRODUCT_SH009;
    out->caps = COMBUS_CAP_CLIMATE | COMBUS_CAP_LEAK | COMBUS_CAP_TELEMETRY;
    out->zone_mask = 0xD5;
    out->fw_major = 1;
    out->fw_minor = 0;
    out->fw_patch = 0;
    out->hw_rev = 1;
    memcpy(out->uid, g_uid, 12);
    return COMBUS_OK;
}

static int on_telem(void *ctx, uint8_t *buf, size_t cap, uint8_t *len)
{
    int n;
    (void)ctx;
    n = combus_encode_telem_sh009(&g_telem, buf, cap);
    if (n < 0) {
        return n;
    }
    *len = (uint8_t)n;
    return COMBUS_OK;
}

static int on_locate(void *ctx, uint8_t seconds)
{
    (void)ctx;
    (void)seconds;
    g_located = true;
    return COMBUS_OK;
}

static int on_assign(void *ctx, uint16_t addr)
{
    (void)ctx;
    (void)addr;
    return COMBUS_OK;
}

static int on_set_config(void *ctx, uint16_t offset,
                         const uint8_t *chunk, uint8_t chunk_len, uint8_t *nack)
{
    (void)ctx;
    (void)nack;
    if (offset == COMBUS_CFG_OFF_SOUND_CAL && chunk_len >= 4u) {
        int16_t off;
        uint16_t gain;
        (void)combus_decode_cfg_sound_cal(chunk, chunk_len, &off, &gain);
        return COMBUS_OK;
    }
    return COMBUS_OK;
}

int main(void)
{
    combus_slave_t slave;
    combus_slave_ops_t sops;
    combus_master_t master;
    combus_master_transport_t tport;
    combus_identify_reply_t id;
    uint16_t assigned = 0;
    combus_poll_reply_t poll;
    uint8_t telem[24];
    uint8_t tlen = 0;

    memset(&sops, 0, sizeof(sops));
    sops.on_poll = on_poll;
    sops.on_identify = on_identify;
    sops.on_get_telemetry = on_telem;
    sops.on_locate = on_locate;
    sops.on_assign_addr = on_assign;
    sops.on_set_config = on_set_config;
    combus_slave_init(&slave, &sops);

    memset(&g_pipe, 0, sizeof(g_pipe));
    g_pipe.slave = &slave;
    tport.tx = pipe_tx;
    tport.rx = pipe_rx;
    tport.ctx = &g_pipe;
    combus_master_init(&master, &tport);
    master.reply_timeout_ms = 50;

    check("enrol", combus_master_enrol(&master, g_uid, &assigned, &id) == COMBUS_OK);
    check("assigned >= 10", assigned >= COMBUS_ADDR_FIRST_DEVICE);
    check("product SH009", id.product_id == COMBUS_PRODUCT_SH009);
    check("slave enrolled", slave.enrolled && slave.addr == assigned);

    check("poll", combus_master_poll(&master, assigned, &poll) == COMBUS_OK);
    check("telem ready", (poll.flags & COMBUS_FLAG_TELEM_READY) != 0);

    check("get telem",
          combus_master_get_telemetry(&master, assigned, telem, sizeof(telem), &tlen) == COMBUS_OK);
    check("telem len 20", tlen == 20);

    {
        combus_telem_sh009_t decoded;
        check("decode telem", combus_decode_telem_sh009(telem, tlen, &decoded) == COMBUS_OK);
        check("temp", decoded.temp_c10 == 234);
    }

    g_located = false;
    check("locate", combus_master_locate(&master, assigned, 10) == COMBUS_OK);
    check("located", g_located);

    /* Unknown command → NACK */
    {
        combus_frame_t reply;
        int rc = combus_master_transact(&master, assigned, 0x7E, NULL, 0, &reply);
        check("nack on bad cmd", rc == COMBUS_ERR_NACK);
    }

    return failures ? 1 : 0;
}
