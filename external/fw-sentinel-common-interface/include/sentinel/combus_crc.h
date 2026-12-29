/**
 * @file combus_crc.h
 * @brief CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF, no reflect, no xorout).
 */
#ifndef SENTINEL_COMBUS_CRC_H
#define SENTINEL_COMBUS_CRC_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Compute CRC-16/CCITT-FALSE over @p data.
 * Covers header+payload only (not the sync octets). Result is host-endian;
 * on the wire it is sent little-endian (low octet first).
 */
uint16_t combus_crc16(const uint8_t *data, size_t len);

/**
 * Incremental update (init with 0xFFFF for a new frame).
 */
uint16_t combus_crc16_update(uint16_t crc, const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_CRC_H */
