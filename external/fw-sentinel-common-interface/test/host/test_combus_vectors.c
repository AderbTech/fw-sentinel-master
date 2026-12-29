/**
 * Validate test_vectors/combus_v09.json against the C codec.
 */
#include "sentinel/combus_frame.h"
#include "sentinel/combus_crc.h"
#include "sentinel/combus_codec.h"
#include "sentinel/combus_telemetry.h"
#include "sentinel/nodes.h"
#include "json_vectors.h"

#include <stdio.h>
#include <string.h>

#ifndef SENTINEL_TEST_VECTORS_DIR
#define SENTINEL_TEST_VECTORS_DIR "test_vectors"
#endif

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

int main(void)
{
    jv_file_t file;
    char path[512];
    size_t i;
    int rc;

    snprintf(path, sizeof(path), "%s/combus_v09.json", SENTINEL_TEST_VECTORS_DIR);
    rc = jv_load(path, &file);
    check("load json", rc == 0);
    if (rc != 0) {
        fprintf(stderr, "jv_load(%s) = %d\n", path, rc);
        return 1;
    }
    check("vector count", file.count >= 10);

    for (i = 0; i < file.count; i++) {
        jv_vector_t *v = &file.vectors[i];
        combus_frame_t fr;
        char label[128];

        snprintf(label, sizeof(label), "%s decode", v->id);
        check(label, combus_frame_decode(v->wire, v->wire_len, &fr) == COMBUS_OK);

        snprintf(label, sizeof(label), "%s addr", v->id);
        check(label, fr.addr == v->addr);

        snprintf(label, sizeof(label), "%s cmd", v->id);
        check(label, fr.cmd == v->cmd);

        snprintf(label, sizeof(label), "%s payload", v->id);
        check(label, fr.len == v->payload_len
                  && (fr.len == 0
                      || memcmp(fr.payload, v->payload, fr.len) == 0));

        if (v->has_crc) {
            uint16_t crc = combus_crc16(&v->wire[2],
                                        (size_t)COMBUS_HEADER_LEN + fr.len);
            snprintf(label, sizeof(label), "%s crc", v->id);
            check(label, crc == v->crc);
        }

        /* Round-trip encode */
        {
            uint8_t out[64];
            int n = combus_frame_encode(&fr, out, sizeof(out));
            snprintf(label, sizeof(label), "%s encode match", v->id);
            check(label, n == (int)v->wire_len
                      && memcmp(out, v->wire, v->wire_len) == 0);
        }

        /* Typed decode for known vectors */
        if (strcmp(v->id, "get_telemetry_sh009") == 0) {
            combus_telem_sh009_t t;
            check("sh009 telem decode",
                  combus_decode_telem_sh009(fr.payload, fr.len, &t) == COMBUS_OK);
            check("sh009 temp", t.temp_c10 == 234);
            check("sh009 rh", t.rh_10 == 300);
            check("sh009 pressure", t.pressure_pa == 50000u);
            check("sh009 lux", t.lux == 1000u);
            check("sh009 sound", t.sound_dB10 == 300);
        }
        if (strcmp(v->id, "get_telemetry_sh008") == 0) {
            combus_telem_sh008_t t;
            check("sh008 telem decode",
                  combus_decode_telem_sh008(fr.payload, fr.len, &t) == COMBUS_OK);
            check("sh008 zones", t.zone_bits == 0x05);
        }
        if (strcmp(v->id, "identify_reply_sh009") == 0) {
            combus_identify_reply_t id;
            check("identify decode",
                  combus_decode_identify_reply(fr.payload, fr.len, &id) == COMBUS_OK);
            check("identify product", id.product_id == 9);
            check("identify caps", id.caps == 0x0380);
        }
        if (strcmp(v->id, "nack_bad_cmd") == 0) {
            uint8_t reason = 0;
            check("nack decode", combus_decode_nack(fr.payload, fr.len, &reason) == COMBUS_OK);
            check("nack reason", reason == COMBUS_NACK_BAD_CMD);
        }
        /* Portfolio telem vectors: round-trip via dispatcher when id matches */
        if (strncmp(v->id, "telem_sh", 8) == 0) {
            sentinel_product_id_t pid = SENTINEL_PRODUCT_NONE;
            sentinel_node_telemetry_t nt;
            if (strstr(v->id, "sh002")) pid = SENTINEL_PRODUCT_SH002;
            else if (strstr(v->id, "sh007")) pid = SENTINEL_PRODUCT_SH007;
            else if (strstr(v->id, "sh010")) pid = SENTINEL_PRODUCT_SH010;
            else if (strstr(v->id, "sh011")) pid = SENTINEL_PRODUCT_SH011;
            else if (strstr(v->id, "sh012")) pid = SENTINEL_PRODUCT_SH012;
            else if (strstr(v->id, "sh013")) pid = SENTINEL_PRODUCT_SH013;
            else if (strstr(v->id, "sh014")) pid = SENTINEL_PRODUCT_SH014;
            if (pid != SENTINEL_PRODUCT_NONE) {
                char lab[128];
                uint8_t again[64];
                int n;
                snprintf(lab, sizeof(lab), "%s node decode", v->id);
                check(lab, sentinel_telemetry_decode(pid, fr.payload, fr.len, &nt)
                           == COMBUS_OK);
                n = sentinel_telemetry_encode(pid, &nt, again, sizeof(again));
                snprintf(lab, sizeof(lab), "%s node encode match", v->id);
                check(lab, n == (int)fr.len
                          && memcmp(again, fr.payload, fr.len) == 0);
            }
        }
    }

    return failures ? 1 : 0;
}
