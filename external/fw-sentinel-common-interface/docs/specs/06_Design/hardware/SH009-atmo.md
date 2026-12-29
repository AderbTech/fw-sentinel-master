# SH009 Atmo

**Hardware:** [HW-SH009](../../../Hardware/HW-SH009/README.md)
**Product:** COMBUS environment node
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 9
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH009 sensor spec](../../../Hardware/HW-SH009/Documents/SH009_SENSOR_SPEC.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

Climate, leak, and a certified-transmitter input. A DEOL loop can say open, alarm, or short. It cannot report a temperature or a leak under the geyser. Threshold crossings are ordinary zone alarms. Live values ride COMBUS `TELEMETRY`.

One node per plant room, loft, or kitchen. Not one per window.

There is no gas cell on this PCB. The dry-contact status ingests an outboard certified transmitter.

The 4–20 mA input was removed by decision (Nov 2026). Its pin, PA3, returns to the spare pool.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Freeze (low temperature) |
| 1 | Heat (high temperature) |
| 2 | Flood / leak |
| 3 | Reserved (was gas loop, removed Nov 2026) |
| 4 | IAQ threshold |
| 5 | Transmitter dry-contact status |
| 6 | Tamper |
| 7 | Sensor-bus fault |

Telemetry fields: temperature (0.1 °C), RH (%), pressure (hPa), TVOC (ppb), illuminance (lux), and sound level (0.1 dBA, MP34DT05-A microphone; added to telemetry layout v1 on 10 December 2026, B. van Breda). No CO2 field in rev 1.

COMBUS telemetry layout v1 (GET_TELEMETRY reply), 19 octets, multi-octet fields little-endian. Byte for byte this is the mock firmware's "layout 2"; the mock still sends layout_ver = 2 and needs relabelling to 1.

| Offset | Field | Type | Unit |
| --- | --- | --- | --- |
| 0 | layout_ver | u8 | = 1 |
| 1 | temp | i16 | 0.1 °C |
| 3 | rh | u16 | 0.1 %RH |
| 5 | pressure | u16 | 0.1 hPa |
| 7 | tvoc | u16 | ppb |
| 9 | lux | u32 | lux |
| 13 | status | u16 | bits |
| 15 | board_temp | i16 | 0.1 °C, 0x8000 = LM75 not fitted |
| 17 | sound_dba10 | u16 | 0.1 dBA |

Capability: `COMBUS_CAP_CLIMATE | COMBUS_CAP_LEAK | COMBUS_CAP_TELEMETRY`.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md). `TAMPER`, `USER`, `ALERT`, the three LEDs, `ADC_ADDR`, and LPUART1 stay on the base.

| Signal | Claim | Notes |
| --- | --- | --- |
| Climate + IAQ bus | PB6 `I2C1_SCL`, PB7 `I2C1_SDA` | SHT30, HP203B, VEML7700, and one VOC (ZMOD4410 or AGS10). Optional LM75 footprint, DNP. |
| Sensor interrupt | PB15 `ALERT` | SHT30 `ALERT` (open-drain) for freeze / heat wake. |
| Leak probe | PA2 | Two-wire probe. GPIO or `ADC1_IN5`. |
| Transmitter contact | PA4 | Dry contact. |
| Case tamper | PC13 `TAMPER` | Cover + wall. |

`ADC_Z1` and PA3 stay free on this board. PB3 and PB4 stay free so a later audio option is not blocked; Atmo does not use the ADF.

A future UART NDIR CO2 cell is not on rev 1. USART1 shares PB6 / PB7 with I2C1, so any later CO2 option needs a different UART pin pair (TBD).

## Confirmed sensor set

Rev 1 sensors, all on I2C1 (PB6 `SCL` / PB7 `SDA`). Prices are the user's LCSC low-volume figures, in USD.

### Fitted and optional parts

| Part | Role | Fit | Price (USD) | Status |
| --- | --- | --- | --- | --- |
| SHT30 | Air temperature and humidity | Fitted | 1.12 | User choice |
| HP203B | Pressure | Fitted | 1.24 | User choice |
| ZMOD4410 | TVOC. Discontinued. 20 units on hand | First builds only. Dual footprint with AGS10; only one fitted | Stock, no new buy | User choice |
| AGS10 (Aosong) | TVOC, I2C. Ongoing replacement for ZMOD4410 | Dual footprint with ZMOD4410; only one fitted | 1.63 | User choice |
| VEML7700 | Ambient light | Fitted | 1.17 | User choice |
| LM75 | Board-temperature reference, for optional SHT30 compensation | Footprint only, not fitted by default. SHT30 already covers air temperature | — | User: optional / DNP |

