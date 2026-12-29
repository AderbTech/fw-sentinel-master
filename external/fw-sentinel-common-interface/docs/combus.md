# COMBUS Rev 0.9

Wire protocol for the Sentinel RS-485 bus. Spec snapshot:
[SEN-PRO-001](specs/10_Interfaces/SEN-PRO-001_COMBUS_Protocol_Specification.md).
Normative API: headers under [`include/sentinel/combus_*.h`](../include/sentinel/).

## Frame format

```
┌──────┬──────┬──────────┬─────┬─────┬────────────┬──────────┐
│ SYNC │ SYNC │ ADDR LE  │ CMD │ LEN │  PAYLOAD   │ CRC LE   │
│  A5  │  58  │  2 octets│ 1   │  1  │ 0–24 bytes │ 2 octets │
└──────┴──────┴──────────┴─────┴─────┴────────────┴──────────┘
```

| Constant | Value |
|---|---|
| Sync | `0xA5 0x58` |
| Max frame | 32 octets |
| Overhead | 8 (sync + header + CRC) |
| Max payload | 24 (no seal — DEC-68/71) |
| CMD bit 7 | reply direction (`COMBUS_CMD_DIR_REPLY`) |

Encode / decode:

```c
#include "sentinel/combus_frame.h"

combus_frame_t f = { .addr = 269, .cmd = COMBUS_CMD_POLL, .len = 0 };
uint8_t wire[COMBUS_MAX_FRAME];
int n = combus_frame_encode(&f, wire, sizeof wire);

combus_frame_t out;
if (combus_frame_decode(wire, (size_t)n, &out) == COMBUS_OK) {
    /* out.addr, out.cmd, out.payload */
}
```

Streaming RX: `combus_frame_collector_feed()` — returns `1` when a full valid
frame is ready.

## CRC

CRC-16/CCITT-FALSE over **header + payload only** (not sync):

| Parameter | Value |
|---|---|
| Poly | `0x1021` |
| Init | `0xFFFF` |
| Reflect in/out | no |
| Xorout | `0x0000` |
| Wire endian | little (low octet first) |

```c
#include "sentinel/combus_crc.h"
uint16_t crc = combus_crc16(header_and_payload, len);
```

Golden example (POLL addr 269): wire `A5580D01010047B9`, CRC `0xB947`.

## Addressing and enrolment

| Address | Role |
|---|---|
| 0 | General call |
| 1 | Broadcast |
| 2 | Controller |
| **3** | Unenrolled node (IDENTIFY / SET_CONFIG) |
| **≥ 10** | Assigned device addresses |

Enrolment (DEC-61/69/70):

1. Master `IDENTIFY` on address **3** → product id, caps, 12-byte UID
2. Master `SET_CONFIG` offset `COMBUS_CFG_OFF_ADDR` (0) with next free addr ≥ 10
3. Slave stores address, sets enrolled; further traffic uses the assigned addr

```c
uint16_t assigned;
combus_identify_reply_t ident;
int rc = combus_master_enrol(&master, NULL /* any UID */, &assigned, &ident);
```

On the slave, `on_assign_addr` (or `combus_slave_set_enrolled`) records the
address. Until enrolled, the slave answers only address 3 (plus general call /
broadcast as defined by the engine).

## Command codes

| Code | Name | Notes |
|---|---|---|
| `0x01` | POLL | Reply: endpoints, flags, ev_seq |
| `0x02` | IDENTIFY | 20-octet identity |
| `0x03` | GET_TELEMETRY | Product-specific body |
| `0x04` | GET_EVENTS | Up to 2 events |
| `0x05` | SET_CONFIG | Offset + chunk |
| `0x06` | GET_CONFIG | |
| `0x07` | LOCATE | Blink / locate seconds |
| `0x08` | GET_DIAG | Uptime, CRC errs, VCOM, … |
| `0x09` | RESET | 0=reboot, 1=factory |
| `0x10`–`0x13` | FW_* | Begin / block / end / activate |
| `0x20` | SYNC_TIME | General call, no reply |
| `0x7F` | NACK | Reason octet |

Reply CMD = request code \| `0x80`.

### NACK reasons

