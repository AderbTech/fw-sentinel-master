# PCB form factor standard

**Applies to:** HW-SH001 to HW-SH014
**Index:** [Sentinel nodes](README.md)
**Pin map:** [STM32U375 pin map](STM32U375-PIN-MAP.md)
**Status:** Proposed. The 25 mm / 50 mm grid is a requirement. Everything else on this page (radius, holes, layers, sizes, base zone layout) is Proposed until confirmed.

## Grid rule

This rule is a requirement, not a proposal.

- Every PCB outline dimension is a multiple of 25 mm.
- The minimum dimension is 25 mm.
- Use multiples of 50 mm by default. Use a 25 mm step only when the module is genuinely small (frame contacts, narrow beam housings).
- Sizes are written W x H in mm, viewed from the top side. W is X, H is Y.
- The outline sits exactly on the grid. Do not trim a board to 48 mm or 73 mm to save cost. Fab tolerance is the only deviation.
- A non-rectangular board keeps its bounding box on the grid. A round board of Ø100 mm has a 100 x 100 bounding box.
- Slots and cut-outs (thermal slots, isolation slots, sound ports) sit inside the outline. They do not change the grid size.

## Outline and stack-up

| Item | Standard | Status |
| --- | --- | --- |
| Shape | Rectangle unless the board page says otherwise | Proposed |
| Corner radius | 2 mm on every outside corner of a rectangular board | Proposed |
| Thickness | 1.6 mm FR-4 | Proposed |
| Copper | 1 oz. The SH013 5 W lamp draws about 0.42 A at 12 V, so 1 oz is enough there too | Proposed |
| Layers, default | 2 layers, to save cost. Solid ground pour on the bottom layer, kept unbroken under the MCU, the SMPS, the RS-485 PHY, and analog inputs | Proposed. User asked for 2 layers where possible |
| Layers, exceptions | 4 layers only where a board page gives a reason: RF (SH004, SH005, SH006) and the 24 GHz module (SH012). Stack-up from the chosen fab, TBD | Proposed |
| Finish | ENIG (flat pads for UFQFPN48 and VFQFPN48) | Proposed |
| LED board (SH013) | 1-layer aluminium-core (MCPCB) | Proposed |
| Panelising | 5 mm rails, mouse-bite tabs. No V-score on round boards | Proposed |

## Mounting holes

| Item | Standard | Status |
| --- | --- | --- |
| Screw | M3 everywhere, one screw size across the family | Proposed |
| Hole | Ø3.2 mm, non-plated | Proposed |
| Keep-out | Ø7 mm around each hole, no copper and no parts on any layer | Proposed |
| Rectangles ≥ 50 mm both ways | Four holes, centres 4 mm in from both edges at each corner. Hole pitch is (W − 8) x (H − 8) | Proposed |
| Boards ≥ 200 mm on a side | Add one hole at mid-span of each long edge, 4 mm in | Proposed |
| 25 mm wide boards | Two holes on the long centreline (X = 12.5). Y positions are on the board page | Proposed |
| Round boards | Three holes at 120° on a pitch circle of (D − 10) mm | Proposed |

Hole coordinates on board pages are hole centres in mm from the bottom-left corner of the bounding box, top view.

## Edge clearance

| Item | Rule | Status |
| --- | --- | --- |
| Copper to outline | ≥ 0.5 mm | Proposed |
| Copper to routed slot | ≥ 0.5 mm | Proposed |
| Component body to outline | ≥ 1.0 mm | Proposed |
| Edge connectors | USB and field terminals sit flush with the edge, wire entry facing out | Proposed |
| Antenna keep-out | No copper on any layer and no parts in the zone the board page names | Proposed |

## Terminals and service ports

