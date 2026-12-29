# Contributing

Keep changes dual-mode (Zephyr + standalone), C11, and covered by host CTest /
golden vectors. Do not change runtime behaviour when only docs or comments are
requested.

## Adding a new node type

1. **Allocate a product id** in [`combus_types.h`](../include/sentinel/combus_types.h)
   (`COMBUS_PRODUCT_SHxxx`) and [`product.h`](../include/sentinel/product.h)
   (`SENTINEL_PRODUCT_SHxxx`).
2. **Register metadata** in [`src/nodes/product.c`](../src/nodes/product.c):
   short name, link kind, default caps, zone mask, `telem_len`,
   `layout` (`DRAFT` until a DEC locks offsets), `combus_slave`, `class_a`, notes.
3. **Add a header** `include/sentinel/nodes/sh0xx.h`:
   - Endpoint / fault masks
   - `sentinel_sh0xx_telemetry_t` (start with DEC-59 header + D3 endpoints)
   - Optional `sentinel_sh0xx_config_t`
   - `sentinel_sh0xx_telemetry_encode` / `_decode` declarations
4. **Implement encode/decode** in `src/nodes/` (follow existing SH00x files;
   zero-fill to `telem_len`).
5. **Wire the dispatcher** in
   [`nodes/telemetry.h`](../include/sentinel/nodes/telemetry.h) (union arm) and
   [`telemetry_dispatch.c`](../src/nodes/telemetry_dispatch.c).
6. **Include** the header from [`nodes.h`](../include/sentinel/nodes.h).
7. **Golden vector** — add a `telem_sh0xx_*` entry to
   [`test_vectors/combus_v09.json`](../test_vectors/combus_v09.json) and assert
   it in CI / `test_combus_vectors`.
8. **Host tests** — extend `test_node_types` / telemetry tests.
9. **Docs** — section in [nodes.md](nodes.md); update the root README table if
   present.

Stay within the Rev 0.9 **20/24-octet** data budget. Prefer header + endpoints
only until measurements are Decided.

## Adding a new driver

1. **Portable core** — `include/sentinel/drivers/<name>.h` + `src/drivers/<name>.c`
   using only `bus_ops.h` (no Zephyr/HAL includes).
2. **Standalone CMake** — append the `.c` to `SENTINEL_DRIVER_SOURCES` in the
   root [`CMakeLists.txt`](../CMakeLists.txt).
3. **Kconfig** — `config SENTINEL_DRV_<NAME>` under the drivers menu in
   [`Kconfig`](../Kconfig) (default `n`).
4. **Zephyr** — gate `zephyr_library_sources` on the Kconfig; add
   `zephyr/adapters/<name>_zephyr.c` if DT binding is needed.
5. **Binding** — YAML under `dts/bindings/` with `compatible: "aderbtech,…"`.
6. **Tests** — mock-bus coverage in `test/host/test_drivers.c` where practical.
7. **Docs** — section in [drivers.md](drivers.md).

Match the **KiCad BOM** when a draft HW spec still names older parts (see
[specs/README.md](specs/README.md) for SH009).

## Promoting a DRAFT layout to Decided

A DRAFT layout may change freely. Promoting to Decided means wire offsets are
locked for Master, Workbench, and node firmware.

Checklist:

1. **Record a DEC** (or equivalent) that freezes octet offsets and units.
2. In the node header: change the file comment to Decided; keep encode/decode
   in sync with the DEC table.
3. In `product.c`: set `layout` to `SENTINEL_LAYOUT_DECIDED`.
4. **Freeze golden vectors** for that product — treat hex as normative; do not
   “fix” frames without a version bump / new DEC.
5. Update [nodes.md](nodes.md) and any Workbench Dart codecs that consume the
   JSON contract.
6. Prefer keeping legacy flat structs in `combus_telemetry.h` wire-compatible
   if they already exist (as with SH009).

Do **not** mark Decided until Master + at least one node firmware + Workbench
agree on the same golden hex.

## Style and CI

- C11, `-Wall -Wextra -Wpedantic`, CI builds with `-Werror`
- No seal / encryption in Rev 0.9 frames
- Public headers: Doxygen `@file` / `@brief` and brief param notes on non-obvious APIs
- Run host CTest locally before pushing; keep golden JSON valid
- Relative Markdown links under `docs/` must resolve (CI link check)

## Specs snapshot

[`docs/specs/`](specs/README.md) is a dated Rev 0.9 DRAFT snapshot. Do not edit
those files for library fixes — change code/docs and refresh the snapshot when
a new document revision is published.
