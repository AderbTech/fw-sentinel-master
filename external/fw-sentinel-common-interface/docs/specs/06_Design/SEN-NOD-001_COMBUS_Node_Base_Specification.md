# SEN-NOD-001 – COMBUS Node Base Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-NOD-001**

| Field | Value |
|---|---|
| Document number | SEN-NOD-001 |
| Title | COMBUS Node Base Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md), [SEN-PCH-001](SEN-PCH-001_Product_Chain_and_Hardware_Portfolio.md) |
| Child documents | [SEN-HW-008](SEN-HW-008_SH008_Expander_Hardware_Specification.md), [SEN-HW-009](SEN-HW-009_SH009_Atmo_Hardware_Specification.md), [SEN-FW-003](../09_Firmware/SEN-FW-003_COMBUS_Node_Firmware_Specification.md) |
| Revision | 0.5 DRAFT |
| Date | 10 December 2026 |
| Owner (role) | Hardware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | STM32U375 base block shared by SH007–SH014 |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Addressing: resistor ladder + DIP switches (DEC-09). No dev kit (DEC-38). VCOM 12 V / PMIC 32 V (DEC-29). SPI flash node requirement (DEC-41). | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | Section 5 rewritten: 5-bit DIP switch, type base + value (DEC-44), read method open (OI-NOD-07). New section 8: single node MCU requirement set NMCU-1 to NMCU-6 (open) and non-binding U375 assessment (OI-NOD-08). | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | Section 8 rewritten: STM32U375 is the single node MCU (DEC-52), flash size open with 1 MB recommended, 64 KB bootloader budget, SH006 and SH003–SH005 flagged. | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Specifies the STM32U375 base block shared by every COMBUS node (SH007–SH014) and the bring-up approach when no U375 dev boards are on hand. Pin facts are from [STM32U375-PIN-MAP.md](hardware/STM32U375-PIN-MAP.md) (base freeze from `FW-003-SENTINEL-NODE.ioc`, 2026-10-14) and layout rules from [PCB-FORM-FACTOR.md](hardware/PCB-FORM-FACTOR.md).

## 2 Base block

```mermaid
flowchart LR
  VCOM["VCOM"] --> BK["3.3 V buck"] --> MCU["STM32U375CEUxQ<br/>UFQFPN48 SMPS"]
  MCU --- SMPS["SMPS L: VLXSMPS→VDD11"]
  MCU --- LSE["32.768 kHz LSE<br/>PC14/PC15"]
  MCU -- "PA9 CB_TX / PA10 CB_RX / PB1 CB_DE<br/>LPUART1" --> PHY["SP3485-class PHY<br/>TVS, bias, term option"]
  PHY --- T["COMBUS terminal<br/>P N GND VCOM"]
  ADDR["5-bit DIP switch (DEC-44)<br/>read method OI-NOD-07"] --> MCU
  MCU --- SWD["SWD PA13/PA14 + NRST"]
  MCU --- USB["USB FS PA11/PA12<br/>CDC + DFU"]
  MCU --- IO["ALERT PB15 · USER PB8 · TAMPER PC13<br/>LED_STAT PA8 · LED_SYS PH0 · LED_ALARM PH1"]
```

## 3 Base nets (Doc)

| Net | Pin | Use |
|---|---|---|
| ALERT | PB15 | Sensor interrupt, PWR_WKUP7 |
| USER | PB8 | User button, PWR_WKUP5 |
| TAMPER | PC13 | Case tamper, cover + wall in series, open = tamper, PWR_WKUP2 |
| CB_TX / CB_RX / CB_DE | PA9 / PA10 / PB1 | LPUART1, DE = RS-485 hardware flow control |
| ADC_ADDR | PA0 | Node address, ADC1_IN3 (Doc). Superseded by the 5-bit DIP switch (DEC-44); read method open, OI-NOD-07 |
| ADC_Z1 | PA1 | Zone 1 on SH008; free elsewhere |
| LED_STAT / LED_SYS / LED_ALARM | PA8 (TIM1_CH1) / PH0 / PH1 | LEDs |
| USB_DP / USB_DM | PA12 / PA11 | Service port (USBX CDC ACM + DFU) |
| SWDIO / SWCLK | PA13 / PA14 | Debug |
| LSE | PC14 / PC15 | RTC |

