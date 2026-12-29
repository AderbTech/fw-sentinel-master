/**
 * @file combus_types.h
 * @brief COMBUS Rev 0.9 common types, addresses, product IDs, bitmasks.
 *
 * Spec: SEN-PRO-001 Rev 0.9 (DEC-68/71 unencrypted, DEC-61 serial-number addr).
 */
#ifndef SENTINEL_COMBUS_TYPES_H
#define SENTINEL_COMBUS_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Frame constants (SEN-PRO-001 §4)                                           */
/* -------------------------------------------------------------------------- */

#define COMBUS_SYNC0                 0xA5u
#define COMBUS_SYNC1                 0x58u
#define COMBUS_MAX_FRAME             32u
#define COMBUS_OVERHEAD              8u   /* sync(2)+hdr(4)+crc(2) */
#define COMBUS_MAX_PAYLOAD           24u  /* DEC-68/71: no seal */
#define COMBUS_HEADER_LEN            4u   /* ADDR lo/hi + CMD + LEN */
#define COMBUS_CRC_LEN               2u
#define COMBUS_SYNC_LEN              2u

#define COMBUS_CMD_DIR_REPLY         0x80u
#define COMBUS_CMD_CODE_MASK         0x7Fu

/* -------------------------------------------------------------------------- */
/* Special addresses (DEC-51 / DEC-61)                                        */
/* -------------------------------------------------------------------------- */

#define COMBUS_ADDR_GENERAL_CALL     0u
#define COMBUS_ADDR_BROADCAST        1u
#define COMBUS_ADDR_CONTROLLER       2u
#define COMBUS_ADDR_UNENROLLED       3u
#define COMBUS_ADDR_FIRST_DEVICE     10u
#define COMBUS_ADDR_MAX_DEVICES      256u

/* -------------------------------------------------------------------------- */
/* Command codes (SEN-PRO-001 §5 / DEC-73)                                    */
/* -------------------------------------------------------------------------- */

#define COMBUS_CMD_POLL              0x01u
#define COMBUS_CMD_IDENTIFY          0x02u
#define COMBUS_CMD_GET_TELEMETRY     0x03u
#define COMBUS_CMD_GET_EVENTS        0x04u
#define COMBUS_CMD_SET_CONFIG        0x05u
#define COMBUS_CMD_GET_CONFIG        0x06u
#define COMBUS_CMD_LOCATE            0x07u
#define COMBUS_CMD_GET_DIAG          0x08u
#define COMBUS_CMD_RESET             0x09u
#define COMBUS_CMD_FW_BEGIN          0x10u
#define COMBUS_CMD_FW_BLOCK          0x11u
#define COMBUS_CMD_FW_END            0x12u
#define COMBUS_CMD_FW_ACTIVATE       0x13u
#define COMBUS_CMD_SYNC_TIME         0x20u
#define COMBUS_CMD_NACK              0x7Fu

/* -------------------------------------------------------------------------- */
/* NACK reasons                                                               */
/* -------------------------------------------------------------------------- */

#define COMBUS_NACK_BAD_CMD          1u
#define COMBUS_NACK_BAD_LEN          2u
#define COMBUS_NACK_BAD_PARAM        3u
#define COMBUS_NACK_BUSY             4u
#define COMBUS_NACK_STATE            5u
#define COMBUS_NACK_AUTH             6u

/* -------------------------------------------------------------------------- */
/* Product IDs (SEN-PRO-001 §5.3)                                             */
/* -------------------------------------------------------------------------- */

#define COMBUS_PRODUCT_SH001         1u
#define COMBUS_PRODUCT_SH002         2u
#define COMBUS_PRODUCT_SH003         3u
#define COMBUS_PRODUCT_SH004         4u
#define COMBUS_PRODUCT_SH005         5u
#define COMBUS_PRODUCT_SH006         6u
#define COMBUS_PRODUCT_SH007         7u
#define COMBUS_PRODUCT_SH008         8u
#define COMBUS_PRODUCT_SH009         9u
#define COMBUS_PRODUCT_SH010         10u
#define COMBUS_PRODUCT_SH011         11u
#define COMBUS_PRODUCT_SH012         12u
#define COMBUS_PRODUCT_SH013         13u
#define COMBUS_PRODUCT_SH014         14u

/* -------------------------------------------------------------------------- */
/* Capability bits (IDENTIFY caps, 16-bit LE)                                 */
/* -------------------------------------------------------------------------- */

#define COMBUS_CAP_MIC               0x0001u
#define COMBUS_CAP_PIR_MW            0x0002u
#define COMBUS_CAP_ANTIMASK          0x0004u
#define COMBUS_CAP_BEAM              0x0008u
#define COMBUS_CAP_MMWAVE            0x0010u
#define COMBUS_CAP_LAMP              0x0020u
#define COMBUS_CAP_IMU               0x0040u
#define COMBUS_CAP_CLIMATE           0x0080u
#define COMBUS_CAP_LEAK              0x0100u
#define COMBUS_CAP_TELEMETRY         0x0200u
#define COMBUS_CAP_ZONES             0x0400u
/* Proposed extensions beyond SEN-PRO-001 §5.2 */
#define COMBUS_CAP_KEYPAD            0x0800u
#define COMBUS_CAP_DISPLAY           0x1000u
#define COMBUS_CAP_WL                0x2000u

/* -------------------------------------------------------------------------- */
/* POLL reply flags (§5.1)                                                    */
/* -------------------------------------------------------------------------- */

