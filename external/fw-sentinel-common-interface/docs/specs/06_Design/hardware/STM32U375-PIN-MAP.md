# STM32U375 sentinel node pin map

**MCU:** STM32U375CEUxQ, UFQFPN48, SMPS (`xQ`)
**Source:** [`FW-003-SENTINEL-NODE.ioc`](../../../Firmware/FW-003-SENTINEL-NODE/FW-003-SENTINEL-NODE.ioc)
**Status:** Base freeze from that CubeMX project
**Date:** 2026-10-14

This map is the COMBUS class only (SH007, SH008, SH009, SH010, SH011, SH012, SH013, SH014). A simpler sensor that needs a microcontroller but only has to close one supervised loop uses an **STM32U073** and does not implement these nets. A sensor a DEOL loop already describes has no microcontroller at all.

Every COMBUS node keeps the green nets below. Gray pins in the CubeMX view are the per-product pool. A node page may claim them. It may not move a green net.

## Base rules

| Net | Pin | Use |
| --- | --- | --- |
| `ALERT` | PB15 | Sensor interrupt. IMU, PIR, microwave, antimask, and any other device INT wire here. `PWR_WKUP7`, so the line can wake the core from Stop. |
| `USER` | PB8 | User button. Commissioning and walk-test. `PWR_WKUP5`. |
| `TAMPER` | PC13 | Case tamper. Cover switch and wall-removal plunger in series. Open circuit is tamper. `PWR_WKUP2`. |
| `CB_TX` | PA9 | COMBUS transmit. `LPUART1_TX`. |
| `CB_RX` | PA10 | COMBUS receive. `LPUART1_RX`. |
| `CB_DE` | PB1 | COMBUS driver enable. `LPUART1_DE` (RS-485 hardware flow control). |

LPUART1 is clocked from HSI (16 MHz), so the receiver can stay up while the core is stopped. Drive `CB_DE` only for the reply. The RS-485 PHY is the SP3485-class transceiver already used on the panel bus: A/B are `RS485_P` / `RS485_N`, plus `GND` and `VCOM`.

`TAMPER` and `USER` do not share `ALERT`. A sensor INT must not be wired onto the case tamper or the button.

## Package pinout

Pin 1 is `VBAT`, top of the left side. Count down the left side, across the bottom left to right, up the right side, then across the top right to left. This is the UFQFPN48 SMPS pinout (datasheet figure for UFQFPN48_SMPS). Pin 25 is `VDD` on this package. The non-SMPS 48-pin part has `PB12` there; this `xQ` part does not bond `PB12`.

### Left side, top to bottom

| Pin | GPIO | Net | CubeMX signal |
| --- | --- | --- | --- |
| 1 | — | `VBAT` | Battery backup |
| 2 | PC13 | `TAMPER` | `PWR_WKUP2` |
| 3 | PC14 | `RCC_OSC32_IN` | LSE |
| 4 | PC15 | `RCC_OSC32_OUT` | LSE |
| 5 | PH0 | `LED_SYS` | GPIO output |
| 6 | PH1 | `LED_ALARM` | GPIO output |
| 7 | — | `NRST` | Reset |
| 8 | — | `VSSA` | Analog ground |
| 9 | — | `VDDA` | Analog supply |
| 10 | PA0 | `ADC_ADDR` | `ADC1_IN3` |
| 11 | PA1 | `ADC_Z1` | `ADC1_IN4` |
| 12 | PA2 | — | Spare. `ADC1_IN5` |

### Bottom, left to right

| Pin | GPIO | Net | CubeMX signal |
| --- | --- | --- | --- |
| 13 | PA3 | — | Spare. `ADC1_IN6` |
| 14 | PA4 | — | Spare. `ADC1_IN7` / `ADC2_IN3` |
| 15 | PA5 | — | Spare. `ADC1_IN8` / `ADC2_IN4` |
| 16 | PA6 | — | Spare. `ADC1_IN9` / `ADC2_IN5` |
| 17 | PA7 | — | Spare. `ADC1_IN10` / `ADC2_IN6` |
| 18 | PB0 | — | Spare. `ADC1_IN13` / `ADC2_IN9` |
| 19 | PB1 | `CB_DE` | `LPUART1_DE` |
| 20 | — | `VLXSMPS` | SMPS switch |
| 21 | — | `VDDSMPS` | SMPS supply |
| 22 | — | `VSSSMPS` | SMPS ground |
| 23 | — | `VDD11` | 1.1 V core, SMPS output filter |
| 24 | — | `VSS` | Ground |

### Right side, top to bottom

| Pin | GPIO | Net | CubeMX signal |
| --- | --- | --- | --- |
| 36 | — | `VDD` | Supply |
| 35 | — | `VSS` | Ground |
| 34 | PA13 | `DEBUG_JTMS-SWDIO` | SWD data |
| 33 | PA12 | `USB_DP` | USB FS D+ |
| 32 | PA11 | `USB_DM` | USB FS D− |
| 31 | PA10 | `CB_RX` | `LPUART1_RX` |
| 30 | PA9 | `CB_TX` | `LPUART1_TX` |
| 29 | PA8 | `LED_STAT` | `TIM1_CH1` |
| 28 | PB15 | `ALERT` | `PWR_WKUP7` |
| 27 | PB14 | — | Spare |
| 26 | PB13 | — | Spare |
| 25 | — | `VDD` | Supply |

### Top, left to right

