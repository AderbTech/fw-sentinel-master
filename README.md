# fw-sentinel-master

Zephyr RTOS **COMBUS master** bench-test firmware for the Guition **JC-ESP32P4-M3-DEV**
(ESP32-P4 dual-core RISC-V + ESP32-C6 coprocessor, 32 MB PSRAM, 16 MB Flash).

COMBUS wire formats, CRC, master/slave engines, and node payloads come from the shared
library **`fw-sentinel-common-interface`** (vendored at
`external/fw-sentinel-common-interface`). This repo keeps board support, RS-485/Zephyr
transport, shell CLI, virtual sim nodes, and thin local shims only.

| Item | Value |
|---|---|
| Target board | `jc_esp32p4_m3_dev/esp32p4/hpcore` |
| Zephyr | **v4.5.1** (matches common module) |
| Zephyr SDK | **1.0.1** |
| Bus | RS-485 COMBUS, **38400 8N1**, reply timeout **15 ms** |
| Console | USB Serial/JTAG Zephyr Shell |
| Shared lib | `external/fw-sentinel-common-interface` @ see `.rev` |

---

## Repository layout

```
├── boards/aderbtech/jc_esp32p4_m3_dev/     # Out-of-tree board (pins / DTS only)
├── external/fw-sentinel-common-interface/ # Vendored shared lib (do not edit)
├── external/fw-sentinel-common-interface.rev
├── scripts/update-common-interface.sh
├── src/                                   # Transport, sim (slave engine), shell, shims
├── tests/                                 # Host CTest (golden vectors + shim)
├── west.yml                               # Pins Zephyr v4.5.1
└── .github/workflows/build-zephyr.yml
```

Hardware pins live **only** in board DTS / overlays. Protocol code lives in the shared
module (`CONFIG_SENTINEL_COMBUS` + `CONFIG_SENTINEL_COMBUS_MASTER` /
`CONFIG_SENTINEL_COMBUS_SLAVE`).

---

## Shared library (vendored subtree)

The common repo is **private**, so CI cannot `west`/`git` fetch it without a secret.
It is vendored with `git subtree add --squash` and pinned in
`external/fw-sentinel-common-interface.rev`.

```bash
# Update to a newer common commit (maintainers only)
scripts/update-common-interface.sh de24e341e6ad3d36a6785044c8d836ab1ecc7813
# or: scripts/update-common-interface.sh cursor/sentinel-common-interface-cc25
```

**Do not edit files under `external/fw-sentinel-common-interface/`.**

Zephyr consumes it as an out-of-tree module via `ZEPHYR_EXTRA_MODULES` (set in
`CMakeLists.txt`).

---

## JC-ESP32P4-M3-DEV pinout (COMBUS bench)

| Function | GPIO | Notes |
|---|---|---|
| COMBUS UART1 TX | **26** | On-board MAX485 |
| COMBUS UART1 RX | **27** | On-board MAX485 |
| COMBUS DE/RE | **2** (JP1) | Optional software DE for an external transceiver. On-board MAX485 auto-generates DE/RE in hardware. |
| Heartbeat LED | **1** (JP1) | No on-board user LED — wire external or ignore. |
| USB console | USB-Serial/JTAG | Native USB-C (`303A:1001`). |
| Alt. UART0 | 37 TX / 38 RX | CH340C USB-C bridge (optional). |
| BOOT button | 35 | Active low. |

Remap pins in the board DTS / `app.overlay`. Migrating to ESP32-S31 / SH001 is a new
board overlay only.

---

## Host unit tests

Runs the shared golden vectors (`test_vectors/combus_v09.json`) plus thin local shim tests:

```bash
cmake -S tests -B tests/build -DCMAKE_BUILD_TYPE=Debug
cmake --build tests/build
ctest --test-dir tests/build --output-on-failure
```

---

## Zephyr: init / build / flash

Requires West, Zephyr **v4.5.1**, SDK **1.0.1** (RISC-V), and
`pip install west ninja 'esptool>=5.0.2'`.

