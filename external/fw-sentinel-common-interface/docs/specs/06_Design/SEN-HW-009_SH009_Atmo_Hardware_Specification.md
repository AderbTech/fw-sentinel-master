# SEN-HW-009 – SH009 Atmo Hardware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-HW-009**

| Field | Value |
|---|---|
| Document number | SEN-HW-009 |
| Title | SH009 Atmo Hardware Specification |
| Parent documents | [SEN-NOD-001](SEN-NOD-001_COMBUS_Node_Base_Specification.md) |
| Revision | 0.7 DRAFT |
| Date | 15 December 2026 |
| Owner (role) | Hardware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | SH009 Atmo environment node (MVP) |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.2 DRAFT | 10 December 2026 | Section 5: SH009 telemetry layout v1 now includes sound_dba10 (offset 17, u16, 0.1 dBA, little-endian, MP34DT05-A); total 19 octets including layout_ver (OI-ATM-06, decided 10 December 2026, B. van Breda). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | AGS10 dropped from SH009 for now (DEC-36); CO2 dropped, 4–20 mA code path kept (DEC-15); MP34DT05-A custom STM32 HAL driver (DEC-37). | B. van Breda | [TBD] |
| 0.6 DRAFT | 15 December 2026 | §5 replaced by the 20-octet telemetry data area (DEC-58): no 4–20 mA, TVOC, layout_ver or board_temp; 4 octets reserved for a possible Atmo Pro, 2 spare. TVOC/IAQ question raised (OI-ATM-07). | B. van Breda | [TBD] |
| 0.7 DRAFT | 15 December 2026 | §5 telemetry table rearranged to the common header first (DEC-59): D0 STATUS, D1 FAULT, D2 EV_SEQ, D3 zone, measurements from D4; 16 used, 4 reserved, 0 spare. IAQ threshold endpoint (zone bit 4) kept (DEC-60). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Product specification for the SH009 Atmo environment node in the MVP. Build details: [SH009-atmo.md](hardware/SH009-atmo.md). Base block: [SEN-NOD-001](SEN-NOD-001_COMBUS_Node_Base_Specification.md).

## 2 Summary (Doc / User)

| Item | Value |
|---|---|
| MCU / firmware | STM32U375CEUxQ; FW-003-SENTINEL-NODE, product id 9 |
| Board | Round Ø75, 2 layers, thermal slot at Y = 50 (shape User, size Proposed) |
| Sensors (I2C1 PB6/PB7) | SHT30 0x44, HP203B 0x76, VEML7700 0x10, one VOC: ZMOD4410 0x32 (first 20 builds) or AGS10 0x1A; LM75 0x48 footprint DNP |
| Inputs | Leak probe PA2; transmitter dry contact PA4; tamper PC13 |
| Interrupt | SHT30 ALERT on PB15; ZMOD4410 INT not on ALERT (push-pull) |
| Removed | 4–20 mA (PA3 back to spare); no CO2; no gas cell |

**Decisions of 10 December 2026 (B. van Breda):**
- **AGS10 dropped from SH009 for now (DEC-36).** It was an optional extra and cannot run with the I2C clock at 15 kHz or below. The VOC sensor is the ZMOD4410; TVOC was later removed from the telemetry frame (DEC-58); the IAQ threshold endpoint (zone bit 4) is kept (DEC-60, 15 December 2026, B. van Breda: "SH009 will have some way of getting IAQ so keep it in"). OI-ATM-01 (AGS10 supply) is superseded; the ≤ 15 kHz part of OI-ATM-03 no longer applies.
- **CO2 sensor dropped; 4–20 mA code path kept (DEC-15).** The 4–20 mA input hardware stays removed from SH009 rev 1, but the 4–20 mA input code path stays in the apps and firmware, because other sensors may use it.
- **Microphone driver (DEC-37).** The MP34DT05-A gets a custom driver written directly against the STM32 HAL (ADF/MDF audio filter), called from Zephyr, rather than a Zephyr driver.
| Capability | COMBUS_CAP_CLIMATE \| COMBUS_CAP_LEAK \| COMBUS_CAP_TELEMETRY |

## 3 Endpoints (Doc)

| Bit | Endpoint |
|---|---|
| 0 | Freeze (low temperature) |
| 1 | Heat (high temperature) |
| 2 | Flood / leak |
| 3 | Reserved (was gas loop) |
| 4 | IAQ threshold |
| 5 | Transmitter dry-contact status |
| 6 | Tamper |
| 7 | Sensor-bus fault |