`BAD_CMD`, `BAD_LEN`, `BAD_PARAM`, `BUSY`, `STATE`, `AUTH` (`COMBUS_NACK_*`).

## STATUS / FAULT bits

Common GET_TELEMETRY / POLL header fields (DEC-59):

**STATUS** (`COMBUS_STATUS_*`):

| Bit | Meaning |
|---|---|
| `0x01` | TAMPER |
| `0x02` | FAULT |
| `0x04` | EVT_PEND |
| `0x08` | ALARM |
| `0x10` | CFG_REQ |
| `0x20` | BOOT |
| `0x40` | ENROLLED |

**FAULT** (`COMBUS_FAULT_*`):

| Bit | Meaning |
|---|---|
| `0x01` | VCOM_LO |
| `0x02` | VCOM_HI |
| `0x04` | SENS_FLT (node-specific A) |
| `0x08` | BUS_FLT (node-specific B) |
| `0x10` | CFG_CRC |
| `0x20` | STORE |
| `0x40` | TIME_NS |
| `0x80` | SEAL_ERR (historical; unused after DEC-68) |

**POLL flags** (`COMBUS_FLAG_*`): TAMPER, FAULT, EVENT_PENDING, TELEM_READY,
CFG_REQ, BOOT.

## Master usage

```c
#include "sentinel/combus_master.h"

static int my_tx(void *ctx, const uint8_t *d, size_t n) { /* DE high, UART TX */ }
static int my_rx(void *ctx, uint8_t *b, size_t cap, uint32_t to_ms) { /* … */ }

combus_master_t master;
combus_master_transport_t t = { .tx = my_tx, .rx = my_rx, .ctx = NULL };
combus_master_init(&master, &t);

combus_poll_reply_t poll;
if (combus_master_poll(&master, 10, &poll) == COMBUS_OK) {
    /* poll.endpoints, poll.flags, poll.ev_seq */
}

uint8_t telem[24];
uint8_t tlen = 0;
combus_master_get_telemetry(&master, 10, telem, sizeof telem, &tlen);
```

Helpers: `combus_master_identify`, `combus_master_locate`,
`combus_master_sync_time`, `combus_master_add_node`, `combus_master_alloc_addr`.
Default reply timeout 15 ms, max retries 2.

## Slave usage

```c
#include "sentinel/combus_slave.h"

static int on_poll(void *ctx, combus_poll_reply_t *out)
{
    out->endpoints = 0x01;
    out->flags = COMBUS_FLAG_TELEM_READY;
    out->ev_seq = 1;
    return COMBUS_OK;
}

static int on_identify(void *ctx, combus_identify_reply_t *out)
{
    memset(out, 0, sizeof *out);
    out->product_id = COMBUS_PRODUCT_SH009;
    out->caps = COMBUS_CAP_CLIMATE | COMBUS_CAP_TELEMETRY;
    out->zone_mask = 0xF7;
    /* fill fw_* and uid[12] */
    return COMBUS_OK;
}

combus_slave_ops_t ops = {
    .on_poll = on_poll,
    .on_identify = on_identify,
    /* .on_get_telemetry, .on_assign_addr, … */
    .ctx = NULL,
};

combus_slave_t slave;
combus_slave_init(&slave, &ops);

uint8_t reply[COMBUS_MAX_FRAME];
int n = combus_slave_feed(&slave, rx_byte, reply, sizeof reply);
if (n > 0) {
    /* TX reply[0..n) on RS-485 */
}
```

Batch / unit-test path: `combus_slave_handle(&slave, &req, reply, cap)`.

## Config offsets

| Offset | Content |
|---|---|
| `COMBUS_CFG_OFF_ADDR` (0) | Assigned bus address (u16 LE) |
| `COMBUS_CFG_OFF_SOUND_CAL` (16) | Sound cal: i16 offset + u16 Q8.8 gain (DEC-154), 4 octets |

## Timing

| Constant | Value |
|---|---|
| Bitrate | 38400 |
| Reply timeout | 15 ms |
| Max retries | 2 |
| Missing cycles | 3 (mark node absent) |

See also [nodes.md](nodes.md) for GET_TELEMETRY layouts and [testing.md](testing.md)
for golden frames.
