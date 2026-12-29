# Zephyr app template (`sentinel_common` smoke)

Minimal west application that pulls this repository as an out-of-tree module and
builds COMBUS + every portable driver against every `aderbtech,*` binding.

## Pin

| Item | Value |
|---|---|
| Zephyr | **v4.5.1** (`zephyr/REVISION`) |
| SDK | **1.0.1** |
| Boards | `native_sim` (required CI), `nucleo_u575zi_q` (STM32U5 cross) |

`fw-sentinel-master` floats on Zephyr `main` and needs **≥ 4.4** for ESP32-P4.
This template pins **v4.5.1**, a stable release that meets that floor.

## Build (recommended: Zephyr as west manifest)

```bash
# Once per machine
pip install -U west ninja
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.5.1 ~/zephyrproject
cd ~/zephyrproject
west update zephyr                  # + hal_stm32 cmsis cmsis_6 for STM32
west zephyr-export
west packages pip --install
export ZEPHYR_BASE=$PWD/zephyr
# Install Zephyr SDK 1.0.1 (host tools; add arm-zephyr-eabi for nucleo)

# From this repo (or set ZEPHYR_EXTRA_MODULES to an absolute path)
west build -b native_sim \
  -s /path/to/fw-sentinel-common-interface/templates/zephyr-app \
  -p always -- \
  -DZEPHYR_EXTRA_MODULES=/path/to/fw-sentinel-common-interface

# Run the smoke binary (prints SMOKE OK and exits)
./build/zephyr/zephyr.exe
```

### Cross (STM32U5)

```bash
west update hal_stm32 cmsis cmsis_6
west build -b nucleo_u575zi_q \
  -s /path/to/fw-sentinel-common-interface/templates/zephyr-app \
  -p always -- \
  -DZEPHYR_EXTRA_MODULES=/path/to/fw-sentinel-common-interface
```

### App-as-manifest

`west.yml` in this directory also works with `west init -l .` (pins Zephyr
v4.5.1 and pulls `fw-sentinel-common-interface` into `modules/lib/sentinel_common`).

## What the smoke checks

- COMBUS frame encode/decode + master/slave engine link
- SH009 Decided telemetry encode
- Every `aderbtech,*` DT node (bindings under `dts/bindings/`)
- Zephyr adapter symbols (`*_zephyr_bind` / bus ops)
- EOL classifier + status LED engine

On `native_sim`, I2C/SPI sensor nodes hang under `gpio-i2c` / `spi-bitbang`
(not the board’s `*-emul` controllers, which expect EMUL child devices). Full
sensor `*_init` I/O is skipped without silicon; DT + ops binders still run.
