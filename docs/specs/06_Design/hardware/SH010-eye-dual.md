# SH010 Eye Dual

**Hardware:** [HW-SH010](../../../Hardware/HW-SH010/README.md)
**Product:** COMBUS PIR + microwave, with antimask
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 10
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH010 sensor spec](../../../Hardware/HW-SH010/Documents/SH010_SENSOR_SPEC.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Dual-technology motion. Motion in service is PIR and microwave both true. Walk-test may show each technology on its own. Antimask is its own endpoint.

A bought 12 V PIR on SH001 or SH008 is the high-count detector. Eye Mini is cancelled. This node exists because fusion and antimask do not fit in one zone ADC sample.

Supply is `VCOM`. Bought PIR heads on the expander use 12 V aux, not this node’s rail.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Motion (PIR AND microwave) |
| 1 | Antimask |
| 2 | Tamper |
| 3–7 | Reserved |

Capability: `COMBUS_CAP_PIR_MW | COMBUS_CAP_ANTIMASK`.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Claim | Notes |
| --- | --- | --- |
| PIR interrupt | PB15 `ALERT` | Shared interrupt pin. Wake from Stop. |
| Microwave interrupt | PB14 | Second EXTI so PIR and microwave stay separate for walk-test. |
| Antimask | PB13 | Own input. 24-hour endpoint, not OR-ed into motion. |
| PIR analog (if the head needs it) | PA2 `ADC1_IN5` | Leave digital-only if the head already thresholds. |
| Case tamper | PC13 `TAMPER` | Cover + wall. |
| User button | PB8 `USER` | Walk-test. |
| COMBUS | PA9, PA10, PB1 | LPUART1 `CB_TX`, `CB_RX`, `CB_DE`. |

No siren drive and no panel EOL fallback.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, portrait | Proposed |
| Size | 50 x 100 mm | Proposed |
| Why | Wall detector: PIR under the lens at the top, microwave module below, base zone and terminal at the bottom. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed for this board | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 4, 4 | Proposed |
| H2 | 46, 4 | Proposed |
| H3 | 4, 96 | Proposed |
| H4 | 46, 96 | Proposed |

### Zones on the board

| Area | Y range | Content | Status |
| --- | --- | --- | --- |
| Base zone | 0–25 (X 12.5–37.5) | MCU, PHY, buck, LSE, SWD | Proposed |
| Tamper / UI | 25–45 | Tamper, button, LEDs | Proposed |
| Microwave | 45–70 | Microwave module | Module TBD |
| PIR and antimask | 70–100 | PIR at (25, 82) under the lens; antimask parts at the lens window | Proposed. Antimask method TBD |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, bottom edge, centred | Nets Doc. Placement Proposed |
| USB service | `USB_DP`, `USB_DM` | Left edge, Y 10–20. Connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

No 12 V terminal. Doc: supply is `VCOM`.

### Placement rules

- PIR interrupt to `ALERT` (PB15), microwave to PB14, antimask to PB13. Doc.
- PIR analog on PA2 only if the head needs it. Doc. Route it on an inner layer with ground guard, away from the buck. Proposed.
- Microwave module keep-out per its datasheet. No copper or tall parts in front of its antenna face. TBD with the module.
- PIR and microwave face the same way, through the same front. Proposed.
- Buck ≥ 15 mm from the PIR. Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (40, 35) | Net Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (25, 35) | Proposed |
| User button | `USER` | Top side, (10, 35). Walk-test | Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top side, near the lens, light pipe to the front. Walk-test shows each technology | Proposed |

### Enclosure

- Wall or corner detector housing with a Fresnel lens over the PIR. Lens: TBD.
- Microwave window in the front cover, no metal or metallised paint. Proposed.
- Cable entry from the back, over the COMBUS terminal. Proposed.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] PIR head on `ALERT`. Part TBD.
- [ ] Microwave module on PB14. Part TBD.
- [ ] Antimask on PB13, own endpoint. Method TBD.
- [ ] Cover + wall tamper in series on `TAMPER`.
- [ ] `USER` button and three LEDs.