Clock (Doc): SYSCLK 96 MHz from MSIS, no HSE; LPUART1 from HSI; USB from HSI48; RTC from LSE. Enabled: IWDG, RTC, GPDMA1 ch 0–3, TIM1, TIM6, TIM7.

## 4 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-NOD-001 | Every COMBUS node shall use the STM32U375CEUxQ base block and keep the base nets of the pin map unchanged. | Shared node base. | SYS-032, SYS-038 |
| SUB-NOD-002 | Every node shall run one firmware image family (FW-003-SENTINEL-NODE) selected by product id at build or by strap. | One firmware per class. | SYS-038 |
| SUB-NOD-003 | Every node shall read its COMBUS address, type base plus the value of its 5-bit DIP switch, at start and on request; how the switch is read is open (OI-NOD-07). | Installer sets address (DEC-44, replaces the resistor network). | SYS-002, SYS-022 |
| SUB-NOD-004 | Every node shall answer a POLL in its slot with up to 8 endpoint bits, tamper, fault and event-pending flags. | COMBUS endpoint model. | SYS-002, SYS-006 |
| SUB-NOD-005 | Every node shall report product id, capability flags, zone_mask, firmware version, hardware revision and 96-bit unique id on IDENTIFY. | Enrolment and family support. | SYS-022, SYS-038 |
| SUB-NOD-006 | Every node shall report its case tamper (cover + wall in series on TAMPER) in every POLL reply. | Tamper always reported. | SYS-007 |
| SUB-NOD-007 | Every node shall keep detecting locally and latch endpoint changes when the bus is silent, and report the latched changes when polling resumes. | No lost events. | SYS-006, SYS-008 |
| SUB-NOD-008 | Every node shall indicate link, fault and alarm on LED_STAT, LED_SYS and LED_ALARM, with LEDs off in service unless enabled. | Local indication. | SYS-033 |
| SUB-NOD-009 | Every node shall accept signed firmware over COMBUS and over its USB DFU service port. | Field update. | SYS-018, SYS-017 |
| SUB-NOD-010 | Every node shall provide a USB CDC service console with identity, diagnostics and production-test commands. | Bench and production test without a controller. | SYS-035 |
| SUB-NOD-011 | Every node shall report bus error counters, resets and VCOM supply voltage in its diagnostics. | Fault-finding. | SYS-039 |
| SUB-NOD-012 | SH008 shall classify its 8 zones locally using the SH001 front-end thresholds and report alarm and supervision per zone. | Expander behaviour. | SYS-001 |
| SUB-NOD-013 | SH009 shall report temperature, humidity, pressure, illuminance and sound level as TELEMETRY (no TVOC value in the frame, DEC-58) and map freeze, heat, leak, IAQ, transmitter contact, tamper and sensor-bus fault to endpoint bits 0–7. | Atmo behaviour. | SYS-010 |
| SUB-NOD-014 | A node shall enter a safe state (outputs off, report fault) if its configuration CRC fails, and wait for configuration from the controller. | Fail safe. | SYS-025 |
| IF-USB-001 | The node USB service port shall enumerate as CDC ACM for the console and DFU for firmware, per the U375 IOC. | Node service. | SUB-NOD-010, SUB-NOD-009 |
| CMP-NBS-001 | The node base block shall contain the STM32U375CEUxQ, SMPS, 32.768 kHz LSE, SP3485-class PHY, VCOM-to-3.3 V buck, ADC_ADDR, SWD, USB with ESD, and BOOT0 pull-down. | Base block (Doc). | SUB-NOD-001 |
| CMP-NBS-002 | The base block schematic shall be one hierarchical sheet reused unchanged; each board re-routes the layout in a base zone of about 25 × 25 mm. | Reusable schematic over layout (User). | SYS-032 |
| CMP-NBS-003 | The base block buck shall accept VCOM at 12 V nominal and be rated to 32 V so that 24 V buses can be supported later, and supply the node at worst-case load. | VCOM 12 V nominal now (DEC-29, decided 10 December 2026). | SUB-PWR-005 |
| CMP-NBS-004 | Every node PCB shall expose SWD pads (SWDIO, SWCLK, NRST, 3.3 V, GND) for first programming. | Bring-up without dev boards. | SYS-035, BR-016 |
| CMP-NBS-005 | The first node PCBs shall include test points on CB_TX, CB_RX, CB_DE, 3.3 V, VCOM and ADC_ADDR. | Bring-up without dev boards. | BR-016 |


