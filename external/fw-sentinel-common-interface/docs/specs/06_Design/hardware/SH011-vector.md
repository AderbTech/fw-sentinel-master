# SH011 Vector

**Hardware:** [HW-SH011](../../../Hardware/HW-SH011/README.md)
**Product:** COMBUS dual-beam
**MCU:** STM32U375CEUxQ on the shared node base
**Firmware:** FW-003-SENTINEL-NODE, product id 11
**Bus:** COMBUS (`RS485_P`, `RS485_N`, `GND`, `VCOM`)
**Spec:** [SH011 sensor spec](../../../Hardware/HW-SH011/Documents/SH011_SENSOR_SPEC.md)
**PCB:** [PCB form factor standard](PCB-FORM-FACTOR.md). Build details are in [Build](#build-pcb-and-mechanical).

## What it is

A beam that reports more than a dry contact: dual-beam AND, anti-crawl, alignment quality, and fog or dirty lens as named faults. Walk-test comes from the keypad. A bought Optex/Takex pair on DEOL is the dumb alternative. There is no MCU-less Vector.

TX and RX may be two housings. One COMBUS address sits on the RX, or on a bonded pair, decided at schematic time.

## Endpoints

| Bit | Endpoint |
| --- | --- |
| 0 | Beam break (dual-beam AND) |
| 1 | Anti-crawl / single beam |
| 2 | Alignment / degradation fault |
| 3 | Tamper |
| 4–7 | Reserved |

Capability: `COMBUS_CAP_BEAM`. Alignment quality may ride the telemetry blob. Break edges set `EVENT_PENDING`.

## Pins

Shared nets are in the [STM32U375 pin map](STM32U375-PIN-MAP.md).

| Signal | Claim | Notes |
| --- | --- | --- |
| Beam A | PA2 | Upper beam. GPIO or `ADC1_IN5` if the receiver is analog. |
| Beam B | PA3 | Lower beam. GPIO or `ADC1_IN6`. |
| Alignment / RSSI | PA4 `ADC1_IN7` | Degradation and dirty-lens measure. |
| Receiver interrupt | PB15 `ALERT` | Wake on beam change. |
| Case tamper | PC13 `TAMPER` | Cover + wall on the addressed housing. |
| User button | PB8 `USER` | Alignment / walk-test. |
| COMBUS | PA9, PA10, PB1 | LPUART1 on the addressed housing. |

No siren drive and no panel EOL fallback.

## Build: PCB and mechanical

Follows the [PCB form factor standard](PCB-FORM-FACTOR.md). **Proposed** means a suggestion that needs your confirmation. **TBD** means not chosen yet. Facts copied from the sections above are marked "Doc". Coordinates are hole or part centres in mm from the bottom-left corner, top view.

### Outline

| Item | Value | Status |
| --- | --- | --- |
| Shape | Rectangle, portrait, one board per housing | Proposed |
| RX size | 50 x 100 mm | Proposed |
| RX why | Column beam housing. Carries the base circuit, two receivers, and alignment. Stays on COMBUS. | Proposed |
| TX size | 50 x 100 mm | Proposed |
| TX why | TX now runs on battery and solar, so it needs no bus wiring. The cell holder and the solar charger do not fit on the earlier 25 x 100 board. 50 x 100 matches the RX, so both housings share one outline. | Proposed |
| Layers | RX 2. TX 2 | Proposed |
| Corners | 2 mm radius | Proposed |
| Thickness | 1.6 mm | Proposed |

Doc: TX and RX may be two housings, and the COMBUS address sits on the RX or on a bonded pair, decided at schematic time. With TX on battery and solar, the address sits on the RX. Proposed.

### Mounting holes

| Board | Hole | X, Y | Status |
| --- | --- | --- | --- |
| RX | H1–H4 | (4, 4), (46, 4), (4, 96), (46, 96) | Proposed |
| TX | H1–H4 | (4, 4), (46, 4), (4, 96), (46, 96) | Proposed |

### RX zones

| Area | Y range | Content | Status |
| --- | --- | --- | --- |
| Base zone | 0–25 (X 12.5–37.5) | MCU, PHY, buck, LSE, SWD | Proposed |
| Tamper / UI | 25–45 | Tamper, button, LEDs | Proposed |
| Beam B (lower) | 45–65 | Receiver on PA3 | Doc pin. Position Proposed |
| Beam A (upper) | 75–95 | Receiver on PA2 | Doc pin. Position Proposed |

### TX zones

| Area | Range | Content | Status |
| --- | --- | --- | --- |
| Solar and charger | Y 0–25 | Solar input terminal, charger, battery protection | Proposed. Charger TBD |
| Battery | Back side, Y 10–90 | Cell holder | Proposed. Cell and holder TBD |
| TX drive | Front side, Y 25–45 | Emitter drive and low-power control | TBD |
| Beam B emitter | Front side, Y 45–65 | Lower emitter | Proposed |
| Beam A emitter | Front side, Y 75–95 | Upper emitter | Proposed |

### Connectors and terminals

| Connector | Board | Nets | Placement | Status |
| --- | --- | --- | --- | --- |
| COMBUS | RX | `RS485_P`, `RS485_N`, `GND`, `VCOM` | 4-way, 3.5 mm, bottom edge | Nets Doc. Placement Proposed |
| USB service | RX | `USB_DP`, `USB_DM` | Left edge, Y 10–20. Connector TBD | Proposed |
| SWD | RX | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Pads in the base zone | Proposed |
| Solar input | TX | Panel + / − | 2-way, 3.5 mm, bottom edge. Panel off-board, on top of or beside the housing | Proposed. Panel size TBD |
| Battery | TX | Cell + / − | Holder on the back side. A 2-way connector option for a cell in the housing | Proposed. Cell type TBD |
| Service | TX | Programming pads for the TX drive | Front side | TBD |

No COMBUS terminal on TX. Proposed.

### Placement rules

- Beam A (upper) on PA2, Beam B (lower) on PA3, alignment / RSSI on PA4 `ADC1_IN7`, receiver interrupt on `ALERT`. Doc. These are RX pins.
- Beam spacing on the board follows the optics. Beam height above ground is set by the housing. TBD.
- RX receiver analog traces short and guarded, away from the buck. Proposed.
- TX: the cell holder sits on the back side so the emitters keep a clear front. Proposed.
- TX: charger and protection near the solar terminal, away from the emitters. Proposed.
- TX battery-low has no wired path to the panel. How RX learns it (for example a coded beam) is TBD.

### Tamper, button, LEDs

| Part | Net | Position | Status |
| --- | --- | --- | --- |
| Cover switch | `TAMPER` | RX top side, (40, 35). On the addressed housing | Doc. Position Proposed |
| Wall plunger | `TAMPER` | RX bottom side, (25, 35) | Proposed |
| User button | `USER` | RX top side, (10, 35). Alignment / walk-test | Doc. Position Proposed |
| LEDs | `LED_STAT`, `LED_SYS`, `LED_ALARM` | RX top side, (10, 42). `LED_STAT` as the alignment indicator | Proposed |
| TX tamper | None wired to the panel | TX housing | TBD |

### Enclosure

- Two column housings (TX and RX) with IR-transparent fronts. Proposed.
- TX housing carries or mounts the solar panel, facing the sky. Proposed. Panel TBD.
- Outdoor rating: TBD. Solar implies outdoor use for TX.

### Build checklist

- [ ] RX: base schematic block, unchanged. Layout re-routed on 2 layers.
- [ ] RX: two receivers on PA2 / PA3, alignment on PA4. Parts TBD.
- [ ] TX: two emitters and their drive. Parts TBD.
- [ ] TX: cell, holder, and protection. TBD.
- [ ] TX: solar charger. TBD.
- [ ] TX: solar panel. TBD.
- [ ] Cover + wall tamper on the addressed housing (RX).