| Pin | GPIO | Net | CubeMX signal |
| --- | --- | --- | --- |
| 48 | — | `VDD` | Supply |
| 47 | — | `VSS` | Ground |
| 46 | — | `VDD11` | 1.1 V core |
| 45 | PB8 | `USER` | `PWR_WKUP5` |
| 44 | PH3 | — | Spare. `PH3-BOOT0` |
| 43 | PB7 | — | Spare. `I2C1_SDA`, `USART1_RX` |
| 42 | PB6 | — | Spare. `I2C1_SCL`, `USART1_TX` |
| 41 | PB5 | — | Spare. `SPI1_MOSI` |
| 40 | PB4 | — | Spare. `ADF1_SDI0`, `SPI1_MISO` |
| 39 | PB3 | — | Spare. `ADF1_CCK0`, `SPI1_SCK`, `I2C1_SDA` |
| 38 | PA15 | — | Spare. `SPI1_NSS` |
| 37 | PA14 | `DEBUG_JTCK-SWCLK` | SWD clock |

## Assigned functions

| Net | Role |
| --- | --- |
| `ADC_ADDR` | Node address. One analog channel (`ADC1_IN3`). **Superseded (10 December 2026, 8:07, Brendan; DEC-44):** each node has a 5-bit DIP (tap) switch and its address is the device type base plus the switch value. The resistor ladder on this pin is dropped. How the switch is read (five GPIOs from the spare pool, or this ADC pin) is open (OI-NOD-07); keep PA0 reserved until it is decided. Pin budget (chip check, 10 December 2026): SH008 uses 12 of the 16 spare pins, so five DIP GPIOs would leave none on that board. |
| `ADC_Z1` | Analog input reserved as zone 1. SH008 uses it as DEOL zone 1. Other nodes leave it free or use it as a single analog sense. |
| `LED_SYS` | System LED. GPIO on PH0. PH0 is the HSE pin; this board has no HSE crystal. |
| `LED_ALARM` | Alarm LED. GPIO on PH1. |
| `LED_STAT` | Status LED. PWM from `TIM1_CH1`. |
| `USB_DP` / `USB_DM` | USB full-speed device. The IOC enables USBX CDC ACM and DFU. This is the service port, not COMBUS. |
| `RCC_OSC32_IN` / `OUT` | 32.768 kHz LSE. RTC runs from LSE, with clock security enabled. |

SMPS passives follow the STM32U375 `xQ` reference: inductor from `VLXSMPS` to `VDD11`, input on `VDDSMPS`, ground on `VSSSMPS`.

## Spare pool

These pins are free on the base. Product pages claim what they need.

| GPIO | Useful alternates on this package |
| --- | --- |
| PA2 | `ADC1_IN5`, `LPUART1_TX` (do not move COMBUS), `TIM2_CH3` |
| PA3 | `ADC1_IN6`, `LPUART1_RX` (do not move COMBUS), `TIM2_CH4` |
| PA4 | `ADC1_IN7`, `ADC2_IN3`, `SPI1_NSS` |
| PA5 | `ADC1_IN8`, `ADC2_IN4`, `SPI1_SCK` |
| PA6 | `ADC1_IN9`, `ADC2_IN5`, `I2C2_SDA`, `SPI1_MISO` |
| PA7 | `ADC1_IN10`, `ADC2_IN6`, `I2C3_SCL`, `SPI1_MOSI` |
| PB0 | `ADC1_IN13`, `ADC2_IN9`, `SPI1_NSS` |
| PB13 | `I2C2_SCL`, `SPI2_SCK` |
| PB14 | `I2C2_SDA`, `SPI2_MISO` |
| PB3 | **`ADF1_CCK0`** (PDM clock). Also `SPI1_SCK`. JTDO if trace is fitted. |
| PB4 | **`ADF1_SDI0`** (PDM data). Also `SPI1_MISO`. NJTRST if trace is fitted. |
| PB5 | `SPI1_MOSI` |
| PB6 | `I2C1_SCL`, `USART1_TX` |
| PB7 | `I2C1_SDA`, `USART1_RX` |
| PA15 | `SPI1_NSS` |
| PH3 | `BOOT0`. Leave as the boot pin unless a product has no other GPIO left. |

ADC1 inputs still free, in zone order for the expander: **PA2, PA3, PA4, PA5, PA6, PA7, PB0**. With `ADC_Z1` (PA1) that is eight zones. See [SH008](SH008-expander.md).

On this 48-pin SMPS package the audio digital filter is bonded only to **PB3 (`ADF1_CCK0`)** and **PB4 (`ADF1_SDI0`)**. Glass uses that pair. See [SH007](SH007-glass.md).

The open I2C1 pair is **PB6 (`SCL`)** and **PB7 (`SDA`)**. Node pages that need a sensor bus use it before taking a second controller.

## Clock and wake (from the IOC)

- SYSCLK 96 MHz from MSIS. No HSE.
- LPUART1 from HSI.
- USB from HSI48.
- RTC from LSE.
- IWDG, RTC, GPDMA1 channels 0–3, TIM1, TIM6, and TIM7 are enabled.
- Wake lines on the base: `TAMPER` (WKUP2), `USER` (WKUP5), `ALERT` (WKUP7).

## Physical base block

The nets on this page form one reusable schematic block (MCU, SMPS, LSE, RS-485 PHY, `VCOM` to 3.3 V buck, SWD, USB) that every COMBUS node copies unchanged. Each board re-routes the layout in a base zone of about 25 x 25 mm. Placement rules, layer counts, and the COMBUS terminal pin order are in the [PCB form factor standard](PCB-FORM-FACTOR.md). That layout guidance is Proposed.
