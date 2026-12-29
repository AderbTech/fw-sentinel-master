# SH013 Flood

**Hardware:** [HW-SH013](../../../Hardware/HW-SH013/README.md)
**Product:** COMBUS flood lamp with PIR and 24 GHz mmWave
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 13
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`) for electronics. Lamp supply is separate (`VLAMP`).
**Spec:** [SH013 sensor spec](../../../Hardware/HW-SH013/Documents/SH013_SENSOR_SPEC.md), [SH013 hardware](../../../Hardware/HW-SH013/Documents/SH013_HARDWARE.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

A flood lamp that also reports dual-technology motion. Service motion is PIR and mmWave both true. The lamp turns on from either technology, stays on while mmWave says the area is occupied, then times out. A photocell keeps the lamp off in daylight. Motion and occupied still report in daylight.

Electronics and the radar draw `VCOM`. The LED load draws `VLAMP` (12–24 V SELV) through a low-side MOSFET. Lamp current is not bus current.

Eye Dual is the indoor PIR + microwave detector. Eye Pro is occupancy without a lamp. Bought 12 V PIRs stay the high-count indoor path.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Motion (PIR AND mmWave) |
| 1 | Occupied (mmWave latch) |
| 2 | Lamp on |
| 3 | Tamper |
| 4–7 | Reserved |

Capability: `COMBUS_CAP_MMWAVE | COMBUS_CAP_LAMP`, `zone_mask` `0x0F`. No telemetry in rev 1. POLL cannot command the lamp; timeout and daylight threshold are local.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Claim | Notes |
| --- | --- | --- |
| mmWave UART | PB6 `USART1_TX`, PB7 `USART1_RX` | Same pair as Eye Pro. |
| mmWave interrupt | PB15 `ALERT` | Wake from Stop. |
| PIR interrupt | PB14 | Second EXTI for walk-test. |
| Photocell | PA2 `ADC1_IN5` | Daylight inhibit for the lamp only. |
| Lamp gate | PB13 | Low-side MOSFET. Off at reset. |
| Case tamper | PC13 `TAMPER` | Cover + wall. |
| User button | PB8 `USER` | Walk-test. `LED_STAT` shows the test, not the flood lamp. |
| COMBUS | PA9, PA10, PB1 | LPUART1. |

No siren drive and no panel EOL fallback.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

The user wants one unit: sensors and a 5 W lamp in one housing. Proposed build: one assembly of two boards in that housing, joined by a short 2-way harness. A 5 W LED load on FR-4 would need the whole board as a heat spreader, next to the PIR. An aluminium LED board bolted to the housing moves the heat to the metal instead.

| Item | Control board | LED board | Status |
| --- | --- | --- | --- |
| Shape | Rectangle, square | Rectangle, square | Proposed |
| Size | 100 x 100 mm | 50 x 50 mm | Proposed |
| Why | Bus electronics, mmWave, PIR, and photocell in one half; `VLAMP` switching in its own quarter with a single ground join. | Holds 5 W of LEDs with room to spread them. Bolts to the housing as the heatsink. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed | 1, aluminium-core (MCPCB) | Proposed |
| Corners | 2 mm radius | 2 mm radius | Proposed |
| Thickness | 1.6 mm | 1.6 mm aluminium | Proposed |

### Lamp power (5 W)

| Item | Value | Status |
| --- | --- | --- |
| Lamp power | 5 W | User requirement |
| Current at 12 V `VLAMP` | About 0.42 A | Calculated |
| Current at 24 V `VLAMP` | About 0.21 A | Calculated |
| Copper | 1 oz is enough at this current. Lamp traces ≥ 1.0 mm wide | Proposed |
| LED current control | Constant-current stage or series resistors, switched by the low-side MOSFET | TBD |
| LED parts | TBD | TBD |
| `VLAMP` source | 12–24 V SELV, separate from `VCOM` | Doc |

### Thermal (5 W)

- Nearly all 5 W turns to heat in the lamp head. Bolt the LED board to an aluminium housing wall with a thermal pad. Proposed.
- Housing is the heatsink. Size the fin area so the LED board stays within the LED maker's temperature limit at the hottest ambient. Limit and ambient TBD.
- Inside the housing, put a wall between the lamp side and the sensor side. The PIR must not see the lamp's heat. Proposed.
- The MOSFET dissipates little at 0.42 A. A small copper pour is enough. Proposed.

### Mounting holes

| Board | Holes | Status |
| --- | --- | --- |
| Control board | (4, 4), (96, 4), (4, 96), (96, 96) | Proposed |
| LED board | (4, 4), (46, 4), (4, 46), (46, 46). Screws into the housing heatsink | Proposed |

### Zones on the control board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Base zone | X 10–35, Y 0–25 | MCU, PHY, buck, LSE, SWD | Proposed |
| Sensors | X 0–100, Y 50–100 | mmWave module (X 10–45), PIR at (65, 80), photocell at (90, 92) | Proposed. Module TBD |
| `VLAMP` section | X 55–100, Y 0–45 | Lamp terminals, low-side MOSFET, gate pull-down, LED current stage | Doc parts. Layout Proposed |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, bottom edge, X 12–26 | Nets Doc. Placement Proposed |
| Lamp supply in | `VLAMP` (12–24 V SELV) and its return | 2-way, 5.0 mm, bottom edge, X 60–70 | Rail Doc. Terminal Proposed |
| Lamp out | LED + / LED − to the LED board, internal harness | 2-way connector, X 80–90. Matching connector on the LED board | Proposed. Parts TBD |
| USB service | `USB_DP`, `USB_DM` | Left edge, Y 30–40. Connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

### Placement rules

- Electronics and the radar draw `VCOM`. The LED load draws `VLAMP` through a low-side MOSFET. Lamp current is not bus current. Doc.
- Keep the whole lamp current loop (`VLAMP` in, harness, LED board, MOSFET, return) inside the `VLAMP` section. Proposed.
- Lamp return joins `GND` at one point, at the MOSFET source. No lamp current in the COMBUS `GND`. Proposed.
- Lamp gate on PB13, off at reset. Doc. Gate pull-down at the MOSFET. Proposed.
- Photocell (PA2) faces the sky, shielded from the lamp's own light. Proposed.
- mmWave antenna keep-out per the module datasheet. TBD.
- Buck ≥ 15 mm from the PIR. Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (45, 40) | Net Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (25, 40) | Proposed |
| User button | `USER` | Top side, (8, 45). Walk-test | Doc. Position Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top side, (15, 45). `LED_STAT` shows the test, not the flood lamp | Doc. Position Proposed |

### Enclosure

- One outdoor housing, the user's requirement. Aluminium, so it is the LED heatsink. Proposed.
- Lamp side and sensor side split by an inner wall. Sensor window for the PIR and mmWave below the lamp. Proposed.
- Conformal coat the control board, except terminals, sensors, and the USB / SWD pads. Proposed.
- IP rating: TBD.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] mmWave module on PB6 / PB7, IRQ on `ALERT`. Part TBD.
- [ ] PIR on PB14. Part TBD.
- [ ] Photocell on PA2. Part TBD.
- [ ] Low-side MOSFET on PB13, gate pull-down. MOSFET TBD.
- [ ] LED current stage for 5 W. TBD.
- [ ] `VLAMP` and lamp-out connectors, separate from COMBUS.
- [ ] Single ground join at the MOSFET source.
- [ ] LED board, 50 x 50 aluminium, 5 W of LEDs. LEDs TBD.
- [ ] LED board bolted to the housing with a thermal pad.
- [ ] Cover + wall tamper in series on `TAMPER`.