| Item | Rule | Status |
| --- | --- | --- |
| COMBUS terminal | 4-way. Pin 1 `RS485_P`, pin 2 `RS485_N`, pin 3 `GND`, pin 4 `VCOM`. Same order on the panel, keypad, and every node | Proposed order. Nets from the docs |
| COMBUS terminal pitch | 5.0 mm on boards with installer zone wiring (SH001, SH008). 3.5 mm on the other nodes | Proposed |
| Terminal part | TBD. Pluggable or rising-clamp, one family for the whole range | TBD |
| Silkscreen | Net name beside every terminal position. Pin 1 marked | Proposed |
| SWD | `DEBUG_JTMS-SWDIO` (PA13), `DEBUG_JTCK-SWCLK` (PA14), `NRST`, 3.3 V, `GND`. Footprint TBD (pogo pads or 1.27 mm header) | Nets from the pin map. Footprint TBD |
| USB service port | `USB_DP` (PA12), `USB_DM` (PA11). USBX CDC ACM and DFU. Not COMBUS. Connector TBD | Nets from the pin map. Connector TBD |

## Shared STM32U375 base block

All eight COMBUS nodes (SH007–SH014) reuse one **schematic** block: a hierarchical sheet with the circuit below. The schematic is the reusable part and must not change per product. The **layout** is re-routed on each board to suit its shape and its 2-layer (or 4-layer) stack. Product parts go in the rest of the board, the product zone. Proposed, per the user's direction: reusable schematic over a fixed layout.

| Block | Content | Status |
| --- | --- | --- |
| MCU | STM32U375CEUxQ, UFQFPN48 SMPS. Decoupling at every `VDD` / `VDDA` pin | From the pin map |
| SMPS | Inductor from `VLXSMPS` to `VDD11`, input on `VDDSMPS`, ground on `VSSSMPS`. Per the `xQ` reference | From the pin map. Part values TBD |
| LSE | 32.768 kHz crystal on PC14 / PC15 (pins 3–4) | From the pin map |
| RS-485 PHY | SP3485-class on `CB_TX` (PA9), `CB_RX` (PA10), `CB_DE` (PB1). A/B to `RS485_P` / `RS485_N` | From the pin map |
| Bus protection | TVS, fail-safe bias, and termination option on A/B | Proposed. Parts TBD |
| Buck | `VCOM` into a local 3.3 V buck | From the node pages. Part and input range TBD (see the COMBUS node power budget) |
| Address | `ADC_ADDR` on PA0 (`ADC1_IN3`). Resistor or selector | Method TBD |
| SWD | SWDIO, SWCLK, `NRST`, 3.3 V, `GND` | Proposed |
| USB | `USB_DP` / `USB_DM` with ESD protection | Nets from the pin map. Parts TBD |
| BOOT0 | PH3 pulled down | Proposed |

### Base zone (layout guidance)

The base zone is the area on each board where the base block is placed. It is about 25 x 25 mm. Each board page gives its position. The layout inside it is routed per board. These rules apply on every board. Proposed.

```
        product zone
+-------------------------+
|  SWD pads      LSE      |
|                         |
|  buck      MCU (U375)   |
|  (VCOM->3V3)            |
|           RS-485 PHY    |
| [ RS485_P RS485_N GND VCOM ]  <- COMBUS terminal on the bus edge
+-------------------------+
       about 25 x 25 mm
```

- The base zone sits on one board edge, the bus edge. The COMBUS terminal sits on that edge.
- The PHY sits between the MCU and the terminal. A/B stubs stay short.
- On 2 layers: SMPS and buck loops tight on the top layer, unbroken ground on the bottom under the MCU, crystal, and PHY. MCU thermal pad stitched to that ground with vias.
- LSE crystal next to pins 3–4, ground guard, no traces under it.
- The buck inductor sits ≥ 10 mm from the LSE crystal and ≥ 15 mm from any analog or acoustic sensor in the product zone.
- `ALERT` (PB15), `USER` (PB8), `TAMPER` (PC13), and the three LEDs (`LED_STAT` PA8, `LED_SYS` PH0, `LED_ALARM` PH1) leave the zone as nets. Their parts sit where the enclosure needs them.
- The USB connector sits on a board edge next to the base zone. On 25 mm wide boards the USB port may be test pads only. TBD.

## Tamper, button, and LEDs

