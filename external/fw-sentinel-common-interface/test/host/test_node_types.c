/**
 * Round-trip encode/decode + registry checks for every SH001–SH014 type.
 */
#include "sentinel/nodes.h"
#include "sentinel/combus_telemetry.h"
#include "sentinel/combus_frame.h"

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

static void test_registry(void)
{
    const sentinel_product_info_t *p;
    int id;

    for (id = 1; id <= 14; id++) {
        p = sentinel_product_info((sentinel_product_id_t)id);
        check("registry entry", p != NULL && (int)p->id == id);
    }
    check("sh009 decided",
          sentinel_product_info(SENTINEL_PRODUCT_SH009)->layout
          == SENTINEL_LAYOUT_DECIDED);
    check("sh001 not slave",
          !sentinel_product_is_combus_slave(SENTINEL_PRODUCT_SH001));
    check("sh009 is slave",
          sentinel_product_is_combus_slave(SENTINEL_PRODUCT_SH009));
    check("sh006 not combus",
          !sentinel_product_is_combus_slave(SENTINEL_PRODUCT_SH006));
    check("short name",
          strcmp(sentinel_product_short_name(SENTINEL_PRODUCT_SH014),
                 "SH014") == 0);
}

static void roundtrip(sentinel_product_id_t pid, sentinel_node_telemetry_t *t,
                      const char *label)
{
    uint8_t buf[COMBUS_MAX_PAYLOAD];
    uint8_t buf2[COMBUS_MAX_PAYLOAD];
    sentinel_node_telemetry_t out;
    int n, n2;
    char name[64];

    t->product = pid;
    n = sentinel_telemetry_encode(pid, t, buf, sizeof(buf));
    snprintf(name, sizeof(name), "%s encode", label);
    check(name, n > 0 && n <= (int)COMBUS_MAX_PAYLOAD);
    if (n <= 0) {
        return;
    }
    check("len matches registry", (uint8_t)n == sentinel_telemetry_len(pid));

    snprintf(name, sizeof(name), "%s decode", label);
    check(name, sentinel_telemetry_decode(pid, buf, (size_t)n, &out) == COMBUS_OK);
    check("product tag", out.product == pid);

    n2 = sentinel_telemetry_encode(pid, &out, buf2, sizeof(buf2));
    snprintf(name, sizeof(name), "%s roundtrip", label);
    check(name, n2 == n && memcmp(buf, buf2, (size_t)n) == 0);

    /* Bounds: too-small buffer */
    check("buf too small",
          sentinel_telemetry_encode(pid, t, buf, 3) == COMBUS_ERR_BUF);
    check("decode short",
          sentinel_telemetry_decode(pid, buf, 2, &out) == COMBUS_ERR_LEN);
}

static void test_all_combus_telem(void)
{
    sentinel_node_telemetry_t t;

    memset(&t, 0, sizeof(t));
    t.u.sh002.hdr.status = COMBUS_STATUS_ENROLLED;
    t.u.sh002.endpoints = SENTINEL_SH002_EP_TAMPER;
    t.u.sh002.last_key = 5;
    t.u.sh002.key_flags = 1;
    t.u.sh002.backlight = 80;
    roundtrip(SENTINEL_PRODUCT_SH002, &t, "SH002");

    memset(&t, 0, sizeof(t));
    t.u.sh007.hdr.status = COMBUS_STATUS_ALARM;
    t.u.sh007.endpoints = SENTINEL_SH007_EP_BREAK;
    roundtrip(SENTINEL_PRODUCT_SH007, &t, "SH007");

    memset(&t, 0, sizeof(t));
    t.u.sh008.hdr.status = COMBUS_STATUS_ALARM | COMBUS_STATUS_ENROLLED;
    t.u.sh008.zone_bits = 0x05;
    roundtrip(SENTINEL_PRODUCT_SH008, &t, "SH008");

    memset(&t, 0, sizeof(t));
    t.u.sh009.hdr.status = COMBUS_STATUS_ENROLLED;
    t.u.sh009.zone = SENTINEL_SH009_EP_IAQ;
    t.u.sh009.temp_c10 = 234;
    t.u.sh009.rh_10 = 300;
    t.u.sh009.pressure_pa = 50000;
    t.u.sh009.lux = 1000;
    t.u.sh009.sound_dB10 = 300;
    roundtrip(SENTINEL_PRODUCT_SH009, &t, "SH009");

    memset(&t, 0, sizeof(t));
    t.u.sh010.hdr.status = COMBUS_STATUS_ALARM;
    t.u.sh010.endpoints = SENTINEL_SH010_EP_MOTION;
    t.u.sh010.pir_level = 70;
    t.u.sh010.mw_level = 65;
    roundtrip(SENTINEL_PRODUCT_SH010, &t, "SH010");

    memset(&t, 0, sizeof(t));
    t.u.sh011.hdr.status = COMBUS_STATUS_ENROLLED;
    t.u.sh011.endpoints = SENTINEL_SH011_EP_BREAK;
    t.u.sh011.alignment_q = 92;
    t.u.sh011.distance_dm = 45;
    roundtrip(SENTINEL_PRODUCT_SH011, &t, "SH011");

    memset(&t, 0, sizeof(t));
    t.u.sh012.hdr.status = COMBUS_STATUS_ALARM;
    t.u.sh012.endpoints = SENTINEL_SH012_EP_OCCUPIED;
    t.u.sh012.confidence = 88;
    t.u.sh012.direction = SENTINEL_SH012_DIR_IN;
    roundtrip(SENTINEL_PRODUCT_SH012, &t, "SH012");

    memset(&t, 0, sizeof(t));
    t.u.sh013.hdr.status = COMBUS_STATUS_ENROLLED;
    t.u.sh013.endpoints = SENTINEL_SH013_EP_LAMP | SENTINEL_SH013_EP_MOTION;
    roundtrip(SENTINEL_PRODUCT_SH013, &t, "SH013");

    memset(&t, 0, sizeof(t));
    t.u.sh014.hdr.status = COMBUS_STATUS_ALARM;
    t.u.sh014.endpoints = SENTINEL_SH014_EP_OPENING | SENTINEL_SH014_EP_SHOCK;
    t.u.sh014.imu_present = 1;
    roundtrip(SENTINEL_PRODUCT_SH014, &t, "SH014");
}

