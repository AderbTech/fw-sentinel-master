# SH014 Contact Plus

**Hardware:** [HW-SH014](../../../Hardware/HW-SH014/README.md)
**Product:** COMBUS reed + shock + tilt
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 14
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH014 sensor spec](../../../Hardware/HW-SH014/Documents/SH014_SENSOR_SPEC.md), [SH014 hardware](../../../Hardware/HW-SH014/Documents/SH014_HARDWARE.md)
**Wireless twin:** [SH006](SH006-contact.md), parked on STM32WL33
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Frame-mounted contact that also detects force and movement of the door or window. Four independent endpoints from one COMBUS node. A bought reed on SH001 or SH008 is the high-count path. This node exists because shock and tilt do not fit in a zone ADC sample.

Body on the frame, magnet on the leaf. The IMU sits within 20 mm of a screw fixing. Tilt is disabled on a hinged door that swings horizontally.

The same PCB can be built as Contact (reed + tamper, IMU not fitted). Firmware reads `WHO_AM_I` and reports shock and tilt as not equipped when the IMU is absent.

Older notes name an STM32G0 or STM32C0 for this board. The node family is now the U375 base.

## Endpoints

| Bit | Endpoint | Sensing |
| --- | --- | --- |
| 0 | Opening | Reed + magnet |
| 1 | Shock | LIS2DW12 wake-up |
| 2 | Tilt | Same IMU, 6D |
| 3 | Tamper | Cover + wall |
| 4–7 | Unused | — |

Uses 4 of 8 zone bits. Capability: `COMBUS_CAP_IMU`, `zone_mask` `0x0F`. Shock and tilt are never OR-ed into the opening zone. No telemetry blob.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Pin | Net | Notes |
| --- | --- | --- | --- |
| Reed | PA2 | node | Form A, to ground when the magnet is present. Internal pull-up only while sampling. |
| IMU SCL | PB6 | node | `I2C1_SCL`. LIS2DW12. BMA400 is a desirable second source, not required for rev 1. |
| IMU SDA | PB7 | node | `I2C1_SDA`. |
| IMU INT1 | PB15 | `ALERT` | Shock / wake. `PWR_WKUP7`. |
| IMU INT2 | PB14 | node | Tilt. Optional; INT1 may carry both. |
| Case tamper | PC13 | `TAMPER` | Cover microswitch in series with the wall plunger. |
| User button | PB8 | `USER` | Commissioning and walk-test. |
| LEDs | PA8, PH0, PH1 | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Walk-test only. Off in service. |
| Address | PA0 | `ADC_ADDR` | `ADC1_IN3`. Superseded by the 5-bit DIP switch (DEC-44); read method open. |
| COMBUS | PA9, PA10, PB1 | `CB_TX`, `CB_RX`, `CB_DE` | LPUART1 to the RS-485 PHY. |

`ADC_Z1` is unused on this board. Supply is `VCOM` into a local 3.3 V buck. No 12 V PIR rail. No panel EOL fallback. No siren drive. No acoustic glass-break (that is SH007).

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, portrait | Proposed |
| Size | 25 x 75 mm | Proposed |
| Why | Narrow frame housing. Base circuit, reed, IMU, and tamper fit in a 25 mm strip; 75 mm leaves room for two screw fixings. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed for this board | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 12.5, 32 | Proposed |
| H2 | 12.5, 70 | Proposed |

M3, Ø3.2 mm, Ø7 mm keep-out. The holes line up with the housing screw fixings to the frame. Proposed.

### Zones on the board

| Area | Y range | Content | Status |
| --- | --- | --- | --- |
| Base zone | 0–25 | MCU, RS-485 PHY, `VCOM` to 3.3 V buck, LSE, SWD pads | Proposed |
| Sensing | 36–75 | Reed, IMU, tamper, button, LEDs | Proposed |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm pitch, on the bottom 25 mm edge | Nets Doc. Placement Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads inside the base zone, top side | Proposed |
| USB service | `USB_DP`, `USB_DM` | Test pads in the base zone. A connector does not fit on a 25 mm board beside the COMBUS terminal | Proposed. Confirm |

No 12 V terminal. No external loop terminal. Doc: no 12 V PIR rail, no panel EOL fallback.

### Placement rules

- Body on the frame, magnet on the leaf. Doc.
- The IMU sits within 20 mm of a screw fixing. Doc. Proposed position: (12.5, 60), 10 mm from H2.
- Mount the IMU flat on the board, no slot or cut-out near it, so shock couples through the screw. Proposed.
- Reed along the right long edge (leaf side), body parallel to the edge, Y 40–55. Mark the magnet centre line on the silkscreen and the housing. Proposed.
- The same PCB builds as Contact: reed + tamper, IMU not fitted. Doc. Keep the IMU footprint and its I2C pull-ups on a DNP option. Proposed.
- Keep I2C1 (PB6 / PB7) traces short and away from the buck inductor. Proposed.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (5, 45). In series with the wall plunger. | Net Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (12.5, 45), through the housing back | Proposed |
| User button | `USER` | Top side, (5, 38) | Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top side, Y 50–55 on the left edge, under one light pipe. Walk-test only, off in service | Behaviour Doc. Position Proposed |

### Enclosure

- Two-part frame housing plus a separate magnet housing. Proposed.
- Wire entry at the bottom end, over the COMBUS terminal. Proposed.
- Housing material, IP rating, and magnet part: TBD.

### Build checklist

- [ ] STM32U375CEUxQ base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] SP3485-class RS-485 PHY on `CB_TX`, `CB_RX`, `CB_DE`.
- [ ] `VCOM` into a local 3.3 V buck. Buck part TBD.
- [ ] `ADC_ADDR` address part on PA0. Superseded by the 5-bit DIP switch, address = type base + value (DEC-44); read method TBD (OI-NOD-07).
- [ ] Form A reed on PA2 to ground. Part TBD.
- [ ] LIS2DW12 on PB6 / PB7, INT1 to `ALERT` (PB15), INT2 to PB14 (optional). BMA400 footprint is a second source, not rev 1.
- [ ] Cover switch and wall plunger in series on `TAMPER`.
- [ ] `USER` button and three LEDs.
- [ ] IMU within 20 mm of H2. Reed on the leaf edge.
- [ ] Contact build: IMU and pull-ups DNP.
