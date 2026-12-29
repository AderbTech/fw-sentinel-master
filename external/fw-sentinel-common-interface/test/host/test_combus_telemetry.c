#include "sentinel/combus_telemetry.h"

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

int main(void)
{
    {
        combus_telem_sh009_t t = {
            .status = 0x40,
            .fault = 0,
            .ev_seq = 5,
            .zone = 0,
            .temp_c10 = 234,
            .rh_10 = 300,
            .pressure_pa = 50000,
            .lux = 1000,
            .sound_dB10 = 300
        };
        uint8_t buf[20];
        combus_telem_sh009_t out;
        check("encode sh009", combus_encode_telem_sh009(&t, buf, sizeof(buf)) == 20);
        check("reserved zero", buf[16] == 0 && buf[19] == 0);
        check("decode sh009", combus_decode_telem_sh009(buf, 20, &out) == COMBUS_OK);
        check("temp", out.temp_c10 == 234);
        check("rh", out.rh_10 == 300);
        check("pressure", out.pressure_pa == 50000u);
        check("lux", out.lux == 1000u);
        check("sound", out.sound_dB10 == 300);
    }
    {
        combus_telem_sh008_t t = {
            .status = 0x48, .fault = 0, .ev_seq = 2, .zone_bits = 0x05
        };
        uint8_t buf[20];
        combus_telem_sh008_t out;
        check("encode sh008", combus_encode_telem_sh008(&t, buf, sizeof(buf)) == 20);
        check("decode sh008", combus_decode_telem_sh008(buf, 20, &out) == COMBUS_OK);
        check("zones", out.zone_bits == 0x05);
    }
    return failures ? 1 : 0;
}
