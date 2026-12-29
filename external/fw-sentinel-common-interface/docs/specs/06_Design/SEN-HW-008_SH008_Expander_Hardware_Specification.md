# SEN-HW-008 – SH008 Expander Hardware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-HW-008**

| Field | Value |
|---|---|
| Document number | SEN-HW-008 |
| Title | SH008 Expander Hardware Specification |
| Parent documents | [SEN-NOD-001](SEN-NOD-001_COMBUS_Node_Base_Specification.md) |
| Revision | 0.1 DRAFT |
| Date | 18 November 2026 |
| Owner (role) | Hardware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | SH008 8-zone expander (MVP) |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Product specification for the SH008 Expander in the MVP: 8 more supervised DEOL zones on COMBUS. Build details: [SH008-expander.md](hardware/SH008-expander.md). Base block: [SEN-NOD-001](SEN-NOD-001_COMBUS_Node_Base_Specification.md).

## 2 Summary (Doc unless marked)

| Item | Value |
|---|---|
| MCU | STM32U375CEUxQ on the shared node base |
| Firmware | FW-003-SENTINEL-NODE, product id 8 |
| Endpoints | Bits 0–7 = zones 1–8, zone_mask 0xFF; tamper is a node tamper, not a ninth zone |
| Zone pins | PA1, PA2, PA3, PA4, PA5, PA6, PA7, PB0 (ADC1) |
| Front end | Same as SH001: 10 kΩ to 3.3 V, 4.7 kΩ EOL, +10 kΩ alarm; own return per zone |
| 12 V | Fused +12V in/out for bought PIR heads; not from VCOM |
| Board | 100 × 50 mm, 2 layers (size Proposed; 100 mm User limit) |
| Not on board | Reed, IMU, PIR, MW, beam, siren, PGM |

## 3 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-NOD-012 | SH008 shall classify its 8 zones locally using the SH001 front-end thresholds and report alarm and supervision per zone. | Expander behaviour. | SYS-001 |
| CMP-EXP-001 | SH008 shall be a 100 × 50 mm 2-layer board with 8 zones on a 16-way 5.0 mm bottom-edge terminal and COMBUS and 12 V aux on the top edge. | SH008 page (User limit 100 mm). | SYS-032, SUB-NOD-012 |
| CMP-EXP-002 | SH008 zone inputs shall be on PA1, PA2, PA3, PA4, PA5, PA6, PA7 and PB0 (ADC1). | Pin map. | SUB-NOD-012 |
| CMP-EXP-003 | SH008 shall report product id 8 and zone_mask 0xFF. | SH008 page. | SUB-NOD-005 |
| CMP-EXP-004 | SH008 shall pass a fused +12V aux from its input to its output terminal for bought PIR heads; the rail shall not be derived from VCOM. | SH008 page. | IF-AUX-001 |
| CMP-EXP-005 | SH008 shall sample each zone at least every 50 ms and report a changed zone within the next POLL. | Response inside SYS-006. | SUB-NOD-012, SYS-006 |


## 4 Zone processing (Proposed)

```mermaid
flowchart LR
  ADC["ADC1 scan 8 ch<br/>every 50 ms"] --> F["Average 4 samples"]
  F --> C{"Compare thresholds<br/>0.5 / 1.5 / 2.65 V"}
  C --> D["Debounce (default 300 ms,<br/>set by controller)"]
  D --> E["Endpoint bit = ALARM<br/>supervision = SHORT/OPEN"]
  E --> P["POLL reply bits + EVENT_PENDING"]
  E --> Q["Event queue (latched)"]
```

The node reports the classified state; the controller decides alarm vs tamper by zone type and arming state. Raw millivolts per zone are in GET_DIAG for installers (`zone get`).

## 5 Telemetry and diagnostics

No product telemetry. Diagnostics: per-zone raw mV, bus counters, VCOM, +12V present (if a sense divider is fitted – [TBD]), resets.

## 6 Open items

OI-EXP-01 fuse and terminal family; OI-NOD-01 addressing.