## 5 Addressing (DIP switch)

**Decided (2026-12-10, 8:07, Brendan, DEC-44; updates DEC-09):** each node-type device has a **5-bit DIP (tap) switch**. Its COMBUS address = the device type's base address + the switch value (0–31, up to 32 variants per type). Node and device addresses start at 10; addresses 0–9 are reserved for special functions; each type has its own address block with 5 open addresses between blocks (SEN-PRO-001 §3, §3.1). Not every type needs 5 address bits, but most do. This **replaces the resistor ladder on ADC_ADDR** (DEC-09 earlier the same day) and the code-to-address mapping of OI-NOD-06 (superseded).

Open (OI-NOD-07): how the switch is read. Five GPIOs would use five pins from the spare pool (the sentinel-docs pin map lists 16 spare pins on the UFQFPN48 package, several already claimed by products: PB3/PB4 for the SH007 microphone pair, PA2–PA7 and PB0 for SH008 zones, PB6/PB7 for I2C), so the pin budget needs checking per product; reading it through the one ADC pin (PA0) would keep the old pin. The type base address comes from the product identity in firmware, not from the switch. The firmware reads the address at start and on `device locate`. The address width (16-bit) and the frame are decided (DEC-47, SEN-PRO-001 §3.1, §4); the base-block requirements CMP-NBS-001/005 still name ADC_ADDR and SUB-NOD-003 now says "DIP switch", pending OI-NOD-07.

## 6 Bring-up without U375 dev boards

**No dev kit (DEC-38, decided 10 December 2026, B. van Breda).** Firmware bring-up goes straight onto Brendan's own SH009 board, with custom Zephyr board files as needed. The custom Zephyr board `sentinel_node_u375` is the main target and must be matched to the SH009 schematic pin map. The `nucleo_u385rg_q` build of the mock firmware is kept only as an optional compile check.

**Bus supply (DEC-29, decided 10 December 2026, B. van Breda).** VCOM is 12 V nominal now. The node power-management IC (3.3 V buck) must be rated to 32 V so that 24 V buses can be supported later. Fault window 9–15 V, as in the docs (DEC-49, decided 10 December 2026); the C#/Flutter apps must change from 11–15 V (OI-PWR-03 closed).

**SPI flash (DEC-41, OI-SAS-04, decided 10 December 2026, B. van Breda).** Telemetry survives power loss because each node has SPI flash. SPI flash is a node hardware requirement of the base block.

```mermaid
flowchart LR
  A["Rev 1 PCB assembled"] --> B["Visual + continuity"]
  B --> C["VCOM from bench PSU,<br/>current limit 50 mA"]
  C --> D["3.3 V and SMPS VDD11 check"]
  D --> E["ST-LINK over SWD:<br/>read IDCODE, option bytes"]
  E --> F["Flash blinky (LEDs)"]
  F --> G["USB CDC console"]
  G --> H["LPUART1 loopback<br/>via test points"]
  H --> I["COMBUS against workbench<br/>(controller role)"]
  I --> J["Controller on P4 kit"]
```

Rev 1 provisions (CMP-NBS-004, CMP-NBS-005): SWD pads with NRST; BOOT0 (PH3) pull-down; test points on CB_TX, CB_RX, CB_DE, 3.3 V, VCOM, ADC_ADDR; 0 Ω links to isolate the buck and the PHY; LED on 3.3 V. The workbench can play the controller role on a USB–RS-485 adapter so a node can be tested on its own.

## 7 Layout rules (Proposed, from the form factor standard)

Base zone about 25 × 25 mm on the bus edge; PHY between MCU and terminal; tight SMPS and buck loops; unbroken ground under MCU, crystal and PHY; buck inductor ≥ 10 mm from the LSE and ≥ 15 mm from analog sensors; 2 layers by default.

## 8 Single node MCU (DEC-52: STM32U375; flash size OPEN, OI-NOD-08)

