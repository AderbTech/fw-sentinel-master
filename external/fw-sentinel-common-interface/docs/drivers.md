# Drivers

Portable C11 cores under [`include/sentinel/drivers/`](../include/sentinel/drivers/)
and [`src/drivers/`](../src/drivers/). All I/O goes through
[`bus_ops.h`](../include/sentinel/drivers/bus_ops.h) function pointers.

Zephyr: enable via `CONFIG_SENTINEL_DRV_*` (see [getting-started.md](getting-started.md));
adapters live in [`zephyr/adapters/`](../zephyr/adapters/). Devicetree bindings:
[`dts/bindings/`](../dts/bindings/).

Bare metal: implement `sentinel_i2c_ops_t` / `sentinel_spi_ops_t` / … from HAL
and pass them into `*_init`.

---

## Bus ops

| Ops type | Methods |
|---|---|
| `sentinel_i2c_ops_t` | `write`, `read`, `write_read` + `ctx` |
| `sentinel_spi_ops_t` | `transceive`, `write`, `cs_set` |
| `sentinel_uart_ops_t` | `write`, `read` (timeout) |
| `sentinel_gpio_ops_t` | `set`, `get` |
| `sentinel_time_ops_t` | `millis`, `delay_ms` |

Return `0` on success; negative values propagate as driver errors.

---

## AHT20 — temperature & humidity

| | |
|---|---|
| Header | [`aht20.h`](../include/sentinel/drivers/aht20.h) |
| Bus | I2C **0x38** |
| Kconfig | `CONFIG_SENTINEL_DRV_AHT20` |
| Binding | `aderbtech,aht20` |
| Units | `temp_c10` 0.1 °C; `rh_10` 0.1 %RH |

```c
aht20_dev_t dev;
aht20_init(&dev, &i2c_ops, &time_ops, AHT20_I2C_ADDR);
aht20_sample_t s;
aht20_measure(&dev, &s);   /* trigger + ~80 ms wait + read */
```

Also: `aht20_trigger` / `aht20_read` for split timing. Used on SH009 Atmo.

---

## ENS160 — IAQ

| | |
|---|---|
| Header | [`ens160.h`](../include/sentinel/drivers/ens160.h) |
| Bus | I2C **0x52** or **0x53** |
| Kconfig | `CONFIG_SENTINEL_DRV_ENS160` |
| Binding | `aderbtech,ens160` |
| Units | AQI 1–5; TVOC ppb; eCO2 ppm |

```c
ens160_init(&dev, &i2c_ops, &time_ops, ENS160_I2C_ADDR_LOW);
ens160_set_env(&dev, temp_c100, rh_100);  /* compensation from AHT20 */
ens160_sample_t s;
ens160_read(&dev, &s);
```

Part: ENS160-BGLM on HW-SH009 KiCad BOM.

---

## SPL07-003 — barometric pressure

| | |
|---|---|
| Header | [`spl07.h`](../include/sentinel/drivers/spl07.h) |
| Bus | I2C **0x76** or **0x77** |
| Kconfig | `CONFIG_SENTINEL_DRV_SPL07` |
| Binding | `aderbtech,spl07-003` |
| Units | `pressure_pa`; `temp_c10` 0.1 °C |

```c
spl07_init(&dev, &i2c_ops, &time_ops, SPL07_I2C_ADDR_LOW);
/* loads PROM coefficients into c0…c30 */
spl07_sample_t s;
spl07_measure(&dev, &s);
```

Feeds SH009 telem D8–D10 (u24 Pa).

---

## VEML7700 — ambient light

| | |
|---|---|
| Header | [`veml7700.h`](../include/sentinel/drivers/veml7700.h) |
| Bus | I2C **0x10** |
| Kconfig | `CONFIG_SENTINEL_DRV_VEML7700` |
| Binding | `aderbtech,veml7700` |
| Units | integer lux (`uint32_t`) |

```c
veml7700_init(&dev, &i2c_ops, &time_ops, VEML7700_I2C_ADDR);
veml7700_sample_t s;
veml7700_read(&dev, &s);
```

Part: VEML7700-TR. SH009 telem D11–D13 (u24 lux).

---

## ICS-43434 — I2S MEMS microphone

| | |
|---|---|
| Header | [`ics43434.h`](../include/sentinel/drivers/ics43434.h) |
| Bus | Host supplies PCM (I2S DMA); core is buffer math |
| Kconfig | `CONFIG_SENTINEL_DRV_ICS43434` |
| Binding | `aderbtech,ics43434` |
| Units | 0.1 dB SPL |

Calibration (DEC-154):

```
sound_dB10 = gain_q88 * raw_dB10 / 256 + offset_dB10
```

