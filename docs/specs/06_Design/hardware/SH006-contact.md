# SH006 Contact

**Hardware:** [HW-SH006](../../../Hardware/HW-SH006/README.md)
**Product:** Wireless opening / shock / tilt
**MCU:** STM32WL33CCVx (VFQFPN48). Not the STM32U375 node.
**Firmware:** FW-004-SENTINEL-WL-CORE
**Spec:** [SH006 sensor spec](../../../Hardware/HW-SH006/Documents/SH006_SENSOR_SPEC.md), [SH006 hardware](../../../Hardware/HW-SH006/Documents/SH006_HARDWARE.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

The parked wireless contact. One housing on the frame, one magnet on the leaf. Sensing matches Contact Plus (SH014): opening, shock, tilt, and tamper, plus an optional external NC loop. It is a sleepy end device on the 869 MHz WL network. It does not route.

Wired Contact Plus is SH014. Do not turn this board into a COMBUS product.

## Endpoints

| Endpoint | Sensing |
| --- | --- |
| Opening | Reed + magnet |
| Shock | LIS2DW12 wake-up |
| Tilt | Same IMU, 6D |
| Tamper | Cover + wall, series |
| External loop | Optional NC input |

## Pins

Follow [`WL_PINOUT.md`](../../../Hardware/HW-SH004/Documents/WL_PINOUT.md) V1. The names already used on this board:

| Function | Net | GPIO |
| --- | --- | --- |
| Reed | `SNS_REED` | PA0 |
| IMU INT1 | `WL_ALERT` | PA1 |
| IMU INT2 | `SNS_TILT` | PA4 |
| Tamper | `WL_TAMPER` | PA8 |
| User button | `WL_BTN` | PA9 |
| IMU I2C | `WL_SCL` / `WL_SDA` | PB11 / PB7 |
| LEDs | `WL_LEDR` / `G` / `B` | PB8 / PB9 / PB10 |

`COM_TX`, `COM_RX`, and `COM_DE` stay reserved in the WL pinout so a later radio build can reuse the SH014 sensing page. They are not the STM32U375 LPUART pins.

This board does not use the [STM32U375 node pin map](STM32U375-PIN-MAP.md).

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, portrait | Proposed |
| Size | 25 x 125 mm | Proposed |
| Why | 25 mm wide like SH014. The extra length is a 50 mm battery end that takes a CR123A holder on the board, or a connector to an 18650 or LiPo cell in the housing. An 18650 holder (about 77 mm long) does not fit on a 25 x 100 board, and a board long enough to carry one would be 25 x 175, too long for a frame contact. | Proposed |
| Layers | 4. 869 MHz RF on a 25 mm wide board needs a solid inner ground under the radio and a controlled 50 Ω feed. Drop to 2 only if the ST reference layout for this radio is 2-layer | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 12.5, 4 | Proposed |
| H2 | 12.5, 70 | Proposed. Same Y as SH014 H2 |

M3, Ø3.2 mm, Ø7 mm keep-out. Proposed.

### Zones on the board

| Area | Y range | Content | Status |
| --- | --- | --- | --- |
| Battery | 0–50 | CR123A holder, or the battery connector for an 18650 or LiPo cell | Proposed. Holder and connector parts TBD |
| Sensing | 50–75 | IMU, reed, tamper, button, LEDs | Proposed |
| Radio | 75–100 | STM32WL33CCVx (VFQFPN48), RF match, antenna feed, battery regulator | MCU Doc. Placement Proposed |
| Antenna | 100–125 | Antenna and keep-out | Proposed |

### Battery options

The user has chosen three cell options. One PCB covers all three.

| Option | How it fits | Power path | Status |
| --- | --- | --- | --- |
| CR123A | Holder on the top side, Y 9–49. Cell is 17 mm across, so it fits the 25 mm width | Lithium primary, about 3 V. Not rechargeable | Option chosen by the user. Holder part TBD. Layout Proposed |
| 18650 | Cell in a compartment in the housing, beside or behind the board. Wired to the 2-way battery connector | Li-ion, up to 4.2 V. Needs protection and a regulator to the radio supply | Option chosen by the user. Holder, protection, and regulator TBD |
| LiPo | Pouch cell in the housing, wired to the same 2-way battery connector | Li-ion, up to 4.2 V. Needs protection, a regulator, and a charging plan | Option chosen by the user. Cell, protection, charger, and regulator TBD |

- The CR123A holder pads and the battery connector share the same `VBAT` / `GND` nets. Fit one, not both. Proposed.
- The Li-ion options run above 3.6 V when full. Check the STM32WL33 supply range in its datasheet and fit a regulator for the Li-ion builds. A 0 Ω link bypasses it on the CR123A build. Proposed. Parts TBD.
- Reverse-polarity protection on the battery input. Proposed. Part TBD.
- LiPo charging: swap-and-charge outside, or a charge input on the board. TBD.

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| Battery | `VBAT`, `GND` | CR123A holder pads Y 9–49, or a 2-way connector at Y 45 | Proposed. Parts TBD |
| External loop | Optional NC input | 2-way, 3.5 mm pitch, left edge, Y 55–62. DNP when not used | Input Doc. Terminal Proposed |
| SWD | Per `WL_PINOUT.md` | Pads, top side, in the radio area away from the antenna | Proposed |
| COMBUS | None | Doc: do not turn this board into a COMBUS product | Doc |

### Placement rules

- Antenna keep-out: Y 100–125, full width, no copper on any layer, no parts except the antenna. Proposed. Antenna type and match: TBD, per the [WL hardware spec](../../../Hardware/HW-SH004/Documents/WL_HARDWARE_SPEC.md).
- Keep the cell, screws, and the magnet out of the antenna end. In the 18650 and LiPo housings, the cell compartment stops below Y 100. Proposed.
- Body on the frame, magnet on the leaf. Doc.
- IMU (LIS2DW12) within 20 mm of a screw fixing, as on SH014. Proposed position (12.5, 60), 10 mm from H2. Sensing matches SH014 (Doc); the 20 mm rule on this board is Proposed.
- Reed along the right long edge (leaf side), Y 52–68. Mark the magnet centre line. Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `WL_TAMPER` (PA8) | Top side, (5, 72). Cover + wall in series | Net Doc. Position Proposed |
| Wall plunger | `WL_TAMPER` | Bottom side, (12.5, 55) | Proposed |
| User button | `WL_BTN` (PA9) | Top side, (5, 80) | Net Doc. Position Proposed |
| RGB LED | `WL_LEDR` / `G` / `B` | Top side, (20, 80), under a light pipe | Net Doc. Position Proposed |

### Enclosure

- Frame housing plus magnet housing, same family as SH014. Proposed.
- Two housing variants: slim (CR123A on the board) and wide (18650 or LiPo compartment). Same PCB. Proposed.
- No metal in the antenna end of the housing. Proposed.
- Battery door or screw-off cover, and its tamper behaviour: TBD.

### Build checklist

- [ ] STM32WL33CCVx, pins per `WL_PINOUT.md` V1.
- [ ] RF match and 869 MHz antenna. Parts TBD.
- [ ] Reed on `SNS_REED` (PA0).
- [ ] LIS2DW12 on `WL_SCL` / `WL_SDA` (PB11 / PB7), INT1 `WL_ALERT` (PA1), INT2 `SNS_TILT` (PA4).
- [ ] Cover + wall tamper in series on `WL_TAMPER`.
- [ ] `WL_BTN` button and RGB LED.
- [ ] Battery build chosen: CR123A holder, or connector + 18650, or connector + LiPo.
- [ ] Li-ion builds: protection and regulator fitted. Parts TBD.
- [ ] Antenna keep-out clear on all four layers.
