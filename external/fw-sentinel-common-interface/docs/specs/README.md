# Sentinel reference specifications (snapshot)

This directory is a **read-only snapshot** of the Rev 0.9 DRAFT Sentinel
document set, taken **29 December 2026**. The files are unmodified copies of the
engineering specifications used to design `fw-sentinel-common-interface`.

They are **not** the normative API for this library. Where code and a draft
spec disagree, prefer:

1. The public headers under `include/sentinel/`
2. The library docs in [`../`](../README.md)
3. These specs as background

## BOM note (SH009 / Atmo)

**SEN-HW-009** and the SH009 hardware page still name older sensors (for
example SHT30, HP203B, MP34DT05-A). The **actual HW-SH009 KiCad BOM** used by
this repository’s driver set is:

| Part | Role |
|---|---|
| AHT20 | Temperature & humidity |
| ENS160-BGLM | IAQ / AQI / TVOC / eCO2 |
| SPL07-003 | Barometric pressure |
| VEML7700-TR | Ambient light |
| ICS-43434 | I2S MEMS microphone → 0.1 dB SPL |
| ST7735 | SPI TFT status display |

Driver code and Zephyr bindings follow the KiCad BOM where the draft HW-009
document still lists the older parts.

## Contents

### `06_Design/`

| File | Title |
|---|---|
| [SEN-CTL-001_Main_Controller_Hardware_Specification.md](06_Design/SEN-CTL-001_Main_Controller_Hardware_Specification.md) | Main controller hardware |
| [SEN-HW-008_SH008_Expander_Hardware_Specification.md](06_Design/SEN-HW-008_SH008_Expander_Hardware_Specification.md) | SH008 expander |
| [SEN-HW-009_SH009_Atmo_Hardware_Specification.md](06_Design/SEN-HW-009_SH009_Atmo_Hardware_Specification.md) | SH009 Atmo |
| [SEN-NOD-001_COMBUS_Node_Base_Specification.md](06_Design/SEN-NOD-001_COMBUS_Node_Base_Specification.md) | COMBUS node base |
| [SEN-PCH-001_Product_Chain_and_Hardware_Portfolio.md](06_Design/SEN-PCH-001_Product_Chain_and_Hardware_Portfolio.md) | Product chain & portfolio |
| [hardware/README.md](06_Design/hardware/README.md) | Hardware pages index |
| [hardware/PCB-FORM-FACTOR.md](06_Design/hardware/PCB-FORM-FACTOR.md) | PCB form factor |
| [hardware/STM32U375-PIN-MAP.md](06_Design/hardware/STM32U375-PIN-MAP.md) | STM32U375 pin map |
| [hardware/SH001-panel.md](06_Design/hardware/SH001-panel.md) | SH001 panel |
| [hardware/SH002-keypad.md](06_Design/hardware/SH002-keypad.md) | SH002 keypad |
| [hardware/SH003-display.md](06_Design/hardware/SH003-display.md) | SH003 display |
| [hardware/SH004-control-center.md](06_Design/hardware/SH004-control-center.md) | SH004 control center |
| [hardware/SH005.md](06_Design/hardware/SH005.md) | SH005 reference panel |
| [hardware/SH006-contact.md](06_Design/hardware/SH006-contact.md) | SH006 wireless contact |
| [hardware/SH007-glass.md](06_Design/hardware/SH007-glass.md) | SH007 glass |
| [hardware/SH008-expander.md](06_Design/hardware/SH008-expander.md) | SH008 expander |
| [hardware/SH009-atmo.md](06_Design/hardware/SH009-atmo.md) | SH009 Atmo |
| [hardware/SH010-eye-dual.md](06_Design/hardware/SH010-eye-dual.md) | SH010 Eye Dual |
| [hardware/SH011-vector.md](06_Design/hardware/SH011-vector.md) | SH011 Vector |
| [hardware/SH012-eye-pro.md](06_Design/hardware/SH012-eye-pro.md) | SH012 Eye Pro |
| [hardware/SH013-flood.md](06_Design/hardware/SH013-flood.md) | SH013 Flood |
| [hardware/SH013.md](06_Design/hardware/SH013.md) | SH013 (alternate page) |
| [hardware/SH014-contact-plus.md](06_Design/hardware/SH014-contact-plus.md) | SH014 Contact Plus |

### `09_Firmware/`

| File | Title |
|---|---|
| [SEN-FW-001_Firmware_Baseline_Specification.md](09_Firmware/SEN-FW-001_Firmware_Baseline_Specification.md) | Firmware baseline |
| [SEN-FW-002_Controller_Firmware_Specification.md](09_Firmware/SEN-FW-002_Controller_Firmware_Specification.md) | Controller firmware |
| [SEN-FW-003_COMBUS_Node_Firmware_Specification.md](09_Firmware/SEN-FW-003_COMBUS_Node_Firmware_Specification.md) | COMBUS node firmware |
| [SEN-FW-004_WL_Radio_Firmware_Specification.md](09_Firmware/SEN-FW-004_WL_Radio_Firmware_Specification.md) | WL radio firmware |

### `10_Interfaces/`

| File | Title |
|---|---|
| [SEN-PRO-001_COMBUS_Protocol_Specification.md](10_Interfaces/SEN-PRO-001_COMBUS_Protocol_Specification.md) | COMBUS wire protocol (Rev 0.9) |
| [SEN-PRO-002_CLI_Command_Reference.md](10_Interfaces/SEN-PRO-002_CLI_Command_Reference.md) | CLI command reference |
| [SEN-PRO-003_REST_and_WebSocket_API_Specification.md](10_Interfaces/SEN-PRO-003_REST_and_WebSocket_API_Specification.md) | REST / WebSocket API |
| [SEN-PRO-004_Workbench_to_Controller_Protocol.md](10_Interfaces/SEN-PRO-004_Workbench_to_Controller_Protocol.md) | Workbench ↔ controller |
| [SEN-PRO-005_End_to_End_Data_Path_Specification.md](10_Interfaces/SEN-PRO-005_End_to_End_Data_Path_Specification.md) | End-to-end data path |

Do not edit these snapshot files in place. Update the source document set and
refresh this snapshot when a new revision is published.

Relative links *inside* the snapshot Markdown that point at other document-set
folders (`00_Baseline/`, `07_Platform/`, `Hardware/`, …) are expected to be
unresolved in this repository — those trees are not vendored here.
