# SEN-CTL-001 – Main Controller Hardware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-CTL-001**

| Field | Value |
|---|---|
| Document number | SEN-CTL-001 |
| Title | Main Controller Hardware Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md), [SEN-PCH-001](SEN-PCH-001_Product_Chain_and_Hardware_Portfolio.md) |
| Child documents | [SEN-FW-002](../09_Firmware/SEN-FW-002_Controller_Firmware_Specification.md) |
| Revision | 0.9 DRAFT |
| Date | 20 December 2026 |
| Owner (role) | Hardware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | SH001 main controller with ESP32-S31 |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | EXPBUS separate port with its own transceiver and connector (DEC-34). | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | SH001 (S31) self-update paths (DEC-46); S31 image signing noted, not decided (OI-FW-06). | B. van Breda | [TBD] |
| 0.9 DRAFT | 20 December 2026 | Rev 0.9 DRAFT preparation: updated SDK table row to state ESP32-S31 is officially supported from ESP-IDF v6.1.1 per Espressif's product security matrix, with dev-kit checks deferred under OI-FW-02 / DEC-140 (DEC-145). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose and scope

Specifies the SH001 main controller hardware with the **ESP32-S31** as the primary MCU (User, Nov 2026). SH001 is the CIE: 8 onboard DEOL zones, siren/PGM, 12 V detector aux, the COMBUS host, and the host of the web app, API and CLI. It is not a COMBUS slave and does not use the STM32U375 pin map (Doc). Layout facts are from [SH001-panel.md](hardware/SH001-panel.md); everything about the S31 is new and Proposed.

> **Conflict to confirm (OI-CTL-01).** The SH001 page names only a "Panel MCU (TBD)", and the earlier SH005 sheet set used STM32 + ESP32-C3. This specification uses the S31 as the single SH001 MCU, with no separate STM32 co-processor.

## 2 Block diagram

```mermaid
flowchart LR
  DC["DC in (SELV) [TBD]"] --> CHG["Charger + battery switch"]
  BAT["12 V SLA battery"] <--> CHG
  CHG --> B12["12 V system bus"]
  B12 --> AUX["+12V aux<br/>resettable fuse"]
  B12 --> VC["VCOM<br/>current limit + sense"]
  B12 --> BK["3.3 V buck"]
  BK --> S31["ESP32-S31 module"]
  ZF["8 × DEOL front end<br/>10k to 3.3 V"] --> ADC["ADC [TBD]"] --> S31
  S31 --> SD["Siren driver<br/>limited, supervised"]
  S31 --> PG["PGM"]
  S31 <--> R4["SP3485-class PHY<br/>TVS, bias, 120 Ω option"] --- CB["COMBUS terminal"]
  VC --- CB
  S31 <--> EP["Ethernet PHY"] --- RJ["RJ45"]
  S31 <--> U["USB-C (Serial/JTAG)"]
  S31 <--> UH["UART header"]
  S31 <--> RTC["RTC backup [TBD]"]
  TP["Tamper"] --> S31
  S31 -. future .- WH["WL33 header"]
```

## 3 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| IF-AUX-001 | The +12V aux rail shall be a separate terminal and protection from VCOM. | Detector heads. | SYS-027 |
| IF-OUT-001 | The siren output shall drive a 12 V siren at up to 1 A with supervision of the siren wiring (DEC-129). | Local warning. | SYS-026 |
| IF-OUT-002 | The PGM output shall be an open-collector or relay output rated at least 100 mA at 12 V (DEC-129). | Automation. | SYS-026 |
| CMP-PNL-001 | SH001 shall use an ESP32-S31 (module form, e.g. ESP32-S31-WROOM-3) as the primary MCU. | Main controller MCU (User, Nov 2026). | SUB-CTL-001 |
| CMP-PNL-002 | SH001 shall carry 8 DEOL zone front ends per IF-ZN-001 on a 16-way 5.0 mm terminal, each zone with its own return. | Onboard zones. | SUB-CTL-003, IF-ZN-001 |
| CMP-PNL-003 | SH001 shall read the zone voltages with an ADC of at least 10 effective bits over 0–3.3 V; the S31 internal ADC may be used if its accuracy is confirmed, else an external ADC [TBD]. | Classification margins. | SUB-CTL-003 |
| CMP-PNL-004 | SH001 shall host COMBUS with an SP3485-class transceiver, TVS, fail-safe bias and switchable 120 Ω termination. | COMBUS host. | SUB-CTL-002, IF-CB-012 |
| CMP-PNL-005 | SH001 shall provide siren, PGM, +12V aux and COMBUS terminals on the bottom edge and power/battery on the top edge of a 200 × 150 mm 2-layer board. | Layout from the SH001 page. | SYS-032 |
| CMP-PNL-006 | SH001 shall provide an Ethernet PHY and RJ45 connector on the S31 EMAC, and keep the S31 module antenna in a board-edge keep-out. | Network on the target. | SUB-CTL-004 |
| CMP-PNL-007 | SH001 shall provide a USB-C service port wired to the S31 USB Serial/JTAG and a 3.3 V UART header for the CLI. | Service port. | SUB-CTL-010 |
| CMP-PNL-008 | SH001 shall have a cabinet tamper input (cover + wall) on a dedicated GPIO. | Controller tamper. | SYS-007 |
| CMP-PNL-009 | SH001 shall carry an RTC with backup (supercap or coin cell) [TBD], unless the S31 RTC with battery backup is shown adequate. | Time keeping. | SUB-CTL-006 |
| CMP-PNL-010 | SH001 shall measure DC input, battery, VCOM and +12V aux voltages and the VCOM current. | Power supervision. | SUB-CTL-009 |
| CMP-PNL-011 | SH001 shall provide status LEDs (power, armed, alarm, fault, bus) and a service button. | Local indication. | SYS-033 |
| CMP-PNL-012 | SH001 shall provide a header for a future WL33 coordinator radio module (SPI, WL_IRQ, WL_RST, WL_READY, 3.3 V, GND). | Future WL. | SUB-CTL-014 |


