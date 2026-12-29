/**
 * @file combus_master.h
 * @brief COMBUS master transaction / polling / enrolment engine.
 */
#ifndef SENTINEL_COMBUS_MASTER_H
#define SENTINEL_COMBUS_MASTER_H

#include "sentinel/combus_types.h"
#include "sentinel/combus_frame.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Transport ops supplied by the application (UART + DE/RE). */
typedef struct combus_master_transport {
    /**
     * Transmit @p len bytes. Must drive DE high for the duration and
     * release within 1 character after the last stop bit.
     * @return 0 on success, negative on error.
     */
    int (*tx)(void *ctx, const uint8_t *data, size_t len);
    /**
     * Receive up to @p cap bytes with @p timeout_ms.
     * @return bytes received, 0 on timeout, negative on error.
     */
    int (*rx)(void *ctx, uint8_t *buf, size_t cap, uint32_t timeout_ms);
    void *ctx;
} combus_master_transport_t;

typedef struct combus_enrolled_node {
    uint16_t addr;
    uint8_t  product_id;
    uint16_t caps;
    uint8_t  uid[12];
    uint8_t  fail_cycles;
    bool     class_a;      /* alarm-class → every cycle */
    bool     present;
} combus_enrolled_node_t;

#define COMBUS_MASTER_MAX_NODES 256u

typedef struct combus_master {
    combus_master_transport_t transport;
    combus_enrolled_node_t    nodes[COMBUS_MASTER_MAX_NODES];
    uint16_t                  node_count;
    uint16_t                  next_free_addr;
    uint32_t                  reply_timeout_ms;
    uint8_t                   max_retries;
} combus_master_t;

void combus_master_init(combus_master_t *m, const combus_master_transport_t *t);

/**
 * Build + send a request and wait for a matching reply (by ADDR).
 * Retries up to max_retries. Late / mismatched replies discarded.
 * @return COMBUS_OK, COMBUS_ERR_TIMEOUT, COMBUS_ERR_NACK, etc.
 */
int combus_master_transact(combus_master_t *m,
                           uint16_t addr, uint8_t cmd,
                           const uint8_t *req_payload, uint8_t req_len,
                           combus_frame_t *reply);

int combus_master_poll(combus_master_t *m, uint16_t addr,
                       combus_poll_reply_t *out);

int combus_master_identify(combus_master_t *m, uint16_t addr,
                           combus_identify_reply_t *out);

int combus_master_get_telemetry(combus_master_t *m, uint16_t addr,
                                uint8_t *out, size_t cap, uint8_t *out_len);

int combus_master_locate(combus_master_t *m, uint16_t addr, uint8_t seconds);

int combus_master_sync_time(combus_master_t *m, uint32_t unix_s, uint16_t ms);

/**
 * Enrolment via address 3 (DEC-61/69/70):
 * 1. IDENTIFY on addr 3 → learn UID + product
 * 2. SET_CONFIG offset 0 with next free address (>= 10)
 * Returns assigned address in @p assigned_addr.
 */
int combus_master_enrol(combus_master_t *m,
                        const uint8_t expected_uid[12], /* NULL = accept any */
                        uint16_t *assigned_addr,
                        combus_identify_reply_t *ident);

/** Register a node already known (e.g. restored from NVM). */
int combus_master_add_node(combus_master_t *m, const combus_enrolled_node_t *n);

/** Find next free address >= COMBUS_ADDR_FIRST_DEVICE. */
uint16_t combus_master_alloc_addr(combus_master_t *m);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_MASTER_H */
