#include "sentinel/combus_crc.h"
#include "sentinel/combus_codec.h"

#include <stdio.h>
#include <string.h>

static int failures;

static void expect_eq_u16(const char *name, uint16_t got, uint16_t want)
{
    if (got != want) {
        fprintf(stderr, "FAIL %s: got 0x%04X want 0x%04X\n", name, got, want);
        failures++;
    } else {
        printf("PASS %s\n", name);
    }
}

int main(void)
{
    /* SEN-PRO-001 §4 examples */
    {
        uint8_t hdr[] = {0x0D, 0x01, 0x01, 0x00};
        expect_eq_u16("POLL CRC", combus_crc16(hdr, 4), 0xB947u);
    }
    {
        uint8_t data[] = {0x0D, 0x01, 0x81, 0x03, 0x00, 0x20, 0x00};
        expect_eq_u16("POLL reply CRC", combus_crc16(data, 7), 0x4BDFu);
    }
    {
        uint8_t empty[] = {0};
        (void)empty;
        expect_eq_u16("empty init", combus_crc16(NULL, 0), 0xFFFFu);
    }
    return failures ? 1 : 0;
}