- `TAMPER` is the cover switch and the wall-removal plunger in series. Open circuit is tamper. From the pin map.
- Cover switch on the top side, pressed by the lid. Wall plunger on the bottom side, through a hole in the enclosure back. Proposed.
- `USER` button reachable with the cover off. Proposed.
- LEDs visible through a light pipe or window in the cover. Off in service on the sensor nodes. Proposed.

## Electrical separation

- All boards in the docs are SELV. No board page names a mains input. A panel PSU input is TBD.
- `VLAMP` (SH013) is 12–24 V SELV. Its current loop stays in its own section of the board. From SH013, layout Proposed.
- Detector 12 V aux (`+12V`) is not `VCOM`. Keep it a separate trace and terminal. From SH001 / SH008.

## Summary

All sizes, shapes, and layer counts below are Proposed, except where the user set the shape or a limit (noted).

| Board | Page | Shape | Size W x H mm | Layers | Reason |
| --- | --- | --- | --- | --- | --- |
| HW-SH001 | [Panel](SH001-panel.md) | Rectangle | 200 x 150 | 2 | Largest board: 8 zones with returns, siren/PGM, 12 V aux, COMBUS host on one long edge, power on the other. Room to route on 2 layers. |
| HW-SH002 | [Keypad](SH002-keypad.md) | Rectangle, portrait | 100 x 150 | 2 | Wall keypad face: keys plus a status display on a hand-sized plate. |
| HW-SH003 | [Display](SH003-display.md) | Rectangle | 100 x 50 | 2 | Driver plus a display glass. Size follows the glass, TBD. |
| HW-SH004 | [Control center](SH004-control-center.md) | Rectangle | 150 x 100 | 4 | WL radio needs an RF ground and a 50 Ω feed. 25 mm antenna keep-out end. |
| HW-SH005 | [SH005](SH005.md) | Rectangle | 150 x 100 | 4 | Reference only, not a build target. ESP32-C3 RF. |
| HW-SH006 | [Contact](SH006-contact.md) | Rectangle | 25 x 125 | 4 | SH014-width strip plus a 50 mm battery end (CR123A on board, 18650 or LiPo by connector) and a 25 mm antenna end. 869 MHz RF on a narrow board. |
| HW-SH007 | [Glass](SH007-glass.md) | Square | 50 x 50 | 2 | Base circuit plus one PDM mic held ≥ 15 mm from the buck. |
| HW-SH008 | [Expander](SH008-expander.md) | Rectangle | 100 x 50 | 2 | User limit 100 mm. 16 zone positions on the bottom edge, COMBUS and 12 V on the top edge. |
| HW-SH009 | [Atmo](SH009-atmo.md) | Round (user choice) | Ø75 (75 x 75) | 2 | 4–20 mA removed (Nov 2026). Base circuit, leak and contact inputs, and a slotted climate end about 59 mm from the buck fit in Ø75. |
| HW-SH010 | [Eye Dual](SH010-eye-dual.md) | Rectangle, portrait | 50 x 100 | 2 | PIR under the lens at the top, microwave below, base circuit at the bottom. |
| HW-SH011 | [Vector](SH011-vector.md) | Rectangle, portrait | RX 50 x 100. TX 50 x 100 | RX 2. TX 2 | RX on COMBUS. TX on battery + solar needs room for the cell holder and charger; same outline as RX. |
| HW-SH012 | [Eye Pro](SH012-eye-pro.md) | Round | Ø100 (100 x 100) | 4 | Ceiling and wall from one board; module faces out of the board face, tilt in the housing. 24 GHz module needs a solid ground. |
| HW-SH013 | [Flood](SH013-flood.md) | Square x 2, one unit | Control 100 x 100. LED 50 x 50 | Control 2. LED 1 (aluminium) | One housing, 5 W lamp. LED board bolted to the aluminium housing; `VLAMP` in its own section. |
| HW-SH014 | [Contact Plus](SH014-contact-plus.md) | Rectangle | 25 x 75 | 2 | Narrow frame housing: base circuit, reed, IMU, tamper in a 25 mm wide strip. |
