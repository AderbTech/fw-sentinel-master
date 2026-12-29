# SEN-PRO-004 – Workbench to Controller Protocol

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PRO-004**

| Field | Value |
|---|---|
| Document number | SEN-PRO-004 |
| Title | Workbench to Controller Protocol |
| Parent documents | [SEN-WBN-001](../07_Platform/SEN-WBN-001_Workbench_Specification.md), [SEN-PRO-002](SEN-PRO-002_CLI_Command_Reference.md) |
| Revision | 0.3 DRAFT |
| Date | 10 December 2026 |
| Owner (role) | Software engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | How the workbench drives the controller |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Workbench link: binary SEN-PRO-001 via USB–RS-485 and JSON console over USB (DEC-21). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

How the Sentinel Workbench talks to the controller and to the bus. Rule: the workbench uses only public interfaces — the CLI in JSON mode over serial, or the REST/WebSocket API over the network (IF-WBP-001). It never needs a private protocol, so anything the workbench does can be scripted.

**Workbench link (DEC-21, decided 10 December 2026, B. van Breda).** Two paths:
1. **Binary SEN-PRO-001 through a USB–RS-485 adapter:** the Sentinel Workbench acts as bus master and monitor on the bus.
2. **JSON console over USB:** for bench and single-node service work. The mock firmware's existing console is this path.

The USB–RS-485 adapter model is still open (OI-WBN-02).

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-WBN-001 | The workbench shall connect to the controller over the serial CLI in JSON mode, and optionally over REST/WebSocket on the LAN. | Serial first (User). | SYS-014 |
| SUB-WBN-002 | The workbench shall read, edit, validate and write the full controller configuration, and keep versioned copies per site. | Configuration. | SYS-014, SYS-040 |
| SUB-WBN-003 | The workbench shall run a guided commissioning flow: bus scan, device enrolment, zone naming, walk test and sign-off report. | Commissioning. | SYS-014, SYS-022, SYS-034 |
| SUB-WBN-004 | The workbench shall show live zones, endpoints, alarms, faults, telemetry charts and the event log. | Viewing. | SYS-014, SYS-036 |
| SUB-WBN-005 | The workbench shall drive controller simulation mode and also act as virtual COMBUS nodes through a USB–RS-485 adapter. | Simulation without U375 hardware. | SYS-014, SYS-024 |
| SUB-WBN-006 | The workbench shall run scripted test sequences and write a pass/fail report with logs. | Repeatable testing. | SYS-014, SYS-024 |
| SUB-WBN-007 | The workbench shall update controller and node firmware and record versions per serial number. | Service. | SYS-017, SYS-018 |
| SUB-WBN-008 | The workbench shall sniff and decode COMBUS traffic from a USB–RS-485 adapter in listen-only mode. | Bus debugging. | SYS-039 |
| SUB-WBN-009 | The workbench shall back up configuration and event logs and restore them to a replacement controller. | Service. | SYS-040 |
| IF-WBP-001 | The workbench shall drive the controller only through the CLI JSON mode or the public API; there shall be no private workbench protocol on the controller. | One contract to test. | SUB-WBN-001 |
| IF-WBP-002 | The workbench shall check the controller CLI protocol version at connect and refuse writes on a major mismatch. | Compatibility. | SUB-WBN-001 |
| IF-WBP-003 | The workbench virtual-node driver shall implement the node side of COMBUS (IF-CB-002 to IF-CB-010) on a USB–RS-485 adapter. | Simulation on the real bus. | SUB-WBN-005 |


## 3 Links

```mermaid
flowchart LR
  WB["Sentinel Workbench (PC)"]
  WB -->|"USB serial: CLI JSON"| C["Controller (P4 / S31)"]
  WB -->|"HTTPS + WS (optional)"| C
  WB -->|"USB–RS-485 adapter: COMBUS node role"| BUS["COMBUS"]
  C --- BUS
  BUS --- N["SH008 / SH009"]
  WB -->|"USB CDC: node console / DFU"| N
```

| Link | Use | Spec |
|---|---|---|
| Serial CLI JSON | Main link: read everything, configure, live events, firmware upload | [SEN-PRO-002](SEN-PRO-002_CLI_Command_Reference.md) |
| REST/WS | Same, over the network | [SEN-PRO-003](SEN-PRO-003_REST_and_WebSocket_API_Specification.md) |
| Virtual nodes on RS-485 | Simulated SH008/SH009 on the real bus (sim mode M2) | [SEN-PRO-001](SEN-PRO-001_COMBUS_Protocol_Specification.md), [SEN-SIM-001](../07_Platform/SEN-SIM-001_Simulator_Specification.md) |
| Node USB console | Bench test of node PCBs without a controller | [SEN-FW-003](../09_Firmware/SEN-FW-003_COMBUS_Node_Firmware_Specification.md) §7 |

## 4 Connect sequence (serial)

```mermaid
sequenceDiagram
  participant W as Workbench
  participant C as Controller CLI
  W->>C: mode json
  W->>C: #1 version
  C-->>W: {"id":1,"ok":true,"data":{"fw":"0.1.0","cli":"1.0","api":"v1"}}
  Note over W: refuse writes if CLI major differs (IF-WBP-002)
  W->>C: #2 auth login installer (password)
  C-->>W: ok, role installer
  W->>C: #3 help --json
  C-->>W: catalogue (ops, params, roles)
  W->>C: #4 config get
  W->>C: #5 device list
  W->>C: #6 stream on --types zone,endpoint,alarm,fault,device,telemetry,job
  C-->>W: {"evt":"zone",...} (continuous)
```

The workbench builds its forms from the catalogue where it can, so new commands appear without a workbench release (SUB-WBN-002 [Proposed]).

## 5 Configuration write

1. Workbench holds a project file (site, zones, devices, users without codes, network) [format: JSON, schema in [SEN-WBN-001](../07_Platform/SEN-WBN-001_Workbench_Specification.md)].
2. `config get` → diff against the project → show the user.
3. Apply as `config set` lines (or `config import` of a signed export) with `If-Match` revision.
4. Read back and compare; record a commissioning report.

## 6 Error and resync

- Missing reply within 2 s → resend with the same id once, then mark link lost.
- Event `seq` gap → re-read status, zones, devices.
- Controller reboot (USB re-enumerates) → reconnect and repeat §4.
