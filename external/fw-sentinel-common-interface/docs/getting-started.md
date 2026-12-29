# Getting started

Two consumption paths share the same sources: Zephyr `west` and bare-metal /
host CMake.

## Prerequisites

- CMake ≥ 3.20, Ninja (or Make), a C11 compiler (`gcc` / `clang`)
- For Zephyr: [west](https://docs.zephyrproject.org/latest/develop/west/index.html),
  **Zephyr SDK 1.0.1**, and the pinned tree in [`zephyr/REVISION`](../zephyr/REVISION)
  (**v4.5.1** — ESP32-P4 needs ≥ 4.4; `fw-sentinel-master` floats on `main`)
- For host tests only: no Zephyr required

## Host build (verify the library)

From the repository root:

```bash
cmake -S . -B build -G Ninja \
  -DSENTINEL_BUILD_TESTS=ON \
  -DSENTINEL_WERROR=ON \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

This builds `sentinel_combus` + `sentinel_drivers` and runs the host CTest suite
(CRC, frames, loopback, telemetry, golden JSON, drivers, node types).

CMake options (standalone mode):

| Option | Default | Meaning |
|---|---|---|
| `SENTINEL_BUILD_TESTS` | ON when top-level | Build `test/host` |
| `SENTINEL_WERROR` | ON | `-Werror` |

## Zephyr: real `west build`

Use the smoke app under [`templates/zephyr-app/`](../templates/zephyr-app/)
(see also its [README](../templates/zephyr-app/README.md)).

### One-time workspace (matches CI)

```bash
pip install -U west ninja
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.5.1 ~/zephyrproject
cd ~/zephyrproject
west update zephyr
# For STM32 cross-builds also:
#   west update hal_stm32 cmsis cmsis_6
west zephyr-export
west packages pip --install
export ZEPHYR_BASE=$PWD/zephyr
# Install Zephyr SDK 1.0.1 (host tools; add arm-zephyr-eabi for nucleo)
```

### native_sim (required CI path)

```bash
west build -b native_sim \
  -s /path/to/fw-sentinel-common-interface/templates/zephyr-app \
  -p always -- \
  -DZEPHYR_EXTRA_MODULES=/path/to/fw-sentinel-common-interface

./build/zephyr/zephyr.exe   # prints SMOKE OK and exits
```

The overlay
[`boards/native_sim.overlay`](../templates/zephyr-app/boards/native_sim.overlay)
instantiates every `aderbtech,*` binding (COMBUS, AHT20, ENS160, SPL07-003,
VEML7700, ICS-43434, ST7735) so EDT validates the YAML and adapters compile.
Sensors hang under `gpio-i2c` / `spi-bitbang` (not the board `*-emul`
controllers, which expect EMUL child devices).

### STM32 cross (`nucleo_u575zi_q`)

```bash
west update hal_stm32 cmsis cmsis_6
west build -b nucleo_u575zi_q \
  -s /path/to/fw-sentinel-common-interface/templates/zephyr-app \
  -p always -- \
  -DZEPHYR_EXTRA_MODULES=/path/to/fw-sentinel-common-interface
```

### Add the module to an existing manifest

```yaml
# west.yml (excerpt)
manifest:
  remotes:
    - name: aderbtech
      url-base: https://github.com/AderbTech
  projects:
    - name: fw-sentinel-common-interface
      remote: aderbtech
      revision: main   # or a tag / branch
      path: modules/lib/sentinel_common
```

Or pass `-DZEPHYR_EXTRA_MODULES=/path/to/fw-sentinel-common-interface` without
listing the project in west.yml (what CI does).

Minimal product `prj.conf`:

```kconfig
CONFIG_SENTINEL_COMMON=y
CONFIG_SENTINEL_COMBUS=y
CONFIG_SENTINEL_COMBUS_SLAVE=y
CONFIG_SENTINEL_DRV_AHT20=y
CONFIG_SENTINEL_DRV_RS485=y

CONFIG_I2C=y
CONFIG_GPIO=y
CONFIG_SERIAL=y
```

The smoke template enables **master + slave + every driver** — see
[`templates/zephyr-app/prj.conf`](../templates/zephyr-app/prj.conf).

### Enable / disable features (Kconfig)

All symbols live in the module [`Kconfig`](../Kconfig). CMake gates
`combus_master.c` / `combus_slave.c` and each driver/adapter on these options:

| Symbol | Purpose |
|---|---|
| `CONFIG_SENTINEL_COMMON` | Master switch |
| `CONFIG_SENTINEL_COMBUS` | Frame / CRC / codec / nodes |
| `CONFIG_SENTINEL_COMBUS_MASTER` | Controller engine (SH001) |
| `CONFIG_SENTINEL_COMBUS_SLAVE` | Node engine (SH007–SH014) |
| `CONFIG_SENTINEL_DRV_AHT20` | AHT20 + Zephyr adapter |
| `CONFIG_SENTINEL_DRV_ENS160` | ENS160 |
| `CONFIG_SENTINEL_DRV_SPL07` | SPL07-003 |
| `CONFIG_SENTINEL_DRV_VEML7700` | VEML7700 |
| `CONFIG_SENTINEL_DRV_ICS43434` | ICS-43434 |
| `CONFIG_SENTINEL_DRV_ST7735` | ST7735 |
| `CONFIG_SENTINEL_DRV_EOL_ZONE` | EOL zone classifier |
| `CONFIG_SENTINEL_DRV_RS485` | RS-485 helper |
| `CONFIG_SENTINEL_DRV_STATUS_LED` | Status LED engine |

Drivers and master/slave default to `n`. Vendor prefix `aderbtech` is registered
in [`dts/bindings/vendor-prefixes.txt`](../dts/bindings/vendor-prefixes.txt).

Zephyr adapter helpers: include `zephyr_bus.h` (module adds
`zephyr/adapters` to the include path).

## Bare-metal CMake (STM32U375)

Paste [`templates/stm32-baremetal/CMakeLists.txt.snippet`](../templates/stm32-baremetal/CMakeLists.txt.snippet)
into your firmware `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(
  sentinel_common
  GIT_REPOSITORY https://github.com/AderbTech/fw-sentinel-common-interface.git
  GIT_TAG        main
)
FetchContent_MakeAvailable(sentinel_common)

target_link_libraries(your_firmware_target PRIVATE AderbTech::sentinel_common)
```

Or as a submodule:

```cmake
add_subdirectory(third_party/sentinel_common)
target_link_libraries(your_firmware_target PRIVATE AderbTech::sentinel_combus)
```

Standalone mode compiles **all** driver sources into `sentinel_drivers`. There
are no per-driver CMake options — omit unused APIs at link time, or link only
`AderbTech::sentinel_combus` if you need protocol without sensors.

Provide `sentinel_i2c_ops_t` / `sentinel_uart_ops_t` / etc. from your HAL
(see [drivers.md](drivers.md)).

## Include path

```c
#include "sentinel/sentinel.h"   /* umbrella */
/* or finer-grained: */
#include "sentinel/combus_master.h"
#include "sentinel/nodes/sh009.h"
#include "sentinel/drivers/aht20.h"
```

## Next steps

- [combus.md](combus.md) — wire protocol and master/slave usage
- [nodes.md](nodes.md) — product telemetry layouts
- [drivers.md](drivers.md) — sensor wiring
- [testing.md](testing.md) — golden vectors, Zephyr smoke, CI