static void test_non_slave_reject(void)
{
    sentinel_node_telemetry_t t;
    uint8_t buf[20];
    memset(&t, 0, sizeof(t));
    check("sh001 encode reject",
          sentinel_telemetry_encode(SENTINEL_PRODUCT_SH001, &t, buf, sizeof(buf))
          == COMBUS_ERR_STATE);
    check("sh003 encode reject",
          sentinel_telemetry_encode(SENTINEL_PRODUCT_SH003, &t, buf, sizeof(buf))
          == COMBUS_ERR_STATE);
    check("sh006 encode reject",
          sentinel_telemetry_encode(SENTINEL_PRODUCT_SH006, &t, buf, sizeof(buf))
          == COMBUS_ERR_STATE);
}

static void test_wire_compat_sh009(void)
{
    /* New node API and legacy combus_telem_sh009 must produce same wire. */
    sentinel_sh009_telemetry_t neu = {
        .hdr = { .status = 0x40, .fault = 0, .ev_seq = 5 },
        .zone = 0,
        .temp_c10 = 234,
        .rh_10 = 300,
        .pressure_pa = 50000,
        .lux = 1000,
        .sound_dB10 = 300
    };
    combus_telem_sh009_t old = {
        .status = 0x40, .fault = 0, .ev_seq = 5, .zone = 0,
        .temp_c10 = 234, .rh_10 = 300, .pressure_pa = 50000,
        .lux = 1000, .sound_dB10 = 300
    };
    uint8_t a[20], b[20];
    check("sh009 new encode",
          sentinel_sh009_telemetry_encode(&neu, a, sizeof(a)) == 20);
    check("sh009 old encode",
          combus_encode_telem_sh009(&old, b, sizeof(b)) == 20);
    check("sh009 wire match", memcmp(a, b, 20) == 0);
}

static void test_config_sizes(void)
{
    /* Ensure config structs exist and are usable (size smoke). */
    sentinel_sh008_config_t c8;
    sentinel_sh009_config_t c9;
    sentinel_sh014_config_t c14;
    memset(&c8, 0, sizeof(c8));
    memset(&c9, 0, sizeof(c9));
    memset(&c14, 0, sizeof(c14));
    c8.debounce_ms = 300;
    c9.telem_interval_s = 60;
    c14.tilt_enable = 1;
    check("config sh008", c8.debounce_ms == 300);
    check("config sh009", c9.telem_interval_s == 60);
    check("config sh014", c14.tilt_enable == 1);
    check("sh006 state", sizeof(sentinel_sh006_state_t) > 0);
    check("sh001 status", sizeof(sentinel_sh001_status_t) > 0);
}

int main(void)
{
    test_registry();
    test_all_combus_telem();
    test_non_slave_reject();
    test_wire_compat_sh009();
    test_config_sizes();
    return failures ? 1 : 0;
}
