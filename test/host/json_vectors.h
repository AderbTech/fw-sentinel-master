#ifndef SENTINEL_TEST_JSON_VECTORS_H
#define SENTINEL_TEST_JSON_VECTORS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define JV_MAX_VECTORS 32
#define JV_MAX_HEX     128

typedef struct jv_vector {
    char     id[64];
    char     wire_hex[JV_MAX_HEX];
    uint8_t  wire[64];
    size_t   wire_len;
    uint16_t addr;
    uint8_t  cmd;
    uint8_t  payload[32];
    size_t   payload_len;
    uint16_t crc;
    bool     has_crc;
} jv_vector_t;

typedef struct jv_file {
    jv_vector_t vectors[JV_MAX_VECTORS];
    size_t      count;
} jv_file_t;

/** Load and parse combus_v09.json (minimal focused parser). */
int jv_load(const char *path, jv_file_t *out);

/** Decode hex string (no spaces) into bytes. */
int jv_parse_hex(const char *hex, uint8_t *out, size_t cap, size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_TEST_JSON_VECTORS_H */
