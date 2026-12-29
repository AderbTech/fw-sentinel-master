# Sentinel nodes

Hardware index for the Sentinel boards through **HW-SH014**. **HW-SH013** is Flood.

## Which MCU

| Sensor | MCU | How the panel sees it |
| --- | --- | --- |
| A DEOL loop already describes it (reed, bought PIR, panic) | None. Purely analog. | Zone input on SH001 or SH008 |
| Needs a microcontroller, and one supervised loop is enough | **STM32U073** | Same zone input. The U073 drives the loop. It does not join COMBUS. |
| Needs more than one zone sample (several endpoints, telemetry, DSP, fusion) | **STM32U375** | COMBUS slave. Pin map: [STM32U375 pin map](STM32U375-PIN-MAP.md), from `FW-003-SENTINEL-NODE.ioc`. |

The U073 has no shared pin map yet. Those boards do not implement `CB_TX`, `CB_RX`, `CB_DE`, or `ADC_ADDR`.

**Decided (10 December 2026, B. van Breda; DEC-52):** the STM32U375 is the single node MCU for SH002–SH014; one chip type will be bulk-ordered, with one firmware codebase and one bootloader layout. **Flagged:** SH006 is an STM32WL33 radio part and SH003–SH005 are not COMBUS nodes, so the ruling applies to the COMBUS nodes; the U073 row above for single-loop sensors conflicts with it and stays until Brendan rules. **Open (OI-NOD-08):** flash size. The assessment recommends the 1 MB STM32U375CGU6Q over the 512 KB CEU6Q; the bootloader budget grows from 32 KB to 64 KB (MCUboot measured 43–50 KB).

Contact Plus is SH014. The next new number is HW-SH015.

## COMBUS nodes on the STM32U375 base

| Board | Page | Product |
| --- | --- | --- |
| HW-SH007 | [Glass](SH007-glass.md) | Acoustic glass-break |
| HW-SH008 | [Expander](SH008-expander.md) | 8-zone DEOL expander |
| HW-SH009 | [Atmo](SH009-atmo.md) | Environment |
| HW-SH010 | [Eye Dual](SH010-eye-dual.md) | PIR + microwave, antimask |
| HW-SH011 | [Vector](SH011-vector.md) | Dual-beam |
| HW-SH012 | [Eye Pro](SH012-eye-pro.md) | 24 GHz occupancy |
| HW-SH013 | [Flood](SH013-flood.md) | Flood lamp, PIR + mmWave |
| HW-SH014 | [Contact Plus](SH014-contact-plus.md) | Reed + shock + tilt |

`ALERT` is the shared sensor-interrupt pin. `USER` is the user button. `TAMPER` is the case tamper. COMBUS TX, RX, and driver-enable are LPUART1.

## Other Sentinel hardware

| Board | Page | Product | MCU |
| --- | --- | --- | --- |
| HW-SH001 | [Panel](SH001-panel.md) | 8-zone panel + expansion | Panel MCU |
| HW-SH002 | [Keypad](SH002-keypad.md) | Keypad (Halo) | Keypad MCU |
| HW-SH003 | [Display](SH003-display.md) | Display panel | Display MCU |
| HW-SH004 | [Control center](SH004-control-center.md) | Control center / WL docs | — |
| HW-SH005 | [SH005](SH005.md) | Earlier panel schematic set | STM32 + ESP32-C3 |
| HW-SH006 | [Contact](SH006-contact.md) | Wireless reed + shock + tilt | STM32WL33 |

SH006 stays the wireless contact. Wired Contact Plus is SH014.

## Building the boards

Every board page has a **Build: PCB and mechanical** section: outline, mounting holes, terminals, placement rules, tamper, enclosure, and a build checklist.

The shared rules are in the [PCB form factor standard](PCB-FORM-FACTOR.md). PCB outlines are on a 25 mm grid, minimum 25 mm, in 50 mm steps where the module allows. Boards are 2 layers unless a page gives a reason for 4. All eight COMBUS nodes reuse one STM32U375 base schematic block; each board re-routes its layout. That page has the size table for every board. Sizes, holes, and layer counts are Proposed until confirmed.
