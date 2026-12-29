# Node types (SH001–SH015)

Product registry: [`include/sentinel/product.h`](../include/sentinel/product.h)
and [`src/nodes/product.c`](../src/nodes/product.c). Per-product types:
[`include/sentinel/nodes/`](../include/sentinel/nodes/). Umbrella:
[`nodes.h`](../include/sentinel/nodes.h).

## Tagged union and dispatcher

`sentinel_node_telemetry_t` holds a product id and a union of per-node structs
(plus `raw[COMBUS_MAX_PAYLOAD]`):

```c
#include "sentinel/nodes/telemetry.h"

sentinel_node_telemetry_t t;
sentinel_telemetry_decode(SENTINEL_PRODUCT_SH009, buf, len, &t);
/* use t.u.sh009 … */

t.product = SENTINEL_PRODUCT_SH009;
t.u.sh009 = /* … */;
uint8_t out[20];
int n = sentinel_telemetry_encode(SENTINEL_PRODUCT_SH009, &t, out, sizeof out);
```

| API | Role |
|---|---|
| `sentinel_telemetry_encode` | Dispatch encode by product |
| `sentinel_telemetry_decode` | Dispatch decode; sets `out->product` |
| `sentinel_telemetry_len` | Expected payload length (0 if none) |

Implementation: [`src/nodes/telemetry_dispatch.c`](../src/nodes/telemetry_dispatch.c)
calls the per-node `sentinel_sh0xx_telemetry_{en,de}code` functions. Products
without a COMBUS layout return `COMBUS_ERR_STATE`.

**Common header (DEC-59)** on every COMBUS GET_TELEMETRY body:

| Octet | Field |
|---|---|
| D0 | STATUS (`COMBUS_STATUS_*`) |
| D1 | FAULT (`COMBUS_FAULT_*`) |
| D2 | EV_SEQ |
| D3+ | Product-specific (often endpoint / zone bits) |

Default draft budget: **20 octets** (`SENTINEL_TELEM_LEN_DEFAULT`).

Layout maturity (`sentinel_layout_status_t`):

- **DECIDED** — wire offsets locked (SH009 only today)
- **DRAFT** — proposed under the 20/24-octet budget; may change until a DEC locks them
- **NONE** — no GET_TELEMETRY body (host / WL / reference)

---

## SH001 — Main controller

| | |
|---|---|
| Product ID | 1 |
| Link | Host (`SENTINEL_LINK_HOST`) |
| COMBUS slave | no |
| Caps / zone mask | — / `0xFF` (local panel zones) |
| Telem len / layout | 0 / **NONE** |
| Class A | yes (host) |

Workbench / host-side types only (`sentinel_sh001_status_t`,
`sentinel_sh001_config_t`): local DEOL zone alarm/fault masks, PGM, siren,
VCOM, enrolled count, entry/exit/siren timeouts. No wire encode/decode.

---

## SH002 — Keypad (Halo)

| | |
|---|---|
| Product ID | 2 |
| Link | COMBUS |
| Caps | `COMBUS_CAP_KEYPAD` |
| Zone / EP mask | `0x0F` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Endpoints:** TAMPER `0x01`, KEY_EVENT `0x02`, RFID `0x04`, DURESS `0x08`.

**Telemetry:** D0–D2 header, D3 endpoints, D4 `last_key`, D5 `key_flags`,
D6 `backlight` %, D7–D19 reserved 0.

**Config:** backlight %, beep, backlight timeout, language.

---

## SH003 — Display panel

| | |
|---|---|
| Product ID | 3 |
| Link | TBD (Phase 3) |
| COMBUS slave | no |
| Layout | **NONE** |

Host→display status (`armed`, `fault`, text lines) — not a COMBUS wire layout.

---

## SH004 — Control center

| | |
|---|---|
| Product ID | 4 |
| Link | WL |
| Caps | `COMBUS_CAP_WL` |
| Layout | **NONE** |

WL host status/config for Phase 3; not COMBUS.

---

## SH005 — Earlier panel (reference)

| | |
|---|---|
| Product ID | 5 |
| Link | none |
| Layout | **NONE** |

Placeholder types only; not a build target.

---

## SH006 — Contact (wireless)

| | |
|---|---|
| Product ID | 6 |
| Link | WL |
| Caps | `COMBUS_CAP_WL \| COMBUS_CAP_IMU` |
| Zone mask | `0x1F` |
| Layout | **NONE** (no COMBUS telem) |
| Class A | yes |

Sensing twin of SH014. Endpoints: OPENING, SHOCK, TILT, TAMPER, EXT_NC.
State includes battery % and RSSI for the WL path.

---

## SH007 — Glass

| | |
|---|---|
| Product ID | 7 |
| Link | COMBUS |
| Caps | `COMBUS_CAP_MIC` |
| Zone / EP mask | `0x07` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Endpoints:** BREAK `0x01`, WALKTEST `0x02`, TAMPER `0x04`.

**Telemetry:** header + D3 endpoints; D4–D19 reserved 0.

**Config:** sensitivity, walk-test enable, hold_ms.

---

## SH008 — Expander

