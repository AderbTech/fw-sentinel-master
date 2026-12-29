# SEN-FW-004 – WL Radio Firmware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-FW-004**

| Field | Value |
|---|---|
| Document number | SEN-FW-004 |
| Title | WL Radio Firmware Specification |
| Parent documents | [SEN-FW-001](SEN-FW-001_Firmware_Baseline_Specification.md) |
| Revision | 0.1 DRAFT |
| Date | 18 November 2026 |
| Owner (role) | Firmware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | Sentinel WL radio firmware (reference, post-MVP) |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Placeholder specification for the Sentinel WL radio firmware (SH006 wireless contact and a WL33 coordinator on SH001/SH004). **Not in the MVP.** The WL design is already specified in the Sentinel WL sources copied into `00_Source/Sentinel_WL/`; this document records how it plugs into the Sentinel controller so nothing in the MVP blocks it.

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SYS-028 | The system shall reserve an interface for the Sentinel WL 869 MHz coordinator radio without changing the alarm application. | Future wireless sensors. | BR-017 |
| SUB-CTL-014 | The controller shall reserve a SPI host port and the WL_IRQ / WL_RST / WL_READY lines for the Sentinel WL coordinator radio. | Future WL. | SYS-028 |
| IF-WL-001 | The WL coordinator radio shall attach over SPI with WL_IRQ, WL_RST and WL_READY using the WL host protocol of the Sentinel WL System Spec §29. | Future wireless. | SYS-028 |
| CMP-PNL-012 | SH001 shall provide a header for a future WL33 coordinator radio module (SPI, WL_IRQ, WL_RST, WL_READY, 3.3 V, GND). | Future WL. | SUB-CTL-014 |


## 3 Integration

```mermaid
flowchart LR
  APP["Alarm core"] --> DM["Device model<br/>(transport-independent)"]
  DM --> CM["COMBUS master"]
  DM --> WLM["WL network manager (later)"]
  WLM -->|"WL host API (SPI)<br/>IO35–IO40"| WL33["STM32WL33 coordinator"]
  WL33 -->|"869.65–869.70 MHz"| SH006["SH006 contact"]
```

- The device model treats a WL device like a COMBUS device: product id, capabilities, endpoints, telemetry (Sentinel Security Profile §23 of the WL System Spec maps onto endpoints).
- The S31 owns the WL registry, routing and commissioning (WL System Spec §8.1, Doc).
- Coordinator pins on the S31: WL_SCK IO35, WL_MOSI IO36, WL_MISO IO37, WL_CS IO38, WL_IRQ IO39, WL_RST IO40; WL_READY, WL_SCL, WL_SDA TBD (Doc).
- RF baseline and regulatory gate: WL System Spec §11–12 (Doc).

## 4 Sources

`00_Source/Sentinel_WL/Sentinel_WL_System_Spec_v0.2_Implementation_Baseline.md`, `Sentinel_Radio_Platform_Spec_v2.0.md`, `Sentinel_WL_Protocol_Spec_v0.1.md`, `Sentinel_WL_Radio_Hardware_Spec_STM32WL33_Rev0.1.md`.
