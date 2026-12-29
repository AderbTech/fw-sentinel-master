# SH002 Keypad

**Hardware:** [HW-SH002](../../../Hardware/HW-SH002/README.md)
**Product:** Smart home alarm keypad (Halo)
**Role:** COMBUS user interface. Not the STM32U375 sensor node.
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

The installer and user keypad on the same 4-core bus as the field nodes. It shares the 32-slot table with SH008 and the smart sensors. It shows the last Atmo sample and a fault if a sensor bus dies.

## Bus

`RS485_P`, `RS485_N`, `GND`, `VCOM`. Power is in the COMBUS `VCOM` budget with the nodes.

## Pins

The keypad does not use the [STM32U375 node pin map](STM32U375-PIN-MAP.md). A product spec for this board is not in the hardware repo yet.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, portrait | Proposed |
| Size | 100 x 150 mm | Proposed |
| Why | Wall keypad face: keys plus a status display that shows the last Atmo sample and faults, on a hand-sized plate. | Proposed |
| Layers | 2 | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 4, 4 | Proposed |
| H2 | 96, 4 | Proposed |
| H3 | 4, 146 | Proposed |
| H4 | 96, 146 | Proposed |

### Zones on the board

| Area | Y range | Content | Status |
| --- | --- | --- | --- |
| Display | 90–145 | Display. Type TBD | TBD |
| Keys | 15–85 | Key matrix. Count TBD | TBD |
| Bus and MCU | Back side | Keypad MCU, RS-485 PHY, `VCOM` regulator | STM32U375, the single node MCU (DEC-52); the keypad is a COMBUS node like any other (DEC-48). PHY: SP3485-class Proposed (same as the panel bus) |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, back side, (50, 20), cable from the wall box | Nets Doc. Placement Proposed |
| Service / SWD | TBD for the keypad MCU | Back side | TBD |

### Placement rules

- Power is in the COMBUS `VCOM` budget with the nodes. Doc. Size the regulator and backlight against that budget. Proposed.
- Nothing on the back side taller than the wall-box depth. Depth TBD.

### Tamper, button, LEDs

| Part | Position | Status |
| --- | --- | --- |
| Cover + wall tamper in series | Back side, (80, 75) | Proposed |
| Status LEDs | Beside the display | TBD |

### Enclosure

- Wall-mount keypad housing over a back plate. Proposed.
- Housing and keycap mat: TBD.

### Build checklist

- [ ] Keypad MCU: STM32U375 (DEC-52, 10 December 2026). Flash size open (OI-NOD-08).
- [ ] RS-485 PHY on COMBUS.
- [ ] Display. TBD.
- [ ] Key matrix. TBD.
- [ ] Tamper. Proposed.
- [ ] Product spec for this board. Doc: not in the hardware repo yet.