```bash
mkdir -p ~/zephyrproject && cd ~/zephyrproject
west init --mr v4.5.1
west update hal_espressif cmsis cmsis_6 mbedtls mcuboot zcbor segger
west zephyr-export
export ZEPHYR_BASE=$PWD/zephyr

APP=/path/to/fw-sentinel-master
west build -b jc_esp32p4_m3_dev/esp32p4/hpcore -s "$APP" -p always -- \
  -DBOARD_ROOT="$APP" \
  -DZEPHYR_EXTRA_MODULES="$APP/external/fw-sentinel-common-interface"

west flash
# or: west flash --reset-type watchdog-reset
```

Artifacts: `build/zephyr/zephyr.bin` / `.elf`.

Silicon note: many JC modules are **rev &lt; 3.0 (v1.3)** — this board locks **360 MHz**.

---

## Bench-test walkthrough

1. Flash; open a serial terminal on **USB-Serial/JTAG**.
2. `sentinel info`
3. Without physical nodes:

   ```
   combus sim on
   combus discover
   combus enroll d39a9a9a9a9a9a9a9a9a9a01
   combus enroll 080808080808080808080808 10
   combus enroll 090909090909090909090909 11
   combus resume
   combus nodes
   combus poll 10
   combus poll_all
   ```

4. Loopback: `combus loopback`
5. Pause/resume background enrolled-only poll: `combus pause` / `combus resume`

Virtual sim nodes use the **shared `combus_slave` engine**.

### Shell commands

| Command | Purpose |
|---|---|
| `sentinel info` | Board / FW / common lib / bus |
| `combus status` | TX/RX/CRC/timeout + enrol count |
| `combus nodes` | Enrolled UID96 → addr, link, last POLL |
| `combus discover` | IDENTIFY on address **3** |
| `combus enroll <uid96_hex> [addr]` | Direct serial entry; next free ≥ **10** |
| `combus poll <addr>` / `poll_all` | POLL |
| `combus identify <addr>` | IDENTIFY |
| `combus locate <addr> [s]` | LOCATE |
| `combus loopback` | UART/RS-485 self-test |
| `combus raw <hex>` | Send frame / show reply |
| `combus sim on\|off` | Virtual SH008/SH009 + addr-3 node |
| `combus pause` / `resume` | Background poll loop |

---

## Wire-format differences adopted from the shared library

Where this repo previously differed, shared Rev 0.9 behaviour wins:

| Topic | Previous local MVP | Shared (now) |
|---|---|---|
| POLL reply | STATUS@D0 + FAULT@D1 (2 octets) | Classic 3 octets: `endpoints`, `flags`, `ev_seq` |
| Address assign | `SET_CONFIG` magic offset `0xFF00` | `SET_CONFIG` offset **0**, 2-octet LE address |
| Frame API field | `data[]` | `payload[]` |
| Reply CMD helper | `combus_cmd_as_reply` | `combus_cmd_reply` |
| CAP bits in sim IDENTIFY | Ad-hoc | `COMBUS_CAP_*` from shared types |

### Gaps kept as thin local shims

| Gap | Local code | Notes |
|---|---|---|
| Direct UID enrol without addr-3 IDENTIFY | `app_master_enrol_uid()` | DEC-123 serial entry when no live node |
| Prefer-addr enrol for CLI | same | Shared `combus_master_enrol` always allocates next free |
| Background poll cursor + pause | `app_master` + `poll_loop` | Shared master has no scheduler loop |
| Last POLL snapshot / link state for CLI | `app_node_view_t` | Shared tracks `fail_cycles`/`present` only |
| TX/RX/CRC/timeout counters | `bus_stats` | App/transport level |
| Zephyr UART+DE transport | `bus_transport` | Implements `combus_master_transport_t` |
| Multi-slave sim mux | `sim_nodes` | Uses shared `combus_slave_handle` |

---

## License

MIT — see [LICENSE](LICENSE).