**Decided (B. van Breda, 10 December 2026, DEC-52):** the **STM32U375** is the single node MCU for SH002–SH014. Brendan overruled the recommendation to use the STM32U385 (hardware AES and key store, about 5 % dearer). **Open:** the flash size (§8.3). The requirement set below came from Brendan's earlier steering and is now met or tracked against this choice. FW-004 (the STM32U073 OTA-sizing mock) is a reference only. Source of the figures in §8.2 and §8.3: /workspace/u375-eval/U375_single_chip_assessment.md (10 December 2026) and the ST datasheet DS14861.

### 8.1 Requirement set NMCU

| ID | Statement (from Brendan) | Status |
|---|---|---|
| NMCU-1 | COMBUS devices need OTA firmware updates (delivery path DEC-45). | Requirement; MCUboot with ECDSA P-256 is the plan (OI-FW-03) |
| NMCU-2 | The STM32U073 is likely not used: its security is not good enough and it has too few pins. | Met by DEC-52 for the COMBUS nodes. Conflict left: the sentinel-docs README still puts single-loop sensors on the U073 |
| NMCU-3 | Bulk-order one chip type, about 1 000 units. | Requirement; price and stock to be rechecked before ordering |
| NMCU-4 | One core firmware codebase; a future chip must run the same firmware (Zephyr enables this). | Requirement |
| NMCU-5 | A unified bootloader needs the same flash size on every chip; RAM may differ. | Requirement; depends on the flash-size choice (§8.3) |
| NMCU-6 | The end device must not need to know the exact chip variant. | Requirement; IDENTIFY already reports no chip id |

### 8.2 What the assessment found (informational)

- **Crypto.** The U375 datasheet lists TrustZone, a PKA that can verify ECDSA in hardware, a SHA-256 HASH block with HMAC mode, a TRNG and four RDP levels. The ST OEMiRoT wiki says the U375 has no hardware crypto accelerators, and the assessment records no AES and no hardware unique key; these sources conflict, so use software ECDSA (mbedTLS) as the safe plan. Boot-time verify is estimated at about 0.4–0.5 s per slot check on a U3 (scaled estimate, not measured). Bus-auth keys (OI-PRO-02) would sit in flash under RDP and TrustZone.
- **MCUboot size.** Built for the U385 Nucleo with mbedTLS PSA, ECDSA P-256 and SHA-256: 49 720 B (logging and serial), 46 120 B (lean), 43 408 B (lean, upgrade-only). The 32 KB bootloader budget (CMP-NFW-006) is not achievable: **budget 64 KB**.
- **Image size.** The mock node image is 119 332 B (about 117 KB, sim backend), RAM about 38.5 KB of 256 KB.
- **Risks.** 48-pin grade-6 parts are rated to 85 °C (SH011, SH013 outdoors). TF-M is not supported on these chips. The SH008 expander uses 12 of the 16 spare pins (zones plus its SPI flash); five DIP GPIOs would leave none (OI-NOD-07).
- **Coverage.** Only SH007–SH014 are U375 COMBUS nodes in the docs. **SH006 is an STM32WL33 radio part** and **SH003, SH004 and SH005 are not COMBUS nodes**, so the ruling can only apply to the COMBUS nodes (SH002 keypad, now the U375, and SH007–SH014). Brendan to confirm what it covers. The sentinel-docs README still assigns the U073 to single-loop sensors.

### 8.3 Flash size (OPEN, OI-NOD-08): recommendation

| | STM32U375CEU6Q | STM32U375CGU6Q |
|---|---|---|
| Flash | 512 KB | **1 MB** (recommended) |
| Package and pinout | UFQFPN48, same | UFQFPN48, same |
| Fits the old layout (32 + 2 × 224 + 8 = 488 KB) | Yes, but with a 64 KB bootloader it needs 520 KB: **no**; slots shrink to about 2 × 216 KB | Yes |
| Room per slot over today's 117 KB image | about 1.8× | about 3.8× (suggested layout below) |
| Availability and price (assessment) | 512 KB part reported out of stock at ST | 1 MB parts in stock, about US$4.11 at 1 000 units |

Suggested 1 MB layout (not decided): bootloader 64 KB, running slot 448 KB, update slot 452 KB, settings 60 KB. The earlier "488 KB" is a layout budget (CMP-NFW-006), not the size of the build. CMP-NFW-006 still says "bootloader ≤ 32 KB" until Brendan confirms the 64 KB budget; the SEN-FW-001 memory table notes it. Recommendation only: the document recommends the 1 MB CGU6Q.
