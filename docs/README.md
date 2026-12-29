# Sentinel common interface documentation

Guides for **fw-sentinel-common-interface**: the dual-mode Zephyr out-of-tree
module and standalone C11 CMake library shared by Sentinel firmware and
Workbench.

## Library docs

| Doc | Description |
|---|---|
| [architecture.md](architecture.md) | Dual-mode design, layers, Zephyr adapters |
| [getting-started.md](getting-started.md) | Zephyr `west` and bare-metal CMake quickstarts |
| [combus.md](combus.md) | Rev 0.9 frame, CRC, addressing, master/slave |
| [nodes.md](nodes.md) | SH001–SH015 product types and telemetry |
| [drivers.md](drivers.md) | Portable sensor / device drivers |
| [testing.md](testing.md) | Host CTest, golden vectors, CI |
| [contributing.md](contributing.md) | Adding nodes/drivers; promoting DRAFT layouts |

## Reference specifications

A Rev 0.9 DRAFT snapshot (29 Dec 2026) lives under [specs/](specs/README.md)
(`06_Design/`, `09_Firmware/`, `10_Interfaces/`). See that README for the BOM
note on SH009 KiCad parts vs older names in SEN-HW-009.

## Related paths in this repo

| Path | Role |
|---|---|
| [`../include/sentinel/`](../include/sentinel/) | Public C11 API |
| [`../templates/zephyr-app/`](../templates/zephyr-app/) | Zephyr app template (native_sim + nucleo) |
| [`../zephyr/REVISION`](../zephyr/REVISION) | Pinned Zephyr / SDK versions for CI |
| [`../templates/stm32-baremetal/`](../templates/stm32-baremetal/) | Bare-metal CMake snippet |
| [`../test_vectors/combus_v09.json`](../test_vectors/combus_v09.json) | Golden COMBUS frames (C + Dart) |
| [`../README.md`](../README.md) | Repository overview |
