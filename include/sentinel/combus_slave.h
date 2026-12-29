/**
 * @file combus_slave.h
 * @brief COMBUS slave state-machine / command dispatcher for nodes.
 */
#ifndef SENTINEL_COMBUS_SLAVE_H
#define SENTINEL_COMBUS_SLAVE_H

#include "sentinel/combus_types.h"
#include "sentinel/combus_frame.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct combus_slave combus_slave_t;

/** Application callbacks — product layer fills these. */
typedef struct combus_slave_ops {
    /** Fill POLL reply. */
    int (*on_poll)(void *ctx, combus_poll_reply_t *out);
    /** Fill IDENTIFY reply (UID from STM32 96-bit). */
    int (*on_identify)(void *ctx, combus_identify_reply_t *out);
    /** Fill GET_TELEMETRY payload; set *len. */
    int (*on_get_telemetry)(void *ctx, uint8_t *buf, size_t cap, uint8_t *len);
    /** GET_EVENTS from_seq → count + events (max 2). */
    int (*on_get_events)(void *ctx, uint8_t from_seq,
                         uint8_t *count, combus_event_t *ev, size_t max_ev);
    /** SET_CONFIG chunk; return COMBUS_OK or NACK reason via *nack. */
    int (*on_set_config)(void *ctx, uint16_t offset,
                         const uint8_t *chunk, uint8_t chunk_len, uint8_t *nack);
    /** GET_CONFIG. */
    int (*on_get_config)(void *ctx, uint16_t offset, uint8_t len,
                         uint8_t *out, uint8_t *out_len);
    /** LOCATE for @p seconds. */
    int (*on_locate)(void *ctx, uint8_t seconds);
    /** GET_DIAG. */
    int (*on_get_diag)(void *ctx, combus_diag_reply_t *out);
    /** RESET mode 0=reboot, 1=factory default. */
    int (*on_reset)(void *ctx, uint8_t mode);
    /** FW_* — optional; return COMBUS_ERR_STATE / NACK if unsupported. */
    int (*on_fw_begin)(void *ctx, uint32_t size, const uint8_t ver[3],
                       const uint8_t sha_prefix[8]);
    int (*on_fw_block)(void *ctx, uint16_t block_no, const uint8_t data[16]);
    int (*on_fw_end)(void *ctx, const uint8_t sha_prefix[8]);
    int (*on_fw_activate)(void *ctx);
    /** SYNC_TIME (general call, no reply). */
    int (*on_sync_time)(void *ctx, uint32_t unix_s, uint16_t ms);
    /**
     * Called when SET_CONFIG assigns a bus address (enrolment).
     * Slave stores @p addr and sets enrolled=true.
     */
    int (*on_assign_addr)(void *ctx, uint16_t addr);
    void *ctx;
} combus_slave_ops_t;

struct combus_slave {
    uint16_t              addr;       /* COMBUS_ADDR_UNENROLLED until enrolled */
    bool                  enrolled;
    combus_slave_ops_t    ops;
    combus_frame_collector_t collector;
    uint8_t               locate_remaining_s;
};

void combus_slave_init(combus_slave_t *s, const combus_slave_ops_t *ops);

/** Mark enrolled with assigned address (also via on_assign_addr). */
void combus_slave_set_enrolled(combus_slave_t *s, uint16_t addr);

/** Clear enrolment → answer address 3 again. */
void combus_slave_clear_enrolment(combus_slave_t *s);

/**
 * Feed one RX octet. When a complete addressed request is decoded and
 * handled, a reply is written to @p reply_buf (0 if general-call / no reply).
 * @return bytes to TX, 0 if nothing to send, negative on error.
 */
int combus_slave_feed(combus_slave_t *s, uint8_t byte,
                      uint8_t *reply_buf, size_t reply_cap);

/**
 * Handle a fully decoded request frame (unit-test / batch path).
 * @return bytes written to reply_buf.
 */
int combus_slave_handle(combus_slave_t *s, const combus_frame_t *req,
                        uint8_t *reply_buf, size_t reply_cap);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_SLAVE_H */
