# SEN-PRO-005 – End to End Data Path Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PRO-005**

| Field | Value |
|---|---|
| Document number | SEN-PRO-005 |
| Title | End to End Data Path Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md) |
| Revision | 0.5 DRAFT |
| Date | 10 December 2026 |
| Owner (role) | Systems engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | Detector → node → bus → controller → clients |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Latency: expander priority in service slots (DEC-39, OI-PRO-05); estimated about 495 ms. | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | Latency budget reworked for the ring scheduler (DEC-50, Proposed). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Follows one signal and one telemetry value from the sensor to every place it ends up, with the latency budget, so firmware, web and workbench agree on where data is transformed.

## 2 Path

```mermaid
flowchart LR
  D["Detector relay<br/>(DEOL loop)"] --> FE["SH008 front end<br/>10k / 4k7 / 10k"]
  FE --> ADC["U375 ADC<br/>sample 50 ms"]
  ADC --> CL["Classify + debounce<br/>(node)"]
  CL --> EQ["Endpoint bit + event queue"]
  EQ -->|"POLL → EVENT_PENDING<br/>GET_EVENTS"| CM["COMBUS master"]
  CM --> DM["Device model<br/>(addr, ep → zone)"]
  DM --> AC["Alarm core"]
  AC --> OUT["Siren / PGM"]
  AC --> LOG["Event log (flash)"]
  AC --> EB["Event bus"]
  EB --> WS["WebSocket → web app"]
  EB --> CLI["CLI JSON events → workbench"]
  EB --> ARC["ARC (later)"]
```

Telemetry path: SH009 sensors → I2C read 10 s → threshold check (node) → TELEM_READY → GET_TELEMETRY → device model (history ring) → event bus (`telemetry`) and `/telemetry`. Threshold crossings also produce an event and, if the zone type is environmental, an alarm in the alarm core.

## 3 Where data changes form

| Step | Form | Owner |
|---|---|---|
| Loop | Voltage 0 / 1 / 2 / 3.3 V nominal | Hardware |
| Node | short / normal / alarm / open + endpoint bit | FW-003 |
| Bus | Endpoint bitmap, event records, telemetry layout v1 | PRO-001 |
| Controller | Zone object (id, name, type, state, source addr/ep) | FW-002 |
| Clients | JSON zone/event objects | PRO-002, PRO-003 |

## 4 Latency budget

| Step | Time | Basis |
|---|---|---|
| Detector relay opens | 0 | — |
| Node ADC sample (50 ms period) | ≤ 50 ms | SUB-CTL-003 / CMP-EXP |
| Node debounce (default) | 300 ms | configurable |
| Wait for this node's POLL (one cycle of the ring, Proposed scheduler DEC-50; expanders polled twice per cycle keep the DEC-39 priority) | ≤ 126 ms (8 devices), ≤ 301 ms (24), ≤ 741 ms (64 round-robin); with 256 devices and 64 alarm-class nodes ≤ 1 004 ms (SEN-PRO-001 §6.1) | IF-CB-004 |
| GET_EVENTS in the same slot | ≤ 10 ms | IF-CB-004 |
| Alarm core evaluation | ≤ 50 ms | Proposed |
| Siren output on | ≤ 10 ms | — |
| **Total, COMBUS endpoint** | **≈ 546 ms (8 devices) to ≈ 1 424 ms (256 devices, 64 alarm-class); limit 1 500 (SYS-006). Plain round-robin is over the limit above about 94 devices.** |  |
| Onboard zone: sample + debounce + evaluate + output | ≤ 410 ms (limit 1 000, SYS-005) |  |
| Event to WebSocket / CLI client | ≤ 500 ms more (SYS-036) |  |


The COMBUS case under the earlier fixed 32-slot model used 81 % of its limit with a 300 ms debounce (1 220 ms; about 495 ms with expander priority in evenly spread service slots, DEC-39). That fixed model is superseded pending Brendan's ruling on the scheduler in SEN-PRO-001 §6.1 (DEC-50, Proposed): the wait is one cycle of the ring, and the fixed part of the budget is 420 ms (ADC 50 + debounce 300 + event read 10 + alarm core 50 + siren 10). With 256 devices the budget holds only with the two-class ring (about 70 alarm-class nodes at most).

## 5 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SYS-005 | The system shall raise an alarm and drive the siren output within 1 s of an onboard zone entering alarm while armed (excluding programmed delays). | Prompt local warning. | BR-001 |
| SYS-006 | The system shall raise an alarm within 1.5 s of a COMBUS endpoint entering alarm while armed (excluding programmed delays). | One scheduler cycle plus processing margin (DEC-50; was an 800 ms scan). | BR-001, SYS-002 |
| SYS-036 | The system shall send live state changes (zones, endpoints, alarms, faults, telemetry) to connected clients within 500 ms of the controller recording them. | Live views in web and workbench. | BR-005, BR-007 |
| SUB-CTL-003 | The controller shall sample the 8 onboard zones at least every 50 ms and debounce over a configurable time (default 300 ms). | Zone response inside SYS-005. | SYS-001, SYS-005 |
| IF-CB-004 | The controller shall poll enrolled devices only, alarm-class nodes every cycle and telemetry-only nodes one cycle in 8, with a 25 ms service slot after every 8 polls; service-slot priority: alarm spill-over, then SYNC_TIME and LOCATE, then enrolment and discovery, then firmware blocks last. | Scheduler for up to 256 devices (DEC-50, Proposed, awaiting Brendan; replaces the fixed 32 × 25 ms, 800 ms scan of DEC-05). | SYS-002, SYS-006 |
| IF-CB-007 | The POLL reply shall carry the 8 endpoint bits, flag bits TAMPER, FAULT, EVENT_PENDING, TELEM_READY, CFG_REQ and BOOT, and the node event sequence number. | Endpoint model. | SUB-NOD-004, SUB-NOD-006 |
| IF-CB-009 | Telemetry shall be read with GET_TELEMETRY when TELEM_READY is set, using a per-product field layout identified by product id and layout version. | Telemetry without growing POLL. | SUB-NOD-013 |