## 4 Board outline (Doc / Proposed, from SH001 page)

| Item | Value | Status |
|---|---|---|
| Size | 200 × 150 mm, rectangle, landscape | Proposed |
| Layers | 2, solid bottom ground pour under zone ADC and RS-485 | Proposed |
| Holes | Six M3: (4,4), (100,4), (196,4), (4,146), (100,146), (196,146) | Proposed |
| Bottom edge | Zones 1–8 16-way 5.0 mm X 10–90; siren/PGM X 108–130; +12V aux X 135–150; COMBUS X 160–180 | Proposed |
| Top edge | Power / battery | [TBD] |
| New for S31 | Module at the top edge with antenna keep-out off the board edge; Ethernet RJ45 and USB-C on the top edge [Proposed]; check fit (OI-CTL-06) | Proposed |

## 5 S31 function allocation

GPIO numbers are not fixed except the WL coordinator pins already allocated in the WL hardware spec. Fix the rest against the S31 datasheet IO MUX tables at schematic capture.

| Function | Peripheral | S31 GPIO | External parts | Status |
|---|---|---|---|---|
| COMBUS UART TX / RX / DE | UART (RS-485 mode) + GPIO | [TBD] | SP3485-class PHY | Doc (host); pins Proposed |
| Zone 1–8 analog | ADC channels or external ADC (SPI) | [TBD – ADC-capable GPIOs] | 10 kΩ pull-up front ends | OI-CTL-02 |
| Siren drive, siren sense | GPIO + ADC | [TBD] | High-side switch with current limit | Proposed |
| PGM | GPIO | [TBD] | Open-collector / relay | Proposed |
| Cabinet tamper | GPIO (wake-capable) | [TBD] | Cover + wall in series | Doc (tamper); Proposed |
| Ethernet RMII | EMAC | [TBD per module] | PHY (100 Mbit or 1 Gbit [TBD]) | Proposed |
| USB service | USB Serial/JTAG | Fixed USB pins | USB-C | Proposed |
| UART CLI header | UART0 | [TBD] | 3-pin 3.3 V header | Proposed |
| Power sense | ADC | [TBD] | Dividers: DC in, battery, VCOM, +12V; VCOM current shunt | Proposed |
| Status LEDs | GPIO | [TBD] | Power, armed, alarm, fault, bus | Proposed |
| Service button | GPIO | [TBD] | — | Proposed |
| RTC backup | — | — | Supercap / coin cell [TBD] | OI-CTL-05 |
| WL coordinator SPI | SPI | IO35 SCK, IO36 MOSI, IO37 MISO, IO38 CS | Header (future WL33) | Doc (WL hardware spec §12) |
| WL_IRQ / WL_RST / WL_READY | GPIO | IO39 / IO40 / TBD | Header | Doc |


## 6 Zone front end

Each zone copies the shared front end (Doc): 10 kΩ pull-up to 3.3 V, 4.7 kΩ EOL and +10 kΩ alarm at the detector → about 0 V short, 1 V normal, 2 V alarm, 3.3 V open. Proposed additions: series 1 kΩ + 100 nF RC filter, TVS or clamp diodes at the terminal, thresholds 0.5 / 1.5 / 2.65 V (IF-ZN-002). ADC accuracy must keep at least ±0.25 V margin at each threshold over temperature (CMP-PNL-003).

