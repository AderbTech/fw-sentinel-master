/**
 * @file bus_transport.h
 * @brief Zephyr UART + DE/RE transport for combus_master_transport_t.
 */
#ifndef SENTINEL_BUS_TRANSPORT_H
#define SENTINEL_BUS_TRANSPORT_H

#include "sentinel/combus_master.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct bus_stats {
	uint32_t tx_frames;
	uint32_t rx_frames;
	uint32_t crc_errors;
	uint32_t timeouts;
	uint32_t nacks;
} bus_stats_t;

/** Init UART/DE and fill @p t for combus_master_init. */
int bus_transport_init(combus_master_transport_t *t);

bus_stats_t *bus_stats(void);

/** UART TX→RX loopback using a valid COMBUS POLL frame. */
int bus_loopback_test(void);

/** Encode + TX a raw frame (CLI / debug); does not wait for reply. */
int bus_send_frame(const combus_frame_t *frame);

/**
 * Wait for one CRC-valid frame (used by loopback / raw helpers).
 * Returns COMBUS_OK or COMBUS_ERR_TIMEOUT / CRC.
 */
int bus_recv_frame(combus_frame_t *frame, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_BUS_TRANSPORT_H */
