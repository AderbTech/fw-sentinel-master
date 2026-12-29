#include "sentinel/combus_frame.h"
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

int main(void)
{
    /* Spec POLL to 269 */
    {
        combus_frame_t fr;
        uint8_t wire[32];
        int n;
        memset(&fr, 0, sizeof(fr));
        fr.addr = 269;
        fr.cmd = COMBUS_CMD_POLL;
        fr.len = 0;
        n = combus_frame_encode(&fr, wire, sizeof(wire));
        check("encode len 8", n == 8);
        check("sync0", wire[0] == 0xA5 && wire[1] == 0x58);
        check("addr LE", wire[2] == 0x0D && wire[3] == 0x01);
        check("crc LE", wire[6] == 0x47 && wire[7] == 0xB9);

        {
            combus_frame_t out;
            check("decode OK", combus_frame_decode(wire, (size_t)n, &out) == COMBUS_OK);
            check("decode addr", out.addr == 269);
            check("decode cmd", out.cmd == COMBUS_CMD_POLL);
        }
    }

    /* Streaming collector */
    {
        combus_frame_collector_t col;
        combus_frame_t fr;
        const uint8_t wire[] = {0x00, 0xA5, 0x58, 0x0D, 0x01, 0x01, 0x00, 0x47, 0xB9};
        int i;
        int got = 0;
        combus_frame_collector_reset(&col);
        for (i = 0; i < (int)sizeof(wire); i++) {
            int r = combus_frame_collector_feed(&col, wire[i], &fr);
            if (r == 1) {
                got = 1;
                check("collector addr", fr.addr == 269);
            }
        }
        check("collector got frame", got == 1);
    }

    /* Bad CRC rejected */
    {
        uint8_t bad[] = {0xA5, 0x58, 0x0D, 0x01, 0x01, 0x00, 0x00, 0x00};
        combus_frame_t fr;
        check("bad crc", combus_frame_decode(bad, 8, &fr) == COMBUS_ERR_CRC);
    }

    return failures ? 1 : 0;
}
