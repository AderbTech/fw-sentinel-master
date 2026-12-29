# SH003 Display

**Hardware:** [HW-SH003](../../../Hardware/HW-SH003/README.md)
**Product:** Smart home display panel
**Role:** Display. Not a COMBUS sensor node.
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

The display panel in the Sentinel set. The hardware repo currently has the one-line product name and a display-driver note (`led-driver-ht16k33a.md`, HT16C21A datasheet). There is no sensor pin map on this board.

## Pins

The display does not use the [STM32U375 node pin map](STM32U375-PIN-MAP.md).

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, landscape | Proposed |
| Size | 100 x 50 mm | Proposed |
| Why | Display driver plus a display glass. The glass sets the size; 100 x 50 is the starting box. | Proposed. Confirm when the glass is chosen |
| Layers | 2 | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1–H4 | (4, 4), (96, 4), (4, 46), (96, 46) | Proposed |

### Connectors and placement

| Item | Value | Status |
| --- | --- | --- |
| Display driver | HT16K33A or HT16C21A (both named in the repo note) | Choice TBD |
| Display glass | Front side, centred | TBD |
| Host link | Connector on the back, bottom edge | Interface and connector TBD |
| Display MCU | Back side | TBD |

### Enclosure

- Sits behind a window in the host housing. Proposed.

### Build checklist

- [ ] Choose the driver (HT16K33A or HT16C21A).
- [ ] Choose the display glass, then confirm the 100 x 50 size.
- [ ] Display MCU and host connector. TBD.