## 4 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-NOD-013 | SH009 shall report temperature, humidity, pressure, illuminance and sound level as TELEMETRY (no TVOC value in the frame, DEC-58) and map freeze, heat, leak, IAQ, transmitter contact, tamper and sensor-bus fault to endpoint bits 0–7. | Atmo behaviour. | SYS-010 |
| CMP-ATM-001 | SH009 shall be a round Ø75 mm 2-layer board with the base zone at the bottom and the climate sensors above a thermal slot. | SH009 page (User: round). | SYS-032 |
| CMP-ATM-002 | SH009 shall fit SHT30 (0x44), HP203B (0x76) and VEML7700 (0x10) on I2C1 PB6/PB7. | Confirmed sensor set (User). | SUB-NOD-013 |
| CMP-ATM-003 | SH009 shall carry dual footprints for ZMOD4410 (0x32) and AGS10 (0x1A); exactly one shall be fitted: ZMOD4410 for the first 20 builds from stock, AGS10 afterwards. | Discontinued part (User). | SUB-NOD-013 |
| CMP-ATM-004 | SH009 firmware shall detect the fitted VOC sensor by I2C address at start and report the part in IDENTIFY and telemetry status. | Two build variants, one image. | CMP-ATM-003 |
| CMP-ATM-005 | SH009 shall run I2C1 at 15 kHz or less when AGS10 is fitted and may run 100 kHz with ZMOD4410. | AGS10 datasheet limit (Doc). | CMP-ATM-003 |
| CMP-ATM-006 | SH009 shall carry an LM75 footprint, not fitted by default. | Optional board-temperature reference (User). | CMP-ATM-002 |
| CMP-ATM-007 | SH009 shall have no 4–20 mA input, no CO2 sensor and no gas cell in rev 1. | Removed or rejected on cost (User, Nov 2026). | SYS-010 |
| CMP-ATM-008 | SH009 shall read a two-wire leak probe on PA2 and a dry transmitter contact on PA4. | SH009 page. | SUB-NOD-013 |
| CMP-ATM-009 | SH009 shall keep the SHT30 at least 40 mm from the buck and away from the VOC heater. | Self-heating error. | CMP-ATM-001 |
| CMP-ATM-010 | SH009 sensor cost shall not exceed USD 5.16 for the ongoing AGS10 build at LCSC low-volume prices. | Price target (User). | BR-009 |
| CMP-ATM-011 | SH009 shall report temperature in 0.1 °C, RH in 0.1 %RH, pressure in Pa, illuminance in lux and sound level in 0.1 dB SPL (MP34DT05-A), with the common STATUS byte (D0), FAULT byte (D1), EV_SEQ and a zone byte first, in a 20-octet telemetry data area; no CO2, TVOC or 4–20 mA field. | Telemetry fields (Doc); 20-octet layout DEC-58 and common header DEC-59 (User, 10 and 15 December 2026). | SUB-NOD-013 |
| CMP-ATM-012 | SH009 shall sample climate values at least every 10 s and send telemetry at a configurable interval (default 60 s) or on a threshold crossing. | Bus load vs freshness. | SUB-NOD-013 |


## 5 Telemetry data area (DEC-58)

Decided – User, 10 and 15 December 2026 (B. van Breda, voice call; DEC-58, DEC-59). SH009 has **no 4–20 mA channel**. The GET_TELEMETRY reply carries a fixed **20-octet data area** (the COMBUS data limit, SEN-PRO-001 §4.1). TVOC, layout_ver and board_temp are removed; this replaces the 19-octet layout v1 (OI-ATM-06). Multi-octet fields are little-endian; reserved and spare octets are sent as 0 and ignored by receivers. The mock firmware (`sentinel-mock-fw`, `src/product/prod_sh009.c`) implements this layout.

| Data offset | Field | Type | Unit | Source |
|---|---|---|---|---|
| D0 | STATUS | u8 | bits | Common STATUS byte (SEN-PRO-001 §5.6) |
| D1 | FAULT | u8 | bits | Common FAULT byte (SEN-PRO-001 §5.6) |
| D2 | EV_SEQ | u8 | count | Newest event seq (Decided, DEC-63, 18 December 2026) |
| D3 | zone | u8 | bits | Endpoint bits (§3) |
| D4–5 | temp | i16 | 0.1 °C | SHT30 |
| D6–7 | rh | u16 | 0.1 %RH | SHT30 |
| D8–10 | pressure | u24 | Pa | HP203B |
| D11–13 | lux | u24 | lux | VEML7700 |
| D14–15 | sound | u16 | 0.1 dB SPL | MP34DT05-A microphone |
| D16–19 | reserved | 4 × u8 | sent as 0 | Future expansion (possible Atmo Pro with additional sensors) |


Total: **20 octets**, 16 used, 4 reserved for future expansion, no spare. Rearranged on 15 December 2026 (DEC-59): STATUS at D0 and FAULT at D1 on every node, then EV_SEQ (Proposed) and the zone byte, then the measurements.

## 6 Sensor scheduling (Proposed)

```mermaid
sequenceDiagram
  participant T as Node timer
  participant S as SHT30
  participant H as HP203B
  participant V as VOC (ZMOD/AGS10)
  participant L as VEML7700
  T->>S: measure every 10 s
  T->>H: measure every 10 s
  T->>L: measure every 10 s
  T->>V: per part timing (AGS10 ≥ 2 s read interval [verify], ZMOD4410 per its library mode)
  Note over T: compare to thresholds (from controller)<br/>set endpoint bits, TELEM_READY on interval or crossing
```

I2C clock: ≤ 15 kHz when AGS10 is fitted, 100 kHz with ZMOD4410 (Doc). Threshold hysteresis Proposed: 1 °C for freeze/heat, one IAQ step.

## 7 Cost (User prices, LCSC low volume)

| Build | Parts | Sensor cost USD |
|---|---|---|
| First 20 | SHT30 + HP203B + VEML7700 + ZMOD4410 (stock) | 3.53 + stock |
| Ongoing | SHT30 + HP203B + AGS10 + VEML7700 | 5.16 |

## 8 Open items

OI-ATM-01 AGS10 3.0 V supply (superseded: AGS10 dropped for now); OI-ATM-02 ZMOD4410 rails; OI-ATM-03 pull-ups; OI-ATM-04 ZMOD INT; OI-ATM-05 default thresholds (decided: set from SH001 via configuration, DEC-40); OI-ATM-06 sound-level field in telemetry layout v1 (decided 10 December 2026).
