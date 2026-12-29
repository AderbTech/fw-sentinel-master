# fw-sentinel-common-interface

Dual-mode shared library for the Sentinel hardware platform:

- **Zephyr out-of-tree module** (`sentinel_common`) for ESP32-P4 master and STM32U375 Zephyr COMBUS nodes
- **Standalone C11 CMake library** for bare-metal STM32U375 (`FW-SENTINEL-ZONE`, `FW-SENTINEL-ATMO`) and host unit tests
- **Golden COMBUS Rev 0.9 wire vectors** (`test_vectors/combus_v09.json`) shared with Sentinel Workbench Dart tests

Implements [SEN-PRO-001](https://github.com/AderbTech) Rev 0.9 (DEC-68/71 unencrypted frames, DEC-61 serial-number addressing).

## Documentation

Library guides, architecture, and a Rev 0.9 DRAFT spec snapshot:
**[docs/README.md](docs/README.md)**.

## Layout

```
include/sentinel/          Portable public headers (combus_*, product, nodes, drivers)
include/sentinel/nodes/    Per-product types SH001–SH014 + telem dispatcher
src/combus/                Frame codec, CRC, master, slave, legacy SH008/SH009 telem
src/nodes/                 Product registry + encode/decode + dispatcher
src/drivers/               Pure C11 sensor/device cores (bus ops)
zephyr/module.yml          West module declaration
zephyr/adapters/           Zephyr i2c/spi/uart/gpio → bus-ops shims
dts/bindings/              aderbtech,* YAML bindings
test_vectors/              Golden JSON contract (C + Dart)
test/host/                 Host CTest suite (mock buses)
templates/                 Zephyr west app + bare-metal FetchContent snippet
```

## Node data types (SH001–SH014)

Headers: `sentinel/product.h`, `sentinel/nodes.h` (or `sentinel/sentinel_node_types.h`), plus `sentinel/nodes/sh00x.h`.

Unified API:

```c
sentinel_node_telemetry_t t;
sentinel_telemetry_decode(SENTINEL_PRODUCT_SH009, buf, len, &t);
sentinel_telemetry_encode(SENTINEL_PRODUCT_SH009, &t, out, cap);
```

| ID | Product | Header | Link | Telem len | Layout | Notes |
|---|---|---|---|---|---|---|
| SH001 | Main controller | `nodes/sh001.h` | Host | — | none | Panel status/config for Workbench |
| SH002 | Keypad (Halo) | `nodes/sh002.h` | COMBUS | 20 | **DRAFT** | Key/UI payload; DEC-48 node |
| SH003 | Display | `nodes/sh003.h` | TBD | — | none | Phase 3; not COMBUS |
| SH004 | Control center | `nodes/sh004.h` | WL | — | none | WL host; Phase 3 |
| SH005 | Earlier panel | `nodes/sh005.h` | none | — | none | Reference only |
| SH006 | Contact (WL) | `nodes/sh006.h` | WL | — | none | Sensing twin of SH014 |
| SH007 | Glass | `nodes/sh007.h` | COMBUS | 20 | **DRAFT** | Break / walk-test / tamper |
| SH008 | Expander | `nodes/sh008.h` | COMBUS | 20 | **DRAFT** | D0–D3 STATUS/FAULT/EV_SEQ/zones |
| SH009 | Atmo | `nodes/sh009.h` | COMBUS | 20 | **Decided** | DEC-58/59 climate + sound |
| SH010 | Eye Dual | `nodes/sh010.h` | COMBUS | 20 | **DRAFT** | PIR+MW + walk-test levels |
| SH011 | Vector | `nodes/sh011.h` | COMBUS | 20 | **DRAFT** | Beam + alignment_q |
| SH012 | Eye Pro | `nodes/sh012.h` | COMBUS | 20 | **DRAFT** | Occupancy confidence/dir |
| SH013 | Flood | `nodes/sh013.h` | COMBUS | 20 | **DRAFT** | Header+EP; no blob rev1 |
| SH014 | Contact Plus | `nodes/sh014.h` | COMBUS | 20 | **DRAFT** | Reed/shock/tilt endpoints |

All COMBUS GET_TELEMETRY payloads use the DEC-59 common header (`D0 STATUS`, `D1 FAULT`, `D2 EV_SEQ`) and stay within the Rev 0.9 20/24-octet data budget. Fields marked **DRAFT** have no DEC-locked offsets yet.

## Consume in Zephyr (west)

Pinned Zephyr: **v4.5.1** ([`zephyr/REVISION`](zephyr/REVISION); ESP32-P4 needs ≥ 4.4).

```bash
west build -b native_sim \
  -s templates/zephyr-app -p always -- \
  -DZEPHYR_EXTRA_MODULES=$PWD
./build/zephyr/zephyr.exe   # SMOKE OK
```

```kconfig
# prj.conf — minimal node image
CONFIG_SENTINEL_COMMON=y
CONFIG_SENTINEL_COMBUS=y
CONFIG_SENTINEL_COMBUS_SLAVE=y
CONFIG_SENTINEL_DRV_AHT20=y
CONFIG_SENTINEL_DRV_RS485=y
```

See [`templates/zephyr-app/`](templates/zephyr-app/) and [docs/getting-started.md](docs/getting-started.md).

## Consume in bare-metal CMake (STM32U375)

```cmake
include(FetchContent)
FetchContent_Declare(
  sentinel_common
  GIT_REPOSITORY https://github.com/AderbTech/fw-sentinel-common-interface.git
  GIT_TAG main)
FetchContent_MakeAvailable(sentinel_common)

target_link_libraries(your_fw PRIVATE AderbTech::sentinel_common)
# or: AderbTech::sentinel_combus / AderbTech::sentinel_drivers
```

Full snippet: `templates/stm32-baremetal/CMakeLists.txt.snippet`.

## Golden vectors (Workbench / Dart)

```
test_vectors/combus_v09.json
```

Deterministic hex frames for CRC-16/CCITT-FALSE, `POLL`, `IDENTIFY` (addr 3), `SET_CONFIG`, `GET_TELEMETRY` (SH008/SH009 decided + SH002/SH007/SH010–SH014 draft), `LOCATE`, and `NACK`. Host CTest loads this file so C firmware and Dart share one contract.

## Host build & test

```bash
cmake -S . -B build -DSENTINEL_WERROR=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## COMBUS Rev 0.9 (summary)

| Field | Value |
|---|---|
| Sync | `A5 58` |
| ADDR | 16-bit little-endian |
| CMD | bit 7 = reply direction |
| Payload | 0–24 octets, **no seal** (DEC-68/71) |
| CRC | CRC-16/CCITT-FALSE, LE, over header+payload |
| Max frame | 32 octets |
| Unenrolled | address **3**; assigned addresses **≥ 10** |
| SH009 telem | D0 STATUS … D14–15 sound 0.1 dB SPL (20 octets) |

## Drivers (HW-SH008 / HW-SH009 BOM)

| Driver | Bus | Notes |
|---|---|---|
| AHT20 | I2C `0x38` | Temp / RH |
| ENS160 | I2C `0x52`/`0x53` | IAQ / AQI / TVOC / eCO2 |
| SPL07-003 | I2C `0x76`/`0x77` | Pressure (Pa) |
| VEML7700 | I2C `0x10` | Lux |
| ICS-43434 | I2S PCM | RMS → 0.1 dB SPL + DEC-154 cal |
| ST7735 | SPI | TFT + text helper |
| eol_zone | ADC mV | 8-zone SEOL/DEOL classifier |
| rs485_transport | UART + DE | 15 ms timeout tracking |
| status_led | GPIO | RUN/LINK/ACT/CONFIG/FAULT + USER hold |

Each driver is a portable C11 core using `sentinel_*_ops_t` function pointers; Zephyr adapters in `zephyr/adapters/` bind `*_dt_spec` devices.

## License

MIT — see [LICENSE](LICENSE).
