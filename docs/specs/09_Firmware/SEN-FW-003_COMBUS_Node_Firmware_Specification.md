# SEN-FW-003 – COMBUS Node Firmware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-FW-003**

| Field | Value |
|---|---|
| Document number | SEN-FW-003 |
| Title | COMBUS Node Firmware Specification |
| Parent documents | [SEN-FW-001](SEN-FW-001_Firmware_Baseline_Specification.md), [SEN-NOD-001](../06_Design/SEN-NOD-001_COMBUS_Node_Base_Specification.md) |
| Revision | 0.5 DRAFT |
| Date | 10 December 2026 |
| Owner (role) | Firmware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | FW-003-SENTINEL-NODE on STM32U375 |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Runtime Zephyr throughout (DEC-25); no dev kit (DEC-38); signed images (DEC-28); USB-IF vendor ID (DEC-43). | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | Bootloader: images arrive over COMBUS (DEC-45); unified bootloader and chip-blind device requirements open (NMCU-4 to NMCU-6). | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | Bootloader: MCUboot size measured 43–50 KB, 64 KB budget; slot sizes depend on the flash choice. | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose and scope

Specifies FW-003-SENTINEL-NODE, the one firmware family for every COMBUS node on the STM32U375 base, with the SH008 and SH009 product handlers for the MVP. Pins and clocks come from the base freeze `FW-003-SENTINEL-NODE.ioc` (Doc). Parent: [SEN-FW-001](SEN-FW-001_Firmware_Baseline_Specification.md).

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-NOD-002 | Every node shall run one firmware image family (FW-003-SENTINEL-NODE) selected by product id at build or by strap. | One firmware per class. | SYS-038 |
| SUB-NOD-004 | Every node shall answer a POLL in its slot with up to 8 endpoint bits, tamper, fault and event-pending flags. | COMBUS endpoint model. | SYS-002, SYS-006 |
| SUB-NOD-007 | Every node shall keep detecting locally and latch endpoint changes when the bus is silent, and report the latched changes when polling resumes. | No lost events. | SYS-006, SYS-008 |
| SUB-NOD-009 | Every node shall accept signed firmware over COMBUS and over its USB DFU service port. | Field update. | SYS-018, SYS-017 |
| SUB-NOD-010 | Every node shall provide a USB CDC service console with identity, diagnostics and production-test commands. | Bench and production test without a controller. | SYS-035 |
| SUB-NOD-014 | A node shall enter a safe state (outputs off, report fault) if its configuration CRC fails, and wait for configuration from the controller. | Fail safe. | SYS-025 |
| CMP-ATM-004 | SH009 firmware shall detect the fitted VOC sensor by I2C address at start and report the part in IDENTIFY and telemetry status. | Two build variants, one image. | CMP-ATM-003 |
| CMP-ATM-005 | SH009 shall run I2C1 at 15 kHz or less when AGS10 is fitted and may run 100 kHz with ZMOD4410. | AGS10 datasheet limit (Doc). | CMP-ATM-003 |
| CMP-NFW-001 | FW-003-SENTINEL-NODE shall be based on the CubeMX project FW-003-SENTINEL-NODE.ioc (SYSCLK 96 MHz MSIS, LPUART1 on HSI, USB on HSI48, RTC on LSE). | Base freeze (Doc). | SUB-NOD-002 |
| CMP-NFW-002 | Node firmware shall keep LPUART1 receiving in Stop mode and wake on address match or start bit. | Low node current. | SUB-NOD-004 |
| CMP-NFW-003 | Node firmware shall have a bootloader with two image slots, ECDSA P-256 signature check and rollback. | Safe updates. | SUB-NOD-009, SUB-SEC-006 |
| CMP-NFW-004 | Node firmware shall implement the product layer as a table of endpoint handlers selected by product id, so SH007–SH014 share one core. | Family reuse. | SUB-NOD-002 |
| CMP-NFW-005 | Node firmware shall run the IWDG and record the reset cause. | Recovery. | SUB-NOD-011 |
| CMP-NFW-006 | Node firmware shall fit a 224 KB image slot with 20 % margin, with a bootloader of 32 KB or less, on the 512 KB flash of the STM32U375CE [verify]. | Memory budget. | CMP-NFW-003 |


## 3 Structure

```mermaid
flowchart TB
  subgraph APP["Product layer"]
    P8["prod_sh008: 8 zones"]
    P9["prod_sh009: Atmo"]
    PX["prod_sh0xx (later)"]
  end
  subgraph CORE["Node core"]
    EP["endpoint model: 8 bits, flags, event queue"]
    CS["combus_slave: LPUART1 + DE, address match, frames"]
    CF["config: product block + CRC"]
    DG["diag: counters, VCOM, resets"]
    UP["update: FW_* handler → bootloader slots"]
    UI["ui: LEDs, USER, TAMPER"]
    CON["usb console (CDC) + DFU"]
  end
  HAL["STM32Cube HAL/LL (from IOC)"]
  APP --> EP
  EP --> CS
  CORE --> HAL
```