Firmware probes the VOC I2C address at start (`0x32` for ZMOD4410, `0x1A` for AGS10) and uses the part that answers. Do not fit both.

**AGS10 dropped from SH009 for now (decided 10 December 2026, B. van Breda; DEC-36).** The AGS10 was an optional extra and cannot run with the I2C clock at 15 kHz or below. The AGS10 option in the tables above, its supply question and the ≤ 15 kHz clock rule are on hold for now. TVOC telemetry is unchanged: it comes from the ZMOD4410, or is reported as unavailable.

**CO2 and 4–20 mA (DEC-15, confirmed 10 December 2026, B. van Breda).** The CO2 sensor is dropped from SH009. The 4–20 mA input hardware stays removed from SH009, but the 4–20 mA input code path stays in the apps and firmware, because other sensors may use it.

### I2C addresses (7-bit)

No clashes on the fitted set, or between the two VOC options (still fit only one).

| Device | Address | How it is set | On rev 1 |
| --- | --- | --- | --- |
| VEML7700 | `0x10` | Fixed | Fitted |
| AGS10 | `0x1A` | Default. The part can store a new address; leave it at `0x1A` | Alternate VOC |
| ZMOD4410 | `0x32` | Fixed | First-build VOC |
| SHT30 | `0x44` | `ADDR` to `GND`. `0x45` if `ADDR` to `VDD` | Fitted. Wire `ADDR` to `GND` |
| LM75 | `0x48` | `A2`, `A1`, `A0` to `GND`. Range `0x48`–`0x4F` | Footprint, DNP. Address Proposed |
| HP203B | `0x76` | `CSB` high = `0x76`, `CSB` low = `0x77` | Fitted. Wire `CSB` high. Proposed |

### BOM / cost (sensors only)

| Build | Parts | Sensor cost (USD) |
| --- | --- | --- |
| First builds (ZMOD4410 from stock) | SHT30 + HP203B + VEML7700 + ZMOD4410 (stock) | 3.53, plus stock ZMOD4410 |
| Ongoing (AGS10) | SHT30 + HP203B + AGS10 + VEML7700 | 5.16 |
| Climate set without light, for the BME690 comparison | SHT30 + HP203B + AGS10 | 3.99 |

BME690 was considered at about $10 / unit and rejected. The split set is cheaper, and it adds a dedicated ambient-light sensor.

### Not on this board

- No CO2 cell on rev 1. SCD40 was rejected on cost (about $20). A cheaper NDIR (MH-Z19C-style, UART) may be a later option; it is not on rev 1, and its pins are TBD.
- No gas cell, as already stated above.
- PM2.5 / PM10 is out of scope for Atmo. A later ceiling-mount particle node can take the next free number, HW-SH015. This page does not specify that board.

### Bus notes

- One set of I2C1 pull-ups, value TBD.
- AGS10 I2C clock must stay at or below 15 kHz (Aosong datasheet). The other parts allow 100 kHz or 400 kHz. When AGS10 is fitted, run I2C1 at ≤ 15 kHz. When ZMOD4410 is fitted, 100 kHz is fine. Proposed, firmware.
- AGS10 supply is 3.0 V ± 0.1 V in the datasheet. A bare part may be out of spec on the 3.3 V rail. Confirm the package (bare vs module) and whether a 3.0 V regulator is needed. TBD.
- ZMOD4410 heater and I/O supplies (`VDDH`, `VDDIO`) follow its datasheet. Values TBD.
- ZMOD4410 `INT` is push-pull. Do not wire it onto the shared open-drain `ALERT` net. Leave it unconnected, or give it its own input later. Proposed.
- SHT30 `ALERT` is open-drain and may share `ALERT` (`PB15`). Proposed.


## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Round | User choice. Size Proposed |
| Size | Ø75 mm (75 x 75 bounding box) | Proposed |
| Why | With the 4–20 mA section removed, Ø75 still holds the base circuit at the bottom, leak and contact inputs at the sides, and the climate sensors past a slot at the top, about 59 mm from the buck (rule: ≥ 40 mm). A small single-room node, so the 25 mm step is used. | Proposed |
| Layers | 2. Base schematic block reused; layout re-routed for this board | Proposed |
| Corners | None (round) | Proposed |
| Thickness | 1.6 mm | Proposed |

### Mounting holes

Three M3 holes at 120° on a 65 mm pitch circle, centre (37.5, 37.5). Proposed.

