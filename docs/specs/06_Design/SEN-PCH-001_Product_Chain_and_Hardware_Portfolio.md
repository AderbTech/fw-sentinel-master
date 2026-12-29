# SEN-PCH-001 – Product Chain and Hardware Portfolio

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PCH-001**

| Field | Value |
|---|---|
| Document number | SEN-PCH-001 |
| Title | Product Chain and Hardware Portfolio |
| Parent documents | [SEN-CON-001](../00_Baseline/SEN-CON-001_Product_Concept.md), [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md) |
| Child documents | [SEN-CTL-001](SEN-CTL-001_Main_Controller_Hardware_Specification.md), [SEN-NOD-001](SEN-NOD-001_COMBUS_Node_Base_Specification.md), [SEN-HW-008](SEN-HW-008_SH008_Expander_Hardware_Specification.md), [SEN-HW-009](SEN-HW-009_SH009_Atmo_Hardware_Specification.md) |
| Revision | 0.1 DRAFT |
| Date | 18 November 2026 |
| Owner (role) | Hardware lead |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | Every Sentinel product, its MCU, bus, size and phase |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Every Sentinel hardware product, its MCU, link, size, layer count and phase, with the hardware page that holds its build details. Hardware pages are copied unchanged from `/workspace/sentinel-docs` into [hardware/](hardware/README.md). Sheet: `Product_Chain.csv`.

## 2 Family structure

```mermaid
flowchart TB
  P["SH001 main controller<br/>ESP32-S31"] --- BUS(("COMBUS<br/>RS-485 4-core"))
  BUS --- E["SH008 Expander"]
  BUS --- A["SH009 Atmo"]
  BUS --- K["SH002 Keypad"]
  BUS --- N["SH007, SH010–SH014<br/>smart nodes"]
  BUS -.- PM["SH015 particle (reserved)"]
  P -. WL 869 MHz (later) .- W["SH006 wireless contact"]
  subgraph BASE["Shared STM32U375 base block"]
    E
    A
    N
  end
  Z["Bought detectors on DEOL zones"] --> P
  Z --> E
```

## 3 MCU class rule (Doc)

| Sensor need | MCU | Panel sees it as |
|---|---|---|
| A DEOL loop describes it | None | Zone on SH001 or SH008 |
| Needs an MCU, one loop is enough | STM32U073 | Same zone input (no COMBUS) |
| Several endpoints, telemetry, DSP, fusion | STM32U375 | COMBUS node |

## 4 Portfolio

| Board | Product | Function | MCU | Link | Size mm | Layers | Phase | Page |
|---|---|---|---|---|---|---|---|---|
| SH001 | Main controller | 8 DEOL zones, siren/PGM, 12 V aux, COMBUS host, web/API/CLI | ESP32-S31 (User) | Host | 200 × 150 | 2 | MVP | [SH001-panel.md](hardware/SH001-panel.md) |
| SH002 | Keypad (Halo) | Keys + status display, shows last Atmo sample | STM32U375 (DEC-52) | COMBUS node (DEC-48) | 100 × 150 | 2 | Phase 2 | [SH002-keypad.md](hardware/SH002-keypad.md) |
| SH003 | Display panel | Display glass + driver (HT16C21A note) | Display MCU [TBD] | [TBD] | 100 × 50 | 2 | Phase 3 | [SH003-display.md](hardware/SH003-display.md) |
| SH004 | Control center | Home of WL specs; WL radio host | [TBD] | WL | 150 × 100 | 4 | Phase 3 | [SH004-control-center.md](hardware/SH004-control-center.md) |
| SH005 | Earlier panel set | STM32 + ESP32-C3 sheet set | — | — | 150 × 100 | 4 | Reference only | [SH005.md](hardware/SH005.md) |
| SH006 | Contact (wireless) | Reed + shock + tilt, CR123A / 18650 / LiPo | STM32WL33 | WL 869 MHz | 25 × 125 | 4 | Phase 3 (parked) | [SH006-contact.md](hardware/SH006-contact.md) |
| SH007 | Glass | Acoustic glass-break, PDM mic | STM32U375 | COMBUS | 50 × 50 | 2 | Phase 2 | [SH007-glass.md](hardware/SH007-glass.md) |
| SH008 | Expander | 8 DEOL zones | STM32U375 | COMBUS | 100 × 50 | 2 | MVP | [SH008-expander.md](hardware/SH008-expander.md) |
| SH009 | Atmo | Climate, IAQ, light, leak, transmitter contact | STM32U375 | COMBUS | Ø75 | 2 | MVP | [SH009-atmo.md](hardware/SH009-atmo.md) |
| SH010 | Eye Dual | PIR + microwave, antimask | STM32U375 | COMBUS | 50 × 100 | 2 | Phase 2 | [SH010-eye-dual.md](hardware/SH010-eye-dual.md) |
| SH011 | Vector | Dual beam; TX on battery + solar | STM32U375 | COMBUS (RX) | RX 50 × 100, TX 50 × 100 | 2 / 2 | Phase 2 | [SH011-vector.md](hardware/SH011-vector.md) |
| SH012 | Eye Pro | 24 GHz occupancy, ceiling or wall | STM32U375 | COMBUS | Ø100 | 4 | Phase 2 | [SH012-eye-pro.md](hardware/SH012-eye-pro.md) |
| SH013 | Flood | 5 W lamp + PIR + mmWave, one unit | STM32U375 | COMBUS | Control 100 × 100, LED 50 × 50 | 2 / 1 (Al) | Phase 2 | [SH013-flood.md](hardware/SH013-flood.md) |
| SH014 | Contact Plus | Reed + shock + tilt (wired) | STM32U375 | COMBUS | 25 × 75 | 2 | Phase 2 | [SH014-contact-plus.md](hardware/SH014-contact-plus.md) |
| SH015 | Particle node | PM2.5/PM10 (e.g. SEN5x class), ceiling | [TBD] | COMBUS | [TBD] | [TBD] | Reserved | — |
| — | Workbench | Desktop engineering tool | PC | USB serial / LAN | — | — | MVP | — |
| — | USB–RS-485 adapter | Bought; virtual nodes and sniffer | — | COMBUS | — | — | MVP (tool) | — |


## 5 MVP set

| Qty | Item | Notes |
|---|---|---|
| 1 | SH001 rev 1 (G4); ESP32-P4 kit (G1–G2); ESP32-S31 kit (G3) | Controller path |
| 1 (build 3–5 [Proposed]) | SH008 rev 1 | Spares for bring-up |
| 1 (build 3–5 [Proposed]) | SH009 rev 1 | At least one ZMOD4410 build and one AGS10 build |
| 2 | USB–RS-485 adapters | Workbench |
| 1 | Zone simulator board [Proposed] | 8 switched resistor sets |

## 6 Phase 2 and later

Phase 2 nodes reuse the base block and FW-003; each adds a product zone and a product handler. Keypad (SH002) is a COMBUS node like any other (DEC-48) on the STM32U375 (DEC-52). WL products follow the Sentinel WL specs in `00_Source/Sentinel_WL/`.
