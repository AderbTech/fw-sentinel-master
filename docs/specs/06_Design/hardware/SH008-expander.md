# SH008 Expander

**Hardware:** [HW-SH008](../../../Hardware/HW-SH008/README.md)
**Product:** COMBUS 8-zone DEOL expander
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 8
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH008 product spec](../../../Hardware/HW-SH008/Documents/SH008_PRODUCT_SPEC.md), [SH008 hardware](../../../Hardware/HW-SH008/Documents/SH008_HARDWARE.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Eight more supervised zones. Reed, 12 V PIR, panic, and any STM32U073 sensor that only closes one loop land here the same way they land on SH001. The expander itself is the STM32U375 COMBUS slave. The detectors on its terminals stay analog.

Contact Plus is SH014. This number stays the expander.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0–7 | Zone 1–8, bought DEOL |

All eight bits are detector zones. `zone_mask` is `0xFF`. Cover + wall tamper is a node tamper, not a ninth zone.

Each input copies the SH001 zone front end: 10 kΩ pull-up to 3.3 V, 4.7 kΩ EOL and +10 kΩ alarm at the detector. Targets are about 0 V short, 1 V normal, 2 V alarm, 3.3 V open. Each zone has its own return.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md). Zone 1 is the base net `ADC_Z1`. The other seven ADC1 inputs on this package are the rest of the front end.

| Zone | Pin | ADC | Net |
| --- | --- | --- | --- |
| 1 | PA1 | `ADC1_IN4` | `ADC_Z1` |
| 2 | PA2 | `ADC1_IN5` | node |
| 3 | PA3 | `ADC1_IN6` | node |
| 4 | PA4 | `ADC1_IN7` | node |
| 5 | PA5 | `ADC1_IN8` | node |
| 6 | PA6 | `ADC1_IN9` | node |
| 7 | PA7 | `ADC1_IN10` | node |
| 8 | PB0 | `ADC1_IN13` | node |
| Address | PA0 | `ADC1_IN3` | `ADC_ADDR` (superseded by the 5-bit DIP switch, DEC-44; read method open, OI-NOD-07) |
| Case tamper | PC13 | `PWR_WKUP2` | `TAMPER` |
| COMBUS | PA9, PA10, PB1 | LPUART1 | `CB_TX`, `CB_RX`, `CB_DE` |
| Link / fault LED | PA8, PH0, PH1 | — | `LED_STAT`, `LED_SYS`, `LED_ALARM` |

Bought PIR heads use `+12V` aux from the panel or a local fused 12 V input. That rail is not an MCU pin and is not derived from `VCOM`.

No onboard reed, IMU, PIR, microwave, or beam. No siren and no PGM.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, landscape | Proposed |
| Size | 100 x 50 mm | Proposed. Longest edge 100 mm, as the user set |
| Why | The 16 zone positions (each zone has its own return) take 80 mm of the bottom edge at 5.0 mm pitch. COMBUS and the 12 V block move to the top edge. 50 mm deep holds the front ends and the base circuit, so 100 x 100 is not needed. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed for this board | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 4, 4 | Proposed |
| H2 | 96, 4 | Proposed |
| H3 | 4, 46 | Proposed |
| H4 | 96, 46 | Proposed |

### Zones on the board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Zone terminals | X 10–90, Y 0–10 | 16-way zone terminal row | Proposed |
| Zone front ends | X 10–90, Y 10–22 | 10 kΩ pull-ups to 3.3 V and input filtering, one column per zone behind its terminal pair | Values Doc. Layout Proposed |
| Base zone | X 10–35, Y 25–50 | MCU, PHY, buck, LSE, SWD | Proposed |
| 12 V | X 40–62, Y 30–50 | `+12V` input, fuse, `+12V` out | Proposed |
| Tamper and UI | X 65–92, Y 25–42 | Tamper, button, LEDs | Proposed |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| Zones 1–8 | Zone input and its own return, per zone | 16-way, 5.0 mm, bottom edge, X 10–90. Zone 1 at the left | Own return Doc. Placement Proposed |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 5.0 mm, top edge, X 12–32 | Nets Doc. Placement Proposed |
| 12 V aux | `+12V` in, `GND`, `+12V` out (fused), `GND` | 4-way, 5.0 mm, top edge, X 40–60 | Rail Doc. Terminal Proposed. Fuse part TBD |
| USB service | `USB_DP`, `USB_DM` | Top edge, X 66–76. Connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

### Placement rules

- The `+12V` rail is not an MCU pin and is not derived from `VCOM`. Doc. Keep it on its own trace from the 12 V terminal to the heads. Proposed.
- Zone ADC traces (PA1–PA7, PB0) run from the front ends to the base zone on the top layer, over an unbroken bottom ground pour, away from the buck and the 12 V path. Proposed.
- Each zone's pull-up and filter sit within 15 mm of its terminal. Proposed.
- Print zone numbers 1–8 and the EOL values (4.7 kΩ EOL, +10 kΩ alarm) on the silkscreen. Values Doc. Silkscreen Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (85, 35). Node tamper, not a ninth zone | Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (75, 30) | Proposed |
| Link / fault LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top edge, X 80–90 | Nets Doc. Position Proposed |
| User button | `USER` | Top side, (70, 38). Not listed on this page; base net | Proposed |

### Enclosure

- Plastic box that sits next to the detectors it serves, or inside the panel cabinet. Proposed.
- Cable entry on both long sides: zones from the bottom, bus and 12 V from the top. Proposed.
- Housing: TBD.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] Eight zone front ends: 10 kΩ pull-up to 3.3 V on PA1, PA2, PA3, PA4, PA5, PA6, PA7, PB0. Doc.
- [ ] 16-way zone terminal, each zone with its own return. Doc.
- [ ] Fused 12 V in/out for bought PIR heads. Fuse TBD.
- [ ] Cover + wall tamper in series on `TAMPER`.
- [ ] No onboard reed, IMU, PIR, microwave, beam, siren, or PGM. Doc.
