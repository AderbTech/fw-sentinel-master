# SH004 Control center

**Hardware:** [HW-SH004](../../../Hardware/HW-SH004/README.md)
**Product:** Smart home control center
**Role:** Control-center hardware, and the home of the wireless (WL) specification set. Not a COMBUS sensor node.
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

The control-center board. The WL radio, protocol, pinout, and system specs live in this repo and are the contract for SH006.

## Specs

- [WL system specification](../../../Hardware/HW-SH004/Documents/WL_SYSTEM_SPECIFICATION.md)
- [WL pinout](../../../Hardware/HW-SH004/Documents/WL_PINOUT.md)
- [WL hardware spec](../../../Hardware/HW-SH004/Documents/WL_HARDWARE_SPEC.md)

## Pins

The control center does not use the [STM32U375 node pin map](STM32U375-PIN-MAP.md). Wireless field nodes follow `WL_PINOUT.md`.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, landscape | Proposed |
| Size | 150 x 100 mm | Proposed |
| Why | Control-center host with the WL radio and a 25 mm antenna keep-out end. | Proposed |
| Layers | 4, with a controlled 50 Ω RF feed | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1–H4 | (4, 4), (146, 4), (4, 96), (146, 96) | Proposed |

### Zones and placement

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Radio | X 100–125 | WL radio per the [WL hardware spec](../../../Hardware/HW-SH004/Documents/WL_HARDWARE_SPEC.md) | Spec Doc. Placement Proposed |
| Antenna | X 125–150, full height | Antenna and keep-out. No copper on any layer, no parts except the antenna | Proposed. Antenna TBD |
| Host | X 0–100 | Control-center electronics | TBD |

### Connectors

All connectors: TBD. The pages do not list them.

### Build checklist

- [ ] Radio and antenna per `WL_HARDWARE_SPEC.md`.
- [ ] Antenna keep-out on all four layers.
- [ ] Host electronics, power, and connectors. TBD.