**EXPBUS (DEC-34, decided 10 December 2026, B. van Breda).** EXPBUS is a separate physical port from COMBUS, so devices that are not alarm-related can be connected. On SH001, EXPBUS has its own RS-485 transceiver and its own connector, separate from the COMBUS transceiver and terminal. No bus ID byte is needed in the frame; the bus is identified by the port the frame arrives on.

**SH001 (S31) self-update (DEC-46, decided 10 December 2026, B. van Breda).** The S31 updates itself the same way the nodes are updated: a firmware binary is downloaded, then installed through one of three paths: (1) the device's web portal; (2) the Sentinel Workbench over USB; or (3) by dropping the file onto the S31's own running web server, after which the S31 updates itself. The binary comes from the internet check (the SH001 can look for new firmware automatically) or from the user by email (DEC-45). The SH001 is also the entry point for the node campaign: the user puts a node image onto COMBUS by file transfer through the SH001 or the Workbench, and COMBUS pushes it to every node that needs it (SEN-FW-001 §5). **Note, not decided (OI-FW-06):** the S31 image needs signing too, consistent with DEC-28 and the secure-boot item SUB-SEC-005; how each of the three install paths checks the signature is open.

## 7 Power

| Rail | Source | Protection | Monitored |
|---|---|---|---|
| 12 V system | DC in or battery (diode-OR or ideal diode) | Input fuse | DC in, battery |
| +12V aux | 12 V system | Resettable fuse [rating TBD] | Voltage |
| VCOM | 12 V system | Current limit [TBD] | Voltage and current |
| 3.3 V | Buck from 12 V | — | Brown-out in S31 |

Standby sizing in [SEN-MPB-001](../01_Planning/SEN-MPB-001_Operating_Profile_and_Standby_Energy_Budget.md); bus budget in [SEN-PWR-001](../08_Studies/SEN-PWR-001_COMBUS_Power_and_Cable_Drop_Study.md).

## 8 Development hardware: P4 kit and S31 kit

| Aspect | ESP32-P4 dev kit | ESP32-S31 | Consequence |
|---|---|---|---|
| MCU | ESP32-P4: dual-core RISC-V, no on-chip Wi-Fi/BLE [verify] | ESP32-S31: dual-core RISC-V 320 MHz, Wi-Fi 6, BLE 5.4, 802.15.4 | Network code must not assume Wi-Fi on P4 |
| Network | Ethernet on the kit (EMAC) [verify kit]; Wi-Fi only via a companion chip (ESP-Hosted) if fitted | EMAC + Wi-Fi 6 | Use Ethernet first on both |
| USB | USB Serial/JTAG + USB OTG | USB Serial/JTAG + USB 2.0 HS OTG | CLI on USB Serial/JTAG on both |
| SDK | ESP-IDF (P4 supported) | ESP-IDF v6.1.1+ (ESP32-S31 officially supported from v6.1.1 per Espressif's product security matrix; dev-kit checks deferred under OI-FW-02 / DEC-140, DEC-145) | Pin one IDF version that supports both |
| Security | Secure boot / flash encryption available [verify] | Secure boot, flash encryption, ECDSA, HMAC, key manager (key manager removed from S31 support in IDF v6.1.1) | Production security on S31 only |
| RS-485 | External adapter board on GPIO header | Same, then SH001 PHY | Board layer maps the UART |
| Zones | Zone simulator board on ADC pins or simulated in firmware | Same, then SH001 front ends | Board layer maps ADC |


Path: [SEN-DKS-001](../08_Studies/SEN-DKS-001_Dev_Kit_Strategy_P4_to_S31.md).

## 9 Build checklist

- [ ] S31 module footprint and antenna keep-out; strapping pins per datasheet.
- [ ] 8 zone front ends; ADC choice closed (OI-CTL-02).
- [ ] SP3485-class PHY, TVS, fail-safe bias, termination jumper.
- [ ] VCOM current limit and +12V aux fuse separate (IF-AUX-001).
- [ ] Siren driver with current limit and wire supervision.
- [ ] Ethernet PHY + magnetics + RJ45; USB-C with ESD.
- [ ] Charger and deep-discharge cut-off (SUB-PWR-003).
- [ ] Power sense dividers and shunt.
- [ ] Tamper, LEDs, service button, UART header.
- [ ] WL33 header (no-fit for MVP).
- [ ] Test points for every rail and the bus.