| | |
|---|---|
| Product ID | 8 |
| Link | COMBUS |
| Caps | `COMBUS_CAP_ZONES` |
| Zone mask | `0xFF` (8 DEOL) |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Telemetry:** D0–D2 header, D3 `zone_bits` (bit *n* = zone *n*+1 ALARM);
remaining octets 0. Supervision detail stays in events/diag.

**Config:** short/alarm/normal mV thresholds, debounce_ms, draft PGM modes
(2 PGM reserved).

Also exposed as legacy `combus_telem_sh008_t` in `combus_telemetry.h`.

---

## SH009 — Atmo

| | |
|---|---|
| Product ID | 9 |
| Link | COMBUS |
| Caps | CLIMATE \| LEAK \| TELEMETRY |
| Zone / EP mask | `0xF7` |
| Telem len / layout | 20 / **DECIDED** (DEC-58/59) |
| Class A | no (Class B) |

**Endpoints:** FREEZE, HEAT, LEAK, reserved3, IAQ, TX_CONTACT, TAMPER, BUS_FAULT.

**Telemetry (locked):**

| Octets | Field | Units |
|---|---|---|
| D0–D2 | STATUS / FAULT / EV_SEQ | |
| D3 | zone (endpoints) | |
| D4–D5 | temp | i16, 0.1 °C |
| D6–D7 | RH | u16, 0.1 %RH |
| D8–D10 | pressure | u24 Pa |
| D11–D13 | lux | u24 lux |
| D14–D15 | sound | u16, 0.1 dB SPL |
| D16–D19 | reserved | 0 |

**Config:** freeze/heat °C×10, IAQ threshold (1–5), telem interval (default 60 s),
sound offset / Q8.8 gain (DEC-154).

Fault aliases: `SENTINEL_SH009_FAULT_SENS` / `_BUS` → `COMBUS_FAULT_SENS_FLT` /
`BUS_FLT`. Drivers follow the **KiCad BOM** (AHT20, ENS160, SPL07, VEML7700,
ICS-43434, ST7735) — see [specs/README.md](specs/README.md).

---

## SH010 — Eye Dual

| | |
|---|---|
| Product ID | 10 |
| Link | COMBUS |
| Caps | PIR_MW \| ANTIMASK |
| Zone / EP mask | `0x07` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Endpoints:** MOTION (PIR ∧ MW), ANTIMASK, TAMPER.

**Telemetry:** header, D3 EP, D4 `pir_level`, D5 `mw_level` (0–100 walk-test).

**Config:** pet immunity, sensitivity, antimask enable, pulse_count.

---

## SH011 — Vector

| | |
|---|---|
| Product ID | 11 |
| Link | COMBUS (RX) |
| Caps | BEAM \| TELEMETRY |
| Zone / EP mask | `0x0F` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Endpoints:** BREAK (dual AND), ANTICRAWL, ALIGN_FLT, TAMPER.

**Telemetry:** header, D3 EP, D4 `alignment_q` (0–100), D5 `distance_dm` (0.1 m).

**Config:** dual_and_required, align_warn_pct.

---

## SH012 — Eye Pro

| | |
|---|---|
| Product ID | 12 |
| Link | COMBUS |
| Caps | MMWAVE \| TELEMETRY |
| Zone / EP mask | `0x0F` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

**Endpoints:** MOTION, OCCUPIED, DIRECTION, TAMPER.

**Telemetry:** header, D3 EP, D4 confidence (0–100), D5 direction
(`NONE` / `IN` / `OUT`).

**Config:** mount_mode, sensitivity, occupied_hold_s.

---

## SH013 — Flood

| | |
|---|---|
| Product ID | 13 |
| Link | COMBUS |
| Caps | MMWAVE \| LAMP |
| Zone / EP mask | `0x0F` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

Docs: no measurement blob in rev 1. DRAFT encode still provides header + EP so
Master/Workbench have a stable shape; keep `TELEM_READY` clear on rev1 firmware.

**Endpoints:** MOTION, OCCUPIED, LAMP, TAMPER.

**Config:** lamp_timeout_s, daylight_mv, pir_and_mmwave.

---

## SH014 — Contact Plus

| | |
|---|---|
| Product ID | 14 |
| Link | COMBUS |
| Caps | `COMBUS_CAP_IMU` |
| Zone / EP mask | `0x0F` |
| Telem len / layout | 20 / **DRAFT** |
| Class A | yes |

Docs: no telemetry blob. DRAFT header + endpoints (+ optional `imu_present` at
D4); `TELEM_READY` unused unless a future DEC adds measurements.

**Endpoints:** OPENING, SHOCK, TILT, TAMPER.

**Config:** tilt_enable, shock sensitivity/debounce, tilt debounce.

---

## SH015 — Particle (reserved)

| | |
|---|---|
| Product ID | 15 |
| Link | COMBUS (reserved) |
| Caps | TELEMETRY |
| Telem len / layout | 0 / **NONE** |

Portfolio slot only; no encode/decode yet.

---

## Lookup helpers

```c
const sentinel_product_info_t *info = sentinel_product_info(SENTINEL_PRODUCT_SH009);
bool slave = sentinel_product_is_combus_slave(id);
const char *name = sentinel_product_short_name(id); /* "SH009" or "?" */
```

`info->layout`, `info->telem_len`, `info->default_caps`, `info->notes` describe
maturity and defaults used by Master/Workbench.
