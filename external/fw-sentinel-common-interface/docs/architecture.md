# Architecture

`fw-sentinel-common-interface` is a dual-mode C11 library: the same sources build
as a Zephyr out-of-tree module or as a standalone CMake static library.

## Dual-mode build

The root [`CMakeLists.txt`](../CMakeLists.txt) branches on `ZEPHYR_BASE`:

| Mode | Trigger | Output |
|---|---|---|
| Zephyr module | `ZEPHYR_BASE` defined (west build) | `zephyr_library_named(sentinel_common)` |
| Standalone | no `ZEPHYR_BASE` | `sentinel_combus`, `sentinel_drivers`, umbrella `sentinel_common` |

Zephyr mode gates sources with Kconfig (`CONFIG_SENTINEL_*`). Standalone mode
always compiles the COMBUS core and all portable driver cores; consumers link
`AderbTech::sentinel_common` (or the individual targets).

West discovers the module via [`zephyr/module.yml`](../zephyr/module.yml)
(`name: sentinel_common`, `dts_root`, Kconfig root).

## Layering

```
┌─────────────────────────────────────────────────────────────┐
│  Application (SH001 master / SH00x node / Workbench host)   │
├─────────────────────────────────────────────────────────────┤
│  Zephyr adapters (zephyr/adapters/*)  — optional            │
│    i2c/spi/uart/gpio_dt_spec → sentinel_*_ops_t             │
├─────────────────────────────────────────────────────────────┤
│  Portable driver cores (src/drivers/*)                      │
│    AHT20, ENS160, SPL07, VEML7700, ICS-43434, ST7735, …     │
│    via bus_ops.h function pointers                          │
├─────────────────────────────────────────────────────────────┤
│  Node portfolio (src/nodes/*)                               │
│    product registry, per-SH encode/decode, telem dispatcher │
├─────────────────────────────────────────────────────────────┤
│  COMBUS core (src/combus/*)                                 │
│    CRC → frame → codec → master / slave engines             │
└─────────────────────────────────────────────────────────────┘
```

### COMBUS core

| Unit | Header | Role |
|---|---|---|
| CRC | [`combus_crc.h`](../include/sentinel/combus_crc.h) | CRC-16/CCITT-FALSE |
| Frame | [`combus_frame.h`](../include/sentinel/combus_frame.h) | Encode / decode / byte collector |
| Codec | [`combus_codec.h`](../include/sentinel/combus_codec.h) | LE helpers + POLL/IDENTIFY/… payloads |
| Master | [`combus_master.h`](../include/sentinel/combus_master.h) | Transact, poll, enrol |
| Slave | [`combus_slave.h`](../include/sentinel/combus_slave.h) | Feed octets, dispatch ops |
| Legacy telem | [`combus_telemetry.h`](../include/sentinel/combus_telemetry.h) | Flat SH008/SH009 structs (compat) |

### Portable driver cores

Drivers never call Zephyr or STM32 HAL directly. They take
[`sentinel_*_ops_t`](../include/sentinel/drivers/bus_ops.h) pointers
(`i2c`, `spi`, `uart`, `gpio`, `time`). Host CTest supplies mock ops; bare-metal
fills them from HAL; Zephyr adapters wrap `*_dt_spec`.

### Zephyr adapters

Under [`zephyr/adapters/`](../zephyr/adapters/): `zephyr_bus.c` plus per-driver
shims (`aht20_zephyr.c`, `rs485_zephyr.c`, …). Compiled only when the matching
`CONFIG_SENTINEL_DRV_*` is enabled.

### Devicetree bindings

YAML under [`dts/bindings/`](../dts/bindings/):

- `serial/aderbtech,sentinel-combus.yaml`
- `sensor/aderbtech,{aht20,ens160,spl07-003,veml7700,ics43434}.yaml`
- `display/aderbtech,st7735.yaml`

Compatible strings use the `aderbtech,` vendor prefix.

## Public include tree

```
include/sentinel/
  sentinel.h              Umbrella (combus + product + nodes + drivers)
  combus_*.h              Protocol
  product.h               SH001–SH015 registry
  nodes.h / nodes/*.h     Per-product types + telemetry union
  drivers/*.h             Portable device APIs
```

## Design invariants

1. **No seal** — Rev 0.9 payloads are plaintext (DEC-68/71); max data 24 octets.
2. **Shared golden vectors** — `test_vectors/combus_v09.json` is the C ↔ Dart contract.
3. **DEC-59 header** — every COMBUS GET_TELEMETRY body starts with STATUS / FAULT / EV_SEQ.
4. **Layout maturity** — only SH009 is `SENTINEL_LAYOUT_DECIDED`; other slave layouts are DRAFT under the 20-octet budget.
