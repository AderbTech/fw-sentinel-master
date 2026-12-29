# SH007 Glass

**Hardware:** [HW-SH007](../../../Hardware/HW-SH007/README.md)
**Product:** COMBUS acoustic glass-break
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 7
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH007 sensor spec](../../../Hardware/HW-SH007/Documents/SH007_SENSOR_SPEC.md), [SH007 hardware](../../../Hardware/HW-SH007/Documents/SH007_HARDWARE.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

A room microphone that reports pane-break as a zone bit. Complementary to Contact Plus, which detects the same attack on the frame. The panel zone ADC cannot represent a DSP classification, so this is a COMBUS node.

The STM32U375 has one audio digital filter (ADF) with sound-activity detection, and that filter can run in Stop. SAD is the wake gate. The break bit is the classifier result after wake, not the SAD interrupt by itself.

Older notes name an STM32U535 for this product. The node family is now the U375 base in `FW-003-SENTINEL-NODE.ioc`. The U375 ADF is the block those notes were asking for.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Break (DSP detect) |
| 1 | Walk-test knock (installer only) |
| 2 | Cover + wall tamper |
| 3–7 | Reserved |

Capability at identify: `COMBUS_CAP_MIC`.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Pin | Net | Notes |
| --- | --- | --- | --- |
| PDM clock | PB3 | node | `ADF1_CCK0`. Only ADF clock bonded on this package. |
| PDM data | PB4 | node | `ADF1_SDI0`. Only ADF data bonded on this package. |
| Case tamper | PC13 | `TAMPER` | Cover + wall in series. |
| User button | PB8 | `USER` | Walk-test / commissioning. |
| Status | PA8, PH0, PH1 | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Walk-test LED. Off in service. |
| COMBUS | PA9, PA10, PB1 | `CB_TX`, `CB_RX`, `CB_DE` | LPUART1. |

One PDM MEMS (IMP34DT05 / MP23DB01 class). No analog electret on rev 1. Leave PB3 and PB4 for the microphone; do not put I2C or SPI on them on this board.

Supply is `VCOM` into a local 3.3 V buck. No panel EOL fallback. No siren drive.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Square | Proposed |
| Size | 50 x 50 mm | Proposed |
| Why | Base circuit plus one PDM mic held ≥ 15 mm from the buck. A small room detector; 25 mm steps are not needed. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed for this board | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 4, 4 | Proposed |
| H2 | 46, 4 | Proposed |
| H3 | 4, 46 | Proposed |
| H4 | 46, 46 | Proposed |

### Zones on the board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Base zone | X 12.5–37.5, Y 0–25 | MCU, PHY, buck, LSE, SWD | Proposed |
| Acoustic | Y 25–50 | PDM mic, tamper, button, LEDs | Proposed |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, bottom edge, centred | Nets Doc. Placement Proposed |
| USB service | `USB_DP`, `USB_DM` | Left edge, Y 12–22. Connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

### Placement rules

- One PDM MEMS (IMP34DT05 / MP23DB01 class) on PB3 `ADF1_CCK0` and PB4 `ADF1_SDI0`. Doc.
- Mic at (25, 38), on the side that faces the room. Proposed.
- Mic ≥ 15 mm from the buck inductor, and away from the tamper switch so the lid click is not a knock. Proposed.
- PDM clock and data traces short (≤ 20 mm), on one layer over solid ground. Proposed.
- Sound port: a top-port mic faces the grille. A bottom-port mic needs a hole through the PCB under it and a gasket to the grille. Port side depends on the mic chosen, TBD.
- Do not put I2C or SPI on PB3 / PB4. Doc.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (42, 30) | Net Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (25, 30) | Proposed |
| User button | `USER` | Top side, (8, 30). Walk-test / commissioning | Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top side, (8, 38). Walk-test, off in service | Behaviour Doc. Position Proposed |

### Enclosure

- Wall or ceiling room housing with an acoustic grille over the mic. Proposed.
- Mic sealed to the grille with a gasket so the case does not resonate. Proposed.
- Housing and grille: TBD.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] `VCOM` into a local 3.3 V buck. Doc. Part TBD.
- [ ] One PDM MEMS on PB3 / PB4. No analog electret on rev 1. Doc.
- [ ] Cover + wall tamper in series on `TAMPER`.
- [ ] `USER` button and three LEDs.
- [ ] Mic ≥ 15 mm from the buck. Sound port matches the mic.
