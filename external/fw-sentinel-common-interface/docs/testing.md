# Testing

## Host CTest

From the repo root (standalone CMake — no Zephyr required):

```bash
cmake -S . -B build -G Ninja \
  -DSENTINEL_BUILD_TESTS=ON \
  -DSENTINEL_WERROR=ON \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests live under [`test/host/`](../test/host/):

| Test | Coverage |
|---|---|
| `test_combus_crc` | CRC-16/CCITT-FALSE |
| `test_combus_frame` | Encode / decode / collector |
| `test_combus_loopback` | Master ↔ slave with mock transport |
| `test_combus_telemetry` | SH008/SH009 + dispatcher layouts |
| `test_combus_vectors` | Loads golden JSON, checks wire hex |
| `test_drivers` | Mock I2C/GPIO driver smoke |
| `test_node_types` | Product registry + encode/decode |

Mock buses: [`mock_bus.c`](../test/host/mock_bus.c). JSON loader:
[`json_vectors.c`](../test/host/json_vectors.c).

## Golden contract: `test_vectors/combus_v09.json`

Path: [`test_vectors/combus_v09.json`](../test_vectors/combus_v09.json).

Shared by **C firmware CTest** and **Sentinel Workbench Dart** tests so both
sides agree on wire bytes.

Top-level fields:

| Field | Meaning |
|---|---|
| `spec` / `revision` | `SEN-PRO-001` / `"0.9"` |
| `crc` | Algorithm parameters (poly, init, endian) |
| `frame` | Sync, max sizes, `seal: false` |
| `vectors[]` | Named frames with `wire_hex`, addr, cmd, payload |

Required vector ids (CI asserts these exist):

```
crc_poll_addr_269, crc_poll_reply_269,
identify_unenrolled, identify_reply_sh009,
set_config_assign_addr, set_config_sound_cal,
get_telemetry_sh009, get_telemetry_sh008,
locate_req, nack_bad_cmd,
telem_sh002_key, telem_sh007_break,
telem_sh010_motion, telem_sh011_break,
telem_sh012_occupied, telem_sh013_lamp_motion,
telem_sh014_open_shock
```

Spec example: POLL to address 269 → `wire_hex` `A5580D01010047B9`.

### Consuming from Workbench / Dart

1. Ship or path-reference the same JSON file (do not fork hex strings).
2. Parse with `dart:convert` `jsonDecode`.
3. Compare encode/decode against `wire_hex`.
4. When adding a layout, append a vector with a stable `id` and extend C + Dart.

## Zephyr module smoke

Pin: [`zephyr/REVISION`](../zephyr/REVISION) → **Zephyr v4.5.1**, SDK **1.0.1**.

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr
export ZEPHYR_SDK_INSTALL_DIR=~/zephyr-sdk-1.0.1

west build -b native_sim \
  -s templates/zephyr-app -p always -- \
  -DZEPHYR_EXTRA_MODULES=$PWD

./build/zephyr/zephyr.exe    # must print SMOKE OK
```

Cross-check (STM32U5 stand-in for U375 nodes):

```bash
west update hal_stm32 cmsis cmsis_6
west build -b nucleo_u575zi_q \
  -s templates/zephyr-app -p always -- \
  -DZEPHYR_EXTRA_MODULES=$PWD
```

Details: [`templates/zephyr-app/README.md`](../templates/zephyr-app/README.md).

## CI

Workflow: [`.github/workflows/ci.yml`](../.github/workflows/ci.yml).

| Job | Gate |
|---|---|
| `host-ctest` | `-DSENTINEL_WERROR=ON`, build, `ctest` |
| `golden-vectors-contract` | Schema + required vector ids + POLL hex |
| `docs-markdown-links` | Authored Markdown relative links |
| `zephyr-native-sim` | **Required** west build on `native_sim` (pinned v4.5.1) + run smoke binary; no `continue-on-error` |
| `zephyr-nucleo-u575` | **Required** west cross-build for `nucleo_u575zi_q` |

Triggers: push to `main` / `cursor/**`, PRs to `main`. Zephyr trees and the
SDK are cached by `zephyr/REVISION`.

## Local tips

- Always build with `SENTINEL_WERROR=ON` before pushing — CI does.
- After changing a wire layout, update **both** the encoder and a golden vector
  in the same commit.
- Keep [`zephyr/REVISION`](../zephyr/REVISION), CI `env.ZEPHYR_VERSION`, and
  [`templates/zephyr-app/west.yml`](../templates/zephyr-app/west.yml) in sync.
