# SH012 Eye Pro

**Hardware:** [HW-SH012](../../../Hardware/HW-SH012/README.md)
**Product:** COMBUS 24 GHz occupancy
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 12
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH012 sensor spec](../../../Hardware/HW-SH012/Documents/SH012_SENSOR_SPEC.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Millimetre-wave occupancy: motion, occupied or empty, and direction. A DEOL PIR cannot report an empty room or walk-in versus walk-out. One node per space that needs occupancy, not per doorway.

Atmo IAQ can later confirm occupancy. Flow ventilation is out of scope for rev 1. Smoke and heat stay certified third-party cells.

The 24 GHz module current has to fit the COMBUS `VCOM` budget.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Motion |
| 1 | Occupied (latched empty / occupied) |
| 2 | Direction (in vs out edge) |
| 3 | Tamper |
| 4–7 | Reserved |

Capability: `COMBUS_CAP_MMWAVE`. Occupied confidence may ride telemetry.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Claim | Notes |
| --- | --- | --- |
| Module UART | PB6 `USART1_TX`, PB7 `USART1_RX` | Host port to the 24 GHz module. Use this pair when the module is UART. |
| Module interrupt | PB15 `ALERT` | Presence / motion IRQ. `PWR_WKUP7`. |
| Module SPI (only if the chosen module has no UART) | PB3 SCK, PB5 MOSI, PB4 MISO, PA15 NSS | SPI1 on the spare pool. Do not also claim PB3/PB4 if a PDM mic is ever fitted. |
| Case tamper | PC13 `TAMPER` | Cover + wall. |
| User button | PB8 `USER` | Walk-test. |
| COMBUS | PA9, PA10, PB1 | LPUART1. The module UART is USART1, so COMBUS stays on LPUART1. |

Default is the USART1 pair. Take SPI1 only for a module that has no UART. No siren drive and no panel EOL fallback.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Round | Proposed |
| Size | Ø100 mm (100 x 100 bounding box) | Proposed |
| Why | Must work on a ceiling and on a wall. The module faces out of the board face, so the same flat round board works in both; only the housing back changes. Ø100 still holds: the module, its keep-out, and the base circuit fit around the centre, and the wall tilt sits in the housing, not on the PCB. | Proposed |
| Layers | 4. The 24 GHz module is TBD; module datasheets usually ask for a solid ground plane under the module and short, referenced host lines. Drop to 2 if the chosen module allows it | Proposed |
| Corners | None (round) | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

Three M3 holes at 120° on a 90 mm pitch circle, centre (50, 50). These fix the PCB to the housing. The surface fixings are on the housing back plate. Proposed.

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 50.0, 95.0 | Proposed |
| H2 | 11.0, 27.5 | Proposed |
| H3 | 89.0, 27.5 | Proposed |

### Ceiling and wall mounting

| Item | Ceiling | Wall | Status |
| --- | --- | --- | --- |
| Board plane | Parallel to the ceiling | Parallel to the wall | Proposed |
| Module boresight | Straight down into the room | Out into the room, tilted down by the bracket | Proposed |
| Back plate | Same back plate, screwed to the ceiling or a ceiling box | Same back plate on a tilt bracket. Tilt range TBD | Proposed |
| Cable entry | Through the back plate centre | Through the back plate centre or the bracket | Proposed |
| Wall plunger | Presses on the back plate | Presses on the back plate | Proposed |

- One PCB, one housing, one back plate. The wall build adds a tilt bracket between the back plate and the wall. Proposed.
- The direction endpoint (in vs out edge) depends on how the module is turned. Silkscreen an arrow on the board along the module's azimuth axis, and repeat it on the housing, so the installer lines it up with the doorway. Proposed.
- Mount mode (ceiling or wall) is set at commissioning. How firmware learns it: TBD.

### Zones on the board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Base zone | X 37.5–62.5, Y 5–30 | MCU, PHY, buck, LSE, SWD | Proposed |
| 24 GHz module | Centred at (50, 62), front side, antenna facing out of the board face | Module on USART1 (PB6 / PB7), IRQ on `ALERT` | Pins Doc. Module TBD |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, back side near (50, 15), cable through the back plate | Nets Doc. Placement Proposed |
| USB service | `USB_DP`, `USB_DM` | Back side, connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

### Placement rules

- Antenna keep-out: no copper pour, no tall parts, and no screws in front of the module's antenna face. Size per the module datasheet, TBD.
- Nothing metal between the module and the radome, and nothing metal in the tilt bracket in front of the board. Proposed.
- Default module link is the USART1 pair. Take SPI1 (PB3, PB4, PB5, PA15) only for a module with no UART. Doc.
- The 24 GHz module current has to fit the COMBUS `VCOM` budget. Doc. Size the buck after the module is chosen.
- Buck inductor on the opposite side of the base zone from the module. Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Front side, (80, 50) | Net Doc. Position Proposed |
| Back plate plunger | `TAMPER` | Back side, (20, 50). Works for both mounts | Proposed |
| User button | `USER` | Front side, (25, 40). Walk-test | Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Front side, (50, 35), light pipe through the radome rim | Proposed |

### Enclosure

- Round housing with a flat radome. Radome material and thickness tuned for 24 GHz, TBD.
- Ceiling and wall mount, the user's requirement. Back plate and tilt bracket design: TBD.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed for this board.
- [ ] 24 GHz module. Part TBD. Current inside the `VCOM` budget.
- [ ] Module UART on PB6 / PB7, IRQ on `ALERT`.
- [ ] Antenna keep-out clear.
- [ ] Azimuth arrow on the silkscreen and the housing.
- [ ] Cover + back plate tamper in series on `TAMPER`.
- [ ] `USER` button and three LEDs.