**Runtime (DEC-25, decided 10 December 2026, B. van Breda; closes OI-FW-01 and OI-SAS-03).** Node firmware uses Zephyr throughout as the OS, including its threads and message queues. Where a Zephyr driver does not exist or would add complexity, a bare-metal or STM32 HAL driver is used, called from Zephyr. The first example is the MP34DT05-A microphone driver, written directly against the STM32 HAL (ADF/MDF audio filter) (DEC-37). ThreadX and a pure bare-metal Cube build are rejected.

**Bring-up (DEC-38, decided 10 December 2026).** No dev kit: bring-up goes straight onto Brendan's own SH009 board with custom Zephyr board files. `sentinel_node_u375` is the main target and must be matched to the SH009 schematic pin map; `nucleo_u385rg_q` is only an optional compile check.

**Bootloader and signing (DEC-28, decided 10 December 2026).** STM32 firmware images are signed and the bootloader checks them. Brendan stated that the ESP32 controller can update STM32 nodes over Modbus. *Note, not resolved:* SEN-PRO-001 defines the FW_* update commands on COMBUS; how the Modbus path relates to them is left open.

**USB IDs (DEC-43, decided 10 December 2026).** The USB IDs come from a real vendor ID obtained from USB-IF; pid.codes and bridge-chip IDs are rejected. The placeholders stay in the mock firmware only until the VID is issued (action OI-FW-04).

Product handlers implement: `init()`, `sample()`, `endpoints()`, `telemetry(buf)`, `apply_config(block)`, `diag(buf)`, `selftest()`. The product id selects the handler (CMP-NFW-004).

## 4 Main loop and power (Proposed)

```mermaid
stateDiagram-v2
  [*] --> Init
  Init --> Run: config valid
  Init --> SafeWait: config CRC bad (report CFG_REQ)
  SafeWait --> Run: config received
  Run --> Stop2: idle, no pending work
  Stop2 --> Run: LPUART RX / ALERT / TAMPER / USER / RTC tick
  Run --> Update: FW_BEGIN
  Update --> Run: FW_END fail / abort
  Update --> Reboot: FW_ACTIVATE
```

LPUART1 runs from HSI so reception continues in Stop (Doc). The node replies only in its own slot; CB_DE is driven only for the reply (Doc).

## 5 SH008 handler

ADC1 scan of PA1–PA7, PB0 every 50 ms; 4-sample average; thresholds and debounce from the controller config; endpoint bit = ALARM; supervision state (SHORT/OPEN) per zone in the event queue and diag. zone_mask 0xFF; product id 8.

## 6 SH009 handler

- I2C1 on PB6/PB7. At start probe 0x32 (ZMOD4410) then 0x1A (AGS10); record the part; set I2C clock ≤ 15 kHz for AGS10, 100 kHz for ZMOD4410 (Doc).
- Read SHT30, HP203B, VEML7700 every 10 s; VOC per part timing; LM75 if present.
- Compare with thresholds from the controller (freeze, heat, IAQ) with hysteresis; leak on PA2, contact on PA4; tamper; sensor-bus fault if a fitted device stops answering.
- Set TELEM_READY on interval or threshold crossing. Telemetry layout v1 in [SEN-HW-009](../06_Design/SEN-HW-009_SH009_Atmo_Hardware_Specification.md).
- ZMOD4410 needs Renesas' algorithm library for IAQ values [verify licence and a Cortex-M33 build]; AGS10 gives TVOC directly.

## 7 USB console (bench and production)

Commands (Proposed): `id`, `diag`, `addr`, `selftest`, `leds`, `zones` (SH008), `sensors` (SH009), `cfg`, `dfu`. Same JSON option as the controller CLI for scripting. This is how rev 1 boards are tested without a controller (CMP-DEV-003).

## 8 Bootloader (Proposed, OI-FW-03)

MCUboot (measured 43–50 KB, so a 64 KB bootloader budget; OI-FW-03, OI-NOD-08). Two slots (224 KB each on the old 512 KB layout, about 450 KB each on a 1 MB part, not decided); header with product id, version, hash and ECDSA P-256 signature; verify before activation; new image confirmed after N good POLL cycles, else roll back. DFU over USB writes the inactive slot through the same check. Images arrive over COMBUS from the SH001 campaign (DEC-45). Open, not decided: one unified bootloader layout needs the same flash size on every chip, with RAM allowed to differ, and the end device must not need to know the chip variant (NMCU-4 to NMCU-6, SEN-NOD-001 §8, OI-NOD-08).
