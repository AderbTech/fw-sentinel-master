/**
 * Minimal JSON vector loader — extracts id / wire_hex / addr / cmd / crc /
 * payload_hex from each object in the "vectors" array. No full JSON library.
 */
#include "json_vectors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int jv_parse_hex(const char *hex, uint8_t *out, size_t cap, size_t *out_len)
{
    size_t n = 0;
    if (hex == NULL || out == NULL || out_len == NULL) {
        return -1;
    }
    while (*hex) {
        int hi, lo;
        while (*hex && isspace((unsigned char)*hex)) {
            hex++;
        }
        if (*hex == '\0') {
            break;
        }
        hi = hex_nibble(*hex++);
        if (hi < 0 || *hex == '\0') {
            return -2;
        }
        lo = hex_nibble(*hex++);
        if (lo < 0) {
            return -2;
        }
        if (n >= cap) {
            return -3;
        }
        out[n++] = (uint8_t)((hi << 4) | lo);
    }
    *out_len = n;
    return 0;
}

static const char *find_key(const char *p, const char *key)
{
    char pat[80];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    return strstr(p, pat);
}

static int extract_string(const char *obj, const char *key, char *out, size_t cap)
{
    const char *p = find_key(obj, key);
    const char *q;
    size_t n;
    if (p == NULL) {
        return -1;
    }
    p = strchr(p + strlen(key) + 2, '"');
    if (p == NULL) {
        return -1;
    }
    p++;
    q = strchr(p, '"');
    if (q == NULL) {
        return -1;
    }
    n = (size_t)(q - p);
    if (n >= cap) {
        n = cap - 1;
    }
    memcpy(out, p, n);
    out[n] = '\0';
    return 0;
}

static int extract_int(const char *obj, const char *key, long *out)
{
    const char *p = find_key(obj, key);
    if (p == NULL) {
        return -1;
    }
    p = strchr(p, ':');
    if (p == NULL) {
        return -1;
    }
    p++;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '"') {
        char buf[32];
        size_t i = 0;
        p++;
        while (*p && *p != '"' && i + 1u < sizeof(buf)) {
            buf[i++] = *p++;
        }
        buf[i] = '\0';
        *out = strtol(buf, NULL, 0);
        return 0;
    }
    *out = strtol(p, NULL, 0);
    return 0;
}

/** Find matching closing brace, respecting strings and nesting. */
static const char *matching_brace(const char *start)
{
    int depth = 0;
    bool in_str = false;
    const char *p = start;
    for (; *p; p++) {
        if (in_str) {
            if (*p == '\\' && p[1] != '\0') {
                p++;
                continue;
            }
            if (*p == '"') {
                in_str = false;
            }
            continue;
        }
        if (*p == '"') {
            in_str = true;
        } else if (*p == '{') {
            depth++;
        } else if (*p == '}') {
            depth--;
            if (depth == 0) {
                return p;
            }
        }
    }
    return NULL;
}

int jv_load(const char *path, jv_file_t *out)
{
    FILE *f;
    long sz;
    char *buf;
    const char *p;
    size_t count = 0;

    if (path == NULL || out == NULL) {
        return -1;
    }
    memset(out, 0, sizeof(*out));

    f = fopen(path, "rb");
    if (f == NULL) {
        return -2;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -3;
    }
    sz = ftell(f);
    if (sz <= 0) {
        fclose(f);
        return -3;
    }
    rewind(f);
    buf = malloc((size_t)sz + 1u);
    if (buf == NULL) {
        fclose(f);
        return -4;
    }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf);
        fclose(f);
        return -5;
    }
    buf[sz] = '\0';
    fclose(f);

    p = strstr(buf, "\"vectors\"");
    if (p == NULL) {
        free(buf);
        return -6;
    }
    p = strchr(p, '[');
    if (p == NULL) {
        free(buf);
        return -6;
    }
    p++;

    while (count < JV_MAX_VECTORS) {
        const char *obj_start = strchr(p, '{');
        const char *obj_end;
        char tmp[JV_MAX_HEX];
        long v;
        jv_vector_t *vec;
        char *obj;
        size_t olen;

        if (obj_start == NULL) {
            break;
        }
        /* Stop if we left the vectors array */
        {
            const char *close = strchr(p, ']');
            if (close != NULL && close < obj_start) {
                break;
            }
        }
        obj_end = matching_brace(obj_start);
        if (obj_end == NULL) {
            break;
        }
        olen = (size_t)(obj_end - obj_start + 1);
        obj = malloc(olen + 1u);
        if (obj == NULL) {
            free(buf);
            return -4;
        }
        memcpy(obj, obj_start, olen);
        obj[olen] = '\0';

        vec = &out->vectors[count];
        memset(vec, 0, sizeof(*vec));
        (void)extract_string(obj, "id", vec->id, sizeof(vec->id));
        if (extract_string(obj, "wire_hex", vec->wire_hex, sizeof(vec->wire_hex)) == 0) {
            (void)jv_parse_hex(vec->wire_hex, vec->wire, sizeof(vec->wire), &vec->wire_len);
        }
        if (extract_string(obj, "payload_hex", tmp, sizeof(tmp)) == 0) {
            (void)jv_parse_hex(tmp, vec->payload, sizeof(vec->payload), &vec->payload_len);
        }
        if (extract_int(obj, "addr", &v) == 0) {
            vec->addr = (uint16_t)v;
        }
        if (extract_int(obj, "cmd", &v) == 0) {
            vec->cmd = (uint8_t)v;
        }
        if (extract_int(obj, "crc", &v) == 0) {
            vec->crc = (uint16_t)v;
            vec->has_crc = true;
        }
        free(obj);
        count++;
        p = obj_end + 1;
    }

    out->count = count;
    free(buf);
    return (count > 0u) ? 0 : -7;
}