#define COMBUS_FLAG_TAMPER           0x01u
#define COMBUS_FLAG_FAULT            0x02u
#define COMBUS_FLAG_EVENT_PENDING    0x04u
#define COMBUS_FLAG_TELEM_READY      0x08u
#define COMBUS_FLAG_CFG_REQ          0x10u
#define COMBUS_FLAG_BOOT             0x20u

/* -------------------------------------------------------------------------- */
/* Common STATUS bits (§5.6 / DEC-59)                                         */
/* -------------------------------------------------------------------------- */

#define COMBUS_STATUS_TAMPER         0x01u
#define COMBUS_STATUS_FAULT          0x02u
#define COMBUS_STATUS_EVT_PEND       0x04u
#define COMBUS_STATUS_ALARM          0x08u
#define COMBUS_STATUS_CFG_REQ        0x10u
#define COMBUS_STATUS_BOOT           0x20u
#define COMBUS_STATUS_ENROLLED       0x40u

/* -------------------------------------------------------------------------- */
/* Common FAULT bits (§5.6 / DEC-59)                                          */
/* -------------------------------------------------------------------------- */

#define COMBUS_FAULT_VCOM_LO         0x01u
#define COMBUS_FAULT_VCOM_HI         0x02u
#define COMBUS_FAULT_SENS_FLT        0x04u  /* node-specific A */
#define COMBUS_FAULT_BUS_FLT         0x08u  /* node-specific B */
#define COMBUS_FAULT_CFG_CRC         0x10u
#define COMBUS_FAULT_STORE           0x20u
#define COMBUS_FAULT_TIME_NS         0x40u
#define COMBUS_FAULT_SEAL_ERR        0x80u  /* historical, unused after DEC-68 */

/* -------------------------------------------------------------------------- */
/* Event kinds (§5.4)                                                         */
/* -------------------------------------------------------------------------- */

#define COMBUS_EVT_ENDPOINT_CHANGE   1u
#define COMBUS_EVT_ZONE_SUPERVISION  2u
#define COMBUS_EVT_TAMPER            3u
#define COMBUS_EVT_SENSOR_FAULT      4u
#define COMBUS_EVT_THRESHOLD         5u
#define COMBUS_EVT_POWER             6u

/* -------------------------------------------------------------------------- */
/* Config layout offsets (enrolment / calibration)                            */
/* -------------------------------------------------------------------------- */

/** Assigned 16-bit bus address (SET_CONFIG offset 0, 2 octets LE). */
#define COMBUS_CFG_OFF_ADDR          0u
/** Sound calibration: offset (i16) + gain (u16) in 0.1 dB / Q8.8 (DEC-154). */
#define COMBUS_CFG_OFF_SOUND_CAL     16u
#define COMBUS_CFG_SOUND_CAL_LEN     4u

/* -------------------------------------------------------------------------- */
/* Timing helpers                                                             */
/* -------------------------------------------------------------------------- */

#define COMBUS_BITRATE               38400u
#define COMBUS_REPLY_TIMEOUT_MS      15u   /* DE/RE framing helper default */
#define COMBUS_MAX_RETRIES           2u
#define COMBUS_MISSING_CYCLES        3u

/* -------------------------------------------------------------------------- */
/* Packed structures                                                          */
/* -------------------------------------------------------------------------- */

/** Wire frame (decoded). Payload is unencrypted (DEC-68/71). */
typedef struct combus_frame {
    uint16_t addr;
    uint8_t  cmd;          /* bit7 = direction */
    uint8_t  len;          /* 0..COMBUS_MAX_PAYLOAD */
    uint8_t  payload[COMBUS_MAX_PAYLOAD];
} combus_frame_t;

/** POLL reply (3 octets). */
typedef struct combus_poll_reply {
    uint8_t endpoints;
    uint8_t flags;
    uint8_t ev_seq;
} combus_poll_reply_t;

/** IDENTIFY reply (20 octets). */
typedef struct combus_identify_reply {
    uint8_t  product_id;
    uint16_t caps;
    uint8_t  zone_mask;
    uint8_t  fw_major;
    uint8_t  fw_minor;
    uint8_t  fw_patch;
    uint8_t  hw_rev;
    uint8_t  uid[12];      /* STM32 96-bit unique device ID */
} combus_identify_reply_t;

/** Single event record (7 octets). */
typedef struct combus_event {
    uint8_t  seq;
    uint8_t  endpoint;
    uint8_t  kind;
    uint16_t value;
    uint16_t age_ms;
} combus_event_t;

/** GET_DIAG reply (17 octets; mock may append time_status). */
typedef struct combus_diag_reply {
    uint32_t uptime_s;
    uint16_t resets;
    uint8_t  reset_cause;
    uint32_t rx_ok;
    uint16_t crc_err;
    uint16_t vcom_mv;
    int16_t  temp_c10;
} combus_diag_reply_t;

/** Result codes for codec / engines. */
typedef enum combus_status {
    COMBUS_OK = 0,
    COMBUS_ERR_NULL = -1,
    COMBUS_ERR_LEN = -2,
    COMBUS_ERR_CRC = -3,
    COMBUS_ERR_SYNC = -4,
    COMBUS_ERR_BUF = -5,
    COMBUS_ERR_PARAM = -6,
    COMBUS_ERR_STATE = -7,
    COMBUS_ERR_TIMEOUT = -8,
    COMBUS_ERR_NACK = -9,
    COMBUS_ERR_BUSY = -10
} combus_status_t;

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_COMBUS_TYPES_H */