`gain_q88 = 0x0100` → gain 1.0. Stored in COMBUS config at
`COMBUS_CFG_OFF_SOUND_CAL` (offset 16).

```c
ics43434_dev_t mic;
ics43434_init(&mic);
ics43434_set_cal(&mic, offset_dB10, gain_q88);
uint16_t db10;
ics43434_rms_dB10(&mic, samples, count, &db10);
```

Samples: signed 24-bit PCM packed in `int32_t` (sign-extended). SH009 telem
D14–D15.

---

## ST7735 — SPI TFT

| | |
|---|---|
| Header | [`st7735.h`](../include/sentinel/drivers/st7735.h) |
| Bus | SPI + DC GPIO (+ optional RST) |
| Kconfig | `CONFIG_SENTINEL_DRV_ST7735` |
| Binding | `aderbtech,st7735` |

```c
st7735_init(&dev, &spi, &dc, &rst, &time, width, height);
st7735_fill(&dev, rgb565);
st7735_draw_string(&dev, x, y, "OK", fg, bg);  /* 5×7 glyphs */
```

Status display on SH009 Atmo.

---

## EOL zone — 8-zone ADC classifier (SH008)

| | |
|---|---|
| Header | [`eol_zone.h`](../include/sentinel/drivers/eol_zone.h) |
| Bus | Application supplies millivolts (ADC) |
| Kconfig | `CONFIG_SENTINEL_DRV_EOL_ZONE` |

Default thresholds (SEN-HW-008 Proposed, 3.3 V rail):

| Region | mV |
|---|---|
| SHORT | &lt; 500 |
| ALARM | &lt; 1500 |
| NORMAL | &lt; 2650 |
| OPEN | ≥ 2650 |

Default debounce 300 ms.

```c
eol_zone_bank_t bank;
eol_zone_init(&bank);
eol_zone_update(&bank, idx, mv, now_ms);
uint8_t alarms = eol_zone_alarm_mask(&bank);
bool fault = eol_zone_any_supervision_fault(&bank);
```

States: `NORMAL`, `ALARM`, `SHORT`, `OPEN`. Pack alarm bits into SH008 telem D3.

---

## RS-485 transport

| | |
|---|---|
| Header | [`rs485_transport.h`](../include/sentinel/drivers/rs485_transport.h) |
| Bus | UART + DE GPIO |
| Kconfig | `CONFIG_SENTINEL_DRV_RS485` |
| Timeout | 15 ms default (`COMBUS_REPLY_TIMEOUT_MS`) |

```c
rs485_transport_t bus;
rs485_init(&bus, &uart_ops, &de_gpio, &time_ops);
rs485_tx(&bus, frame, len);   /* DE high → TX → DE low */
rs485_rx(&bus, buf, cap);
if (rs485_rx_timed_out(&bus)) { /* … */ }
```

Wire into `combus_master_transport_t` or the slave RX path. Zephyr adapter:
`rs485_zephyr.c`.

---

## Status LEDs

| | |
|---|---|
| Header | [`status_led.h`](../include/sentinel/drivers/status_led.h) |
| Bus | 5× GPIO LEDs + USER_BTN |
| Kconfig | `CONFIG_SENTINEL_DRV_STATUS_LED` |

LEDs: RUN, LINK, ACT, CONFIG, FAULT. Patterns: OFF, ON, BLINK_SLOW (1 Hz),
BLINK_FAST (4 Hz), PULSE (100 ms).

```c
status_led_init(&eng, leds, &user_btn, &time_ops);
status_led_set(&eng, STATUS_LED_LINK, STATUS_LED_BLINK_SLOW);
/* call every 10–50 ms */
status_led_tick(&eng);
if (status_led_factory_reset_held(&eng)) { /* 5 s hold, edge-triggered */ }
```

USER_BTN assumed active-low; factory-reset hold default 5000 ms.

---

## Zephyr wiring checklist

1. `CONFIG_SENTINEL_DRV_<NAME>=y` in `prj.conf`
2. Enable bus subsystem (`CONFIG_I2C`, `CONFIG_SPI`, `CONFIG_SERIAL`, `CONFIG_GPIO`)
3. Add a DT node with the matching `compatible = "aderbtech,…"`
4. Include the portable header; use the Zephyr adapter helpers from
   `zephyr/adapters/` (or call the core with ops filled by `zephyr_bus`)

## Bare-metal wiring checklist

1. Link `AderbTech::sentinel_drivers` (or the umbrella)
2. Fill ops structs from HAL (I2C/SPI/UART/GPIO + systick delay)
3. Call `*_init` with the 7-bit I2C address from the tables above
4. Map samples into `sentinel_sh009_telemetry_t` (or other node structs) before
   `GET_TELEMETRY` encode
