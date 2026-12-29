# SH001 Panel

**Hardware:** [HW-SH001](../../../Hardware/HW-SH001/README.md)
**Product:** Smart home alarm panel, 8 zones plus expansion
**Role:** The CIE. Not a COMBUS slave, and not the STM32U375 node.
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Eight onboard EOL/DEOL zones, a siren/PGM output, and the COMBUS host. Bought reeds, PIRs, and panic buttons hang on the zone terminals. Bought horns hang on the siren terminals. Field nodes hang on the 4-core bus (`RS485_P`, `RS485_N`, `GND`, `VCOM`).

The panel zone ADC is the high-count path. A detector that a DEOL loop already describes is purely analog and lands on these terminals, or on SH008. A simpler sensor that still needs a microcontroller uses an STM32U073 and drives that same loop. COMBUS and the STM32U375 are for sensors that must present more than one zone sample.

## Bus

COMBUS is RS-485, 32 slots, 800 ms for a full scan. SH008, the Halo keypad, and the smart sensors (SH007, SH009–SH014) share that table. SH013 Flood electronics use this bus; its lamp supply does not.

**EXPBUS (decided 10 December 2026, B. van Breda; DEC-34).** EXPBUS is a separate physical port from COMBUS, so devices that are not alarm-related can be connected. On SH001, EXPBUS has its own RS-485 transceiver and its own connector, separate from the COMBUS host transceiver and terminal. The frame needs no bus ID byte; the bus is identified by the port the frame arrives on.

**COMBUS addresses (DEC-47, decided 10 December 2026, B. van Breda).** Addresses are 16-bit. 0–9 are reserved: 0 general call, 1 broadcast, 2 controller, 3–9 spare. Devices start at address 10, in 32-wide blocks per device type with 5 open addresses between blocks; a node's address is its type base plus a 5-bit DIP switch value, and the system supports up to 256 devices. The keypad is a node like any other. The scan schedule for up to 256 devices (enrolled devices only, a service slot after every 8 polls) is a proposal waiting for Brendan's ruling (DEC-50). The node bus voltage fault window is 9–15 V (DEC-49).

**Firmware updates (DEC-45, DEC-46, decided 10 December 2026, B. van Breda).** Nodes receive firmware over COMBUS FW_* transfers (not Modbus): the SH001 can check for new firmware over the internet automatically, or the user gets it by email and puts it onto COMBUS by file transfer through the SH001 or the Sentinel Workbench; COMBUS then runs the update campaign and pushes the image to every node that needs it. Firmware blocks rank below device data. The S31 updates itself like the nodes: a firmware binary is downloaded and installed through the device's web portal, through the Sentinel Workbench over USB, or by dropping the file onto the S31's own running web server, after which it updates itself. Note, not decided: the S31 image needs signing too (DEC-28; OI-FW-06).

Detector heads that need 9–16 V use the panel 12 V aux, not `VCOM`. Node electronics use `VCOM`.

## Specs

- [Wired sensor architecture](../Documents/wired-sensor-architecture.md)
- [12 V detector aux](../../../Hardware/HW-SH001/Documents/SH001_12V_DETECTOR_AUX.md)
- [COMBUS node power budget](../Documents/combus-node-power-budget.md)
- [EOL detection](../Documents/adc-eol-detection.md)

## Pins

The panel does not use the [STM32U375 node pin map](STM32U375-PIN-MAP.md).

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, landscape | Proposed |
| Size | 200 x 150 mm | Proposed |
| Why | The largest board: 8 zones with returns, siren/PGM, 12 V aux, and the COMBUS host on the bottom edge, power on the top edge. | Proposed |
| Layers | 2. A 200 x 150 board has room to route on two layers with a solid bottom ground pour under the zone ADC and the RS-485 host | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

Six holes. The board is 200 mm long, so it gets a mid-span hole on each long edge. Proposed.

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 4, 4 | Proposed |
| H2 | 100, 4 | Proposed |
| H3 | 196, 4 | Proposed |
| H4 | 4, 146 | Proposed |
| H5 | 100, 146 | Proposed |
| H6 | 196, 146 | Proposed |

### Zones on the board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Zone front ends | X 10–95, Y 10–50 | Eight EOL/DEOL inputs | Doc. Layout Proposed |
| Outputs and aux | X 105–155, Y 10–50 | Siren/PGM drive, 12 V aux | Doc. Layout Proposed |
| COMBUS host | X 155–195, Y 10–50 | SP3485-class PHY, bus protection | PHY class Doc. Layout Proposed |
| Panel MCU | Centre | Panel MCU. Part not named on this page | TBD here. See HW-SH001 |
| Power | Y 100–150 | Supply input, battery charge, 12 V aux source | TBD |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| Zones 1–8 | Zone input and return, per zone | 16-way, 5.0 mm, bottom edge, X 10–90 | Zones Doc. One return per zone and placement Proposed (SH008 copies this front end and has its own return per zone) |
| Siren / PGM | Siren +, siren −, PGM | Bottom edge, X 108–130 | Outputs Doc. Terminal Proposed. Count TBD |
| 12 V detector aux | `+12V`, `GND` | Bottom edge, X 135–150 | Rail Doc. Terminal Proposed |
| COMBUS host | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 5.0 mm, bottom edge, X 160–180 | Nets Doc. Placement Proposed |
| Power / battery | TBD | Top edge | TBD |
| SWD / service | TBD for the panel MCU | Top side, inside the cabinet | TBD |

### Placement rules

- Detector heads that need 9–16 V use the panel 12 V aux, not `VCOM`. Node electronics use `VCOM`. Doc. Keep `+12V` and `VCOM` as separate traces, terminals, and protection. Proposed.
- Zone ADC traces stay in the left section, away from the siren driver and the power section. Proposed.
- Mid-span holes H2 and H5 need a 7 mm gap in the bottom and top terminal rows (X 96.5–103.5). Proposed.
- Mains or transformer input: no page names one. If the power input is not SELV, add a separation zone and creepage. TBD.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cabinet tamper | Cover + wall, same as the nodes | Top-right corner | Proposed. Input TBD |
| Status LEDs | TBD | Top edge | TBD |

### Enclosure

- Wall cabinet with room for the battery and cable entry along the bottom. Proposed.
- Cabinet size and battery: TBD.

### Build checklist

- [ ] Panel MCU. Part TBD on this page.
- [ ] Eight EOL/DEOL zone front ends. See [EOL detection](../Documents/adc-eol-detection.md).
- [ ] Siren/PGM output.
- [ ] 12 V detector aux. See [12 V detector aux](../../../Hardware/HW-SH001/Documents/SH001_12V_DETECTOR_AUX.md).
- [ ] COMBUS host, SP3485-class PHY, `VCOM` supply. See [COMBUS node power budget](../Documents/combus-node-power-budget.md).
- [ ] Power input and battery. TBD.
- [ ] Cabinet tamper. TBD.