| Hole | X, Y | Status |
| --- | --- | --- |
| H1 | 37.5, 70.0 | Proposed |
| H2 | 9.4, 21.3 | Proposed |
| H3 | 65.6, 21.3 | Proposed |

### Zones on the board

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Base zone | X 25–50, Y 3–28 | MCU, PHY, buck, LSE, SWD. Buck at the bottom-right of the zone, near (45, 8) | Proposed |
| Leak and contact inputs | Left and right edges, Y 30–42 | Leak probe (PA2) on the left, transmitter contact (PA4) on the right | Pins Doc. Layout Proposed |
| Tamper and UI | Centre, X 15–60, Y 30–48 | Tamper, button, LEDs | Proposed |
| Climate end | Above the slot, Y 52–72 | SHT30, HP203B, and the VOC pair, in the vented airflow | Layout Proposed |
| Light window | Rim of the climate end | VEML7700 behind a clear window in the cover, away from the status LEDs | Layout Proposed |
| Board-temp footprint | Electronics side, below the slot | Optional LM75, DNP | Layout Proposed |

### Connectors and terminals

| Connector | Nets | Placement | Status |
| --- | --- | --- | --- |
| COMBUS | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, bottom of the circle, X 30.5–44.5, Y 3–11 | Nets Doc. Placement Proposed |
| Leak probe | Two-wire probe | 2-way, 3.5 mm, left edge, Y 32–39 | Proposed |
| Transmitter contact | Dry contact | 2-way, 3.5 mm, right edge, Y 32–39 | Proposed |
| USB service | `USB_DP`, `USB_DM` | Back side, beside the base zone. Connector TBD | Proposed |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |

### Placement rules

- Thermal: route a straight 1 mm slot at Y = 50 from X 10 to X 65. The climate sensors sit above it. Proposed.
- SHT30 at (25, 63), about 59 mm from the buck at (45, 8) and clear of H1. Keep it away from the VOC heater. Proposed.
- VOC dual / alternate footprints (ZMOD4410 and AGS10) at (55, 58), in the vented airflow, about 30 mm from the SHT30. Only one part fitted. Exact land pattern TBD to the two packages. Proposed.
- HP203B at (37.5, 58), on the climate end, between SHT30 and the VOC area, clear of H1. Proposed.
- VEML7700 at (14, 66), photodiode facing a clear window in the housing. Keep the status LED light pipes from shining on it. The part is a side-view package; align the window to the package. Proposed.
- Optional LM75 footprint at (55, 20), on the electronics side of the slot, near the buck, so it tracks board temperature rather than air temperature. DNP by default. Proposed.
- Only I2C1 (PB6 / PB7), `ALERT` (PB15), power, and ground cross the two bridges at the slot ends. No copper pour across the slot. Proposed.
- Ø75 still holds: the five footprints and the window fit above the slot, and SHT30 stays about 59 mm from the buck (rule: ≥ 40 mm). Proposed.
- No gas cell on this PCB. Doc.
- Leave PB3 and PB4 free. Doc.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | Top side, (52, 40) | Net Doc. Position Proposed |
| Wall plunger | `TAMPER` | Bottom side, (37.5, 38) | Proposed |
| User button | `USER` | Top side, (22, 40) | Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | Top side, (37.5, 46), light pipe to the cover | Proposed |

### Enclosure

- Round housing for wall or ceiling. Vents over the climate end only, with an inner wall along the slot line so warm air from the electronics does not reach the sensors. A separate clear window for the VEML7700, not in the LED light-pipe path. Proposed.
- Mark "this side up" on the back plate for wall mounting, so the climate end is at the top. Proposed.
- Leak probe and transmitter cables exit at the side. Proposed.
- Housing: TBD.

### Build checklist

- [ ] Base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] I2C1 pull-ups on PB6 / PB7. Value TBD.
- [ ] SHT30 at (25, 63), `ADDR` to `GND` (`0x44`). `ALERT` to `PB15`.
- [ ] HP203B, `CSB` high (`0x76`).
- [ ] Dual VOC footprints. Fit ZMOD4410 (stock) or AGS10, never both. Firmware probes `0x32` / `0x1A`.
- [ ] Confirm AGS10 supply (3.0 V) if that part is used. Regulator TBD.
- [ ] VEML7700 behind the light window, away from the LEDs.
- [ ] LM75 footprint only, DNP, near the buck.
- [ ] Leak probe input on PA2.
- [ ] Transmitter dry contact on PA4.
- [ ] PA3 left unconnected (spare pool).
- [ ] Thermal slot at Y = 50. SHT30 ≥ 40 mm from the buck and away from the VOC heater.
- [ ] Cover + wall tamper in series on `TAMPER`.
