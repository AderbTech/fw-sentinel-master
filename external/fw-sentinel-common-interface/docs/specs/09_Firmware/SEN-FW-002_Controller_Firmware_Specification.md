# SEN-FW-002 – Controller Firmware Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-FW-002**

| Field | Value |
|---|---|
| Document number | SEN-FW-002 |
| Title | Controller Firmware Specification |
| Parent documents | [SEN-FW-001](SEN-FW-001_Firmware_Baseline_Specification.md), [SEN-CTL-001](../06_Design/SEN-CTL-001_Main_Controller_Hardware_Specification.md) |
| Revision | 0.9 DRAFT |
| Date | 20 December 2026 |
| Owner (role) | Firmware engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | ESP32-S31 / P4 controller firmware |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.9 DRAFT | 20 December 2026 | Rev 0.9 DRAFT preparation: updated CMP-S31-001 to state ESP32-S31 is officially supported from ESP-IDF v6.1.1 per Espressif's product security matrix, with dev-kit checks deferred under OI-FW-02 / DEC-140 (DEC-145). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose and scope

Specifies the controller firmware (IMG-C) for SH001 on the ESP32-S31, developed first on the ESP32-P4 dev kit. Covers layers, tasks, the alarm core, COMBUS master, command catalogue, storage, update and the board layers. Parent: [SEN-FW-001](SEN-FW-001_Firmware_Baseline_Specification.md).

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-CIE-001 | The alarm application shall evaluate every zone and endpoint against its zone type and the partition arming state on each new sample. | Single place for alarm decisions. | SYS-003, SYS-004 |
| SUB-CIE-002 | The alarm application shall start the exit delay on Away arming and arm when it expires; default 45 s, range 0–255 s. | Leave the premises. | SYS-003 |
| SUB-CIE-003 | The alarm application shall start the entry delay when an Entry/Exit zone opens while armed; default 30 s, range 0–255 s, and raise an alarm when it expires without a valid disarm. | Time to disarm on entry. | SYS-003 |
| SUB-CIE-004 | In Stay mode, zones marked Stay-bypass shall be ignored and Entry/Exit zones shall keep their delay unless Stay-instant is selected. | Night arming with people inside. | SYS-003 |
| SUB-CIE-005 | A Follower zone shall act as delayed while an entry delay runs and as Instant otherwise. | Passage from door to keypad. | SYS-004 |
| SUB-CIE-006 | 24-hour, Panic, Tamper and Environmental zones shall raise alarms whether the partition is armed or disarmed. | Always-on conditions. | SYS-004, SYS-007, SYS-010 |
| SUB-CIE-007 | A zone in Short or Open state shall raise a tamper/fault event (configurable per zone: tamper or fault), separate from the alarm state. | DEOL supervision. | SYS-001, SYS-007 |
| SUB-CIE-008 | The siren shall run for a configurable cut-off time (default 4 min, range 1–30 min) and then stop until a new alarm. | Nuisance limit [verify local by-laws]. | SYS-026 |
| SUB-CIE-009 | A zone that alarms more than a configurable number of times in one armed period (swinger limit, default 3) shall be shut down until disarm. | Prevents endless siren on a faulty zone. | SYS-004 |
| SUB-CIE-010 | Arming shall be refused (or require forced-arm permission) when a zone is not ready, a tamper is active or a supervision fault exists. | Grade 2 behaviour [verify]. | SYS-003, SYS-030 |
| SUB-CIE-011 | Every arm, disarm, alarm, restore, tamper, fault, bypass, configuration change and login shall create an event log entry with time, source, user and value. | Audit. | SYS-009 |
| SUB-CIE-012 | The event log shall be a ring buffer in non-volatile storage that keeps the newest 2000 events and survives power loss. | Durable log. | SYS-009 |
| SUB-CIE-013 | Walk-test mode shall log and indicate every zone and endpoint change without sounding the siren or arming. | Commissioning. | SYS-034 |
| SUB-CIE-014 | Environmental thresholds (freeze, heat, IAQ) shall be configured on the controller per SH009 and downloaded to the node; leak and transmitter contact shall be zone-like endpoints. | Thresholds are application data. | SYS-010 |
| SUB-CIE-015 | The alarm application shall run as its own task at the highest application priority and shall not wait on any interface task, network stack or storage write. | Interfaces must not block alarms. | SYS-019 |
| SUB-CIE-016 | Zones shall be bypassable per armed period by a user with bypass permission; 24-hour tamper shall not be bypassable by a user role. | Normal operation, grade practice [verify]. | SYS-004, SYS-016 |
| SUB-CIE-017 | PGM outputs shall follow a configurable source: armed state, alarm, fault, zone, schedule or manual command. | Automation. | SYS-026 |
| SUB-CIE-018 | The data model shall hold up to 4 partitions, 32 users, 8 + 8×N zones and 256 COMBUS devices; the MVP shall expose partition 1 only. | Growth without schema change. | SYS-037, SYS-002 |
| SUB-CTL-001 | The controller firmware shall build for the ESP32-P4 (dev kit) and the ESP32-S31 from the same source tree, with target differences isolated in a board support layer. | One code base, two targets. | SYS-023 |
| SUB-CTL-002 | The controller shall host the COMBUS master on a UART with RS-485 driver-enable under hardware or timer control. | COMBUS host. | SYS-002 |
| SUB-CTL-003 | The controller shall sample the 8 onboard zones at least every 50 ms and debounce over a configurable time (default 300 ms). | Zone response inside SYS-005. | SYS-001, SYS-005 |
| SUB-CTL-004 | The controller shall provide Ethernet and Wi-Fi network interfaces on the S31 target; the P4 dev kit shall provide at least Ethernet. | Web app reach. | SYS-011, SYS-023 |
| SUB-CTL-005 | The controller shall store configuration in a versioned, CRC-checked store with two copies and atomic switch-over. | Power-loss safety. | SYS-025 |
| SUB-CTL-006 | The controller shall keep a battery-backed or supercap-backed RTC and log a time-lost event when time is invalid at boot. | Event time integrity. | SYS-021 |
| SUB-CTL-007 | The controller shall run a task watchdog and a hardware watchdog; a watchdog reset shall be logged with the cause. | Recovery from hangs. | SYS-019, SYS-039 |
| SUB-CTL-008 | The controller shall use A/B firmware slots with rollback when the new image does not confirm itself within a configurable time. | Safe field update. | SYS-017 |
| SUB-CTL-009 | The controller shall measure mains present, battery voltage, aux 12 V current or voltage, and VCOM voltage, and raise faults on configurable limits. | Power supervision. | SYS-015, SYS-039 |
| SUB-CTL-010 | The controller shall expose the CLI on the USB serial port (USB Serial/JTAG or USB CDC) and on a 3.3 V UART header. | Service access with or without USB. | SYS-013 |
| SUB-CTL-011 | The controller shall offer a simulation mode in which virtual COMBUS devices and zones can be created and driven from the CLI and API. | Test without nodes. | SYS-024 |
| SUB-CTL-012 | The controller shall keep a bounded internal publish/subscribe event bus; the web, API, CLI and workbench streams shall all subscribe to it. | One source of live data for every surface. | SYS-036, SYS-013 |
| SUB-CTL-013 | The controller shall report CPU load, free heap, task stack margins, uptime and reset cause. | Health diagnostics. | SYS-039 |
| SUB-CTL-014 | The controller shall reserve a SPI host port and the WL_IRQ / WL_RST / WL_READY lines for the Sentinel WL coordinator radio. | Future WL. | SYS-028 |
| CMP-DEV-001 | Early controller firmware shall run on the ESP32-P4 dev kit with Ethernet, a USB–RS-485 adapter or RS-485 board as the COMBUS host, and a zone simulator board. | Start before the S31 kit arrives. | SUB-CTL-001, BR-016 |
| CMP-DEV-002 | Controller firmware shall move to the ESP32-S31 dev kit (board TBD, e.g. ESP32-S31-Function-CoreBoard-1) and then to SH001 hardware. | Target path. | SUB-CTL-001 |
| CMP-DEV-003 | Node firmware bring-up shall use the first SH008 and SH009 PCBs programmed over SWD with an ST-LINK; no U375 dev board is assumed. | No U375 dev boards (User). | CMP-NBS-004, BR-016 |
| CMP-S31-001 | The controller firmware shall be built with ESP-IDF (FreeRTOS) at a version that supports both ESP32-P4 and ESP32-S31 (ESP32-S31 is officially supported from ESP-IDF v6.1.1 per Espressif's product security matrix; dev-kit checks deferred under OI-FW-02 / DEC-140, DEC-145). | Tool chain. | SUB-CTL-001 |
| CMP-S31-002 | The controller firmware shall be layered: board support, drivers, platform services, COMBUS master, alarm application, interface adapters (web, API, CLI). | Testable, portable. | SUB-CTL-001 |
| CMP-S31-003 | The alarm application and COMBUS master shall be portable C with no ESP-IDF calls, built and unit-tested on a PC host. | Host tests and simulation. | SUB-CTL-011, SYS-024 |
| CMP-S31-004 | One command catalogue (operation id, parameters, permission, handler) shall drive the REST router, the CLI parser and the generated documentation. | Parity by construction. | SUB-CLI-001 |
| CMP-S31-005 | The controller firmware shall fit the flash map: 2 × app slots, web app partition, config (2 copies), event log, node image store [sizes TBD]. | Flash budget. | SUB-CTL-008, SUB-WEB-010 |


## 3 Layers and components

```mermaid
flowchart TB
  subgraph A["Adapters"]
    HTTP["http_rest + ws"]
    CLI["cli (usb, uart)"]
  end
  CAT["catalogue: ops table → handlers, params, roles"]
  subgraph CORE["Portable core (C, PC-buildable)"]
    AL["alarm_core"]
    CM["combus_master"]
    DM["device_model (product id, caps, endpoints)"]
    EV["event_bus + event_log API"]
    CFG["config_model (schema, validation)"]
    SIMC["sim (virtual devices, fault injection)"]
  end
  subgraph PLAT["Platform (ESP-IDF)"]
    ST["store (2-copy config, log ring)"]
    TM["time (RTC, SNTP)"]
    PW["power"]
    UPD["ota"]
    NET["net (eth, wifi, mdns)"]
    HL["health"]
  end
  BRD["board_p4kit / board_s31kit / board_sh001"]
  HTTP --> CAT
  CLI --> CAT
  CAT --> AL
  CAT --> CFG
  CAT --> CM
  AL --> EV
  CM --> DM
  SIMC --> CM
  AL --> ST
  PLAT --> BRD
  CM --> BRD
```

## 4 Tasks

| Task | Priority | Job | Requirement |
|---|---|---|---|
| alarm | Highest app priority | Alarm core: zone/endpoint evaluation, arming, delays, outputs, event creation | SUB-CIE-015 |
| combus | High | COMBUS master: slot scheduler, UART + DE, retries, supervision, firmware jobs | SUB-CTL-002 |
| zones | High | Onboard ADC sampling 50 ms, filtering, classification | SUB-CTL-003 |
| power | Medium | Mains/battery/VCOM/aux monitoring, charger control | SUB-CTL-009 |
| store | Medium | Config and event log writes (queued; alarm never waits) | SUB-CTL-005 |
| eventbus | Medium | Fan-out of events to subscribers with bounded queues | SUB-CTL-012 |
| http | Low | HTTPS server, REST router, WebSocket | SUB-WEB-007 |
| cli | Low | Two CLI instances (USB, UART); parser; JSON writer; event lines | SUB-CLI-009 |
| net | Low | Ethernet/Wi-Fi manager, SNTP, mDNS | SUB-CTL-004 |
| health | Low | Watchdog feed checks, stats | SUB-CTL-013 |


## 5 Alarm core

### 5.1 Zone types

| Type | Behaviour | In Stay mode | User bypass |
|---|---|---|---|
| instant | Alarm when armed | — | Yes |
| entry | Starts entry delay when armed; exit route during exit delay | Stay: delay unless stay_instant | Yes |
| follower | Delayed during entry delay, else instant | Yes | Yes |
| 24h | Alarm always | Always | No (user role) |
| panic | Panic alarm always; silent option [TBD] | Always | No |
| tamper | Tamper alarm always | Always | No (user role) |
| environmental | Environmental alarm always, no siren by default [Proposed] | Always | Yes |
| disabled | Ignored | — | — |


### 5.2 Partition state machine

```mermaid
stateDiagram-v2
  [*] --> Disarmed
  Disarmed --> ExitDelay: arm away/stay (ready or forced)
  Disarmed --> Disarmed: arm refused (not ready)
  ExitDelay --> ArmedAway: exit delay ends (away)
  ExitDelay --> ArmedStay: exit delay ends (stay)
  ExitDelay --> Disarmed: disarm
  ArmedAway --> EntryDelay: entry zone opens
  ArmedStay --> EntryDelay: entry zone opens (not stay_instant)
  EntryDelay --> Disarmed: valid disarm
  EntryDelay --> Alarm: delay expires
  ArmedAway --> Alarm: instant / follower (no entry delay)
  ArmedStay --> Alarm: non-bypassed instant zone
  Alarm --> Disarmed: disarm (siren off, alarm memory kept)
  Alarm --> AlarmSilent: siren cut-off
  AlarmSilent --> Alarm: new zone alarm
  AlarmSilent --> Disarmed: disarm
```

24h, panic, tamper and environmental zones raise alarms in every state (SUB-CIE-006).

### 5.3 Zone pipeline

Sample (50 ms) → classify with thresholds → debounce → state change → event → alarm core evaluation. COMBUS endpoints enter at the classify output (the node already classified).

## 6 COMBUS master

- Slot scheduler: 32 × 25 ms slots per 800 ms cycle; slot n polls address n if enrolled; spare time for one queued transaction (IDENTIFY, GET_TELEMETRY, GET_EVENTS, SET_CONFIG, FW_BLOCK) per slot (IF-CB-004).
- On EVENT_PENDING: read the node event queue in the same slot if time allows, else next slot.
- On TELEM_READY: GET_TELEMETRY in spare time.
- On CFG_REQ or BOOT: push configuration.
- Retries: 1 per cycle; missing after 3 cycles (IF-CB-011).
- Simulated devices: the device model can bind an address to a virtual device; the scheduler calls the sim instead of the UART (SUB-CTL-011).
- Detail: [SEN-PRO-001](../10_Interfaces/SEN-PRO-001_COMBUS_Protocol_Specification.md).

## 7 Command catalogue

One C table: op id, HTTP method + path, CLI words, parameter schema, minimum role, handler. Build-time generators produce the OpenAPI file, the CLI help and the parity table in [SEN-PRO-002](../10_Interfaces/SEN-PRO-002_CLI_Command_Reference.md) (CMP-S31-004). `help --json` returns the table to the workbench.

## 8 Board layer

| Board | Network | COMBUS | Zones | Notes |
|---|---|---|---|---|
| board_p4kit | Ethernet | UART on header → RS-485 adapter | Zone simulator board on ADC pins, or sim | G1–G2 |
| board_s31kit | Ethernet + Wi-Fi | UART on header → RS-485 adapter | As P4 | G3 |
| board_sh001 | Ethernet + Wi-Fi | Onboard PHY | Onboard front ends | G4 |

## 9 Start-up

Boot → board init → load config (copy A or B) → restore arming state → start alarm + zones + combus → start store, power, eventbus → start net, http, cli → mark image valid after [TBD] s of healthy running (SUB-CTL-008).
