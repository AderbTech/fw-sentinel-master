# SEN-PRO-002 – CLI Command Reference

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PRO-002**

| Field | Value |
|---|---|
| Document number | SEN-PRO-002 |
| Title | CLI Command Reference |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md), [SEN-FW-002](../09_Firmware/SEN-FW-002_Controller_Firmware_Specification.md) |
| Revision | 0.6 DRAFT |
| Date | 15 December 2026 |
| Owner (role) | Software engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | Every CLI command, parity with the API |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | device scan: node addresses 0x08–0x1F (DEC-33). | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | device scan: device addresses from 10 (DEC-44), range open. | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | device scan: discovery window by general call (DEC-50, Proposed). | B. van Breda | [TBD] |
| 0.6 DRAFT | 15 December 2026 | device scan: type-block sweep of the selected device type (DEC-53, decided provisionally 15 December 2026); no general-call discovery. | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Every command of the controller serial CLI, and proof of parity with the REST API: the CLI can do everything the web app can (User, BR-007). Generated from the command catalogue; the firmware's `help --json` is the live source once implemented.

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-CLI-001 | Every API operation shall have exactly one CLI command, and the parity table in SEN-PRO-002 shall be generated from the same catalogue as the OpenAPI file. | Full parity, checked by tooling. | SYS-013 |
| SUB-CLI-002 | The CLI shall offer a human mode (aligned text) and a JSON mode in which every reply is one JSON line with id, ok, data or error. | Human and machine use. | SYS-013 |
| SUB-CLI-003 | The CLI shall stream asynchronous events as JSON lines in JSON mode when subscribed, interleaved safely with command replies. | Workbench live view over serial. | SYS-013, SYS-036 |
| SUB-CLI-004 | The CLI shall require login with role credentials before any command other than help, version and login. | Security. | SYS-016 |
| SUB-CLI-005 | The CLI shall support binary-safe file transfer for firmware and configuration (base64 chunks with CRC). | Updates over serial. | SYS-013, SYS-018 |
| SUB-CLI-006 | The CLI shall return the same error codes as the API. | One error model. | SYS-013 |
| SUB-CLI-007 | The CLI shall offer simulation commands (sim node, sim zone, sim fault) that are refused unless simulation mode is enabled. | Test hooks behind a guard. | SYS-024 |
| SUB-CLI-008 | The CLI shall offer production-test commands (test io, test bus, test leds, test siren) available only in engineer role or factory mode. | Production test. | SYS-035 |
| SUB-CLI-009 | The CLI task shall run below the alarm task priority and shall drop or slow output rather than block the alarm or COMBUS tasks. | Interface isolation. | SYS-019 |
| IF-CLI-001 | The CLI shall be line based, UTF-8, LF or CRLF terminated, with commands in the form <noun> <verb> [args] [--flags]. | Simple and scriptable. | SYS-013 |
| IF-CLI-002 | In JSON mode every reply shall be one line {"id":n,"ok":true,"data":{}} or {"id":n,"ok":false,"error":{}} and every event one line {"evt":type,"seq":n,"ts":t,"data":{}}. | Machine parsing. | SUB-CLI-002, SUB-CLI-003 |
| IF-CLI-003 | A client shall be able to tag a command with an id (#n prefix) that is echoed in the reply. | Matching replies to requests. | SUB-CLI-002 |
| IF-CLI-004 | The CLI port shall be USB CDC/Serial-JTAG at any host baud, and the UART header at 115 200 bit/s 8N1. | Common settings. | SUB-CTL-010 |


## 3 Session and format

| Item | Value |
|---|---|
| Ports | USB (Serial/JTAG or CDC), any host baud; UART header 115 200 8N1 (IF-CLI-004) |
| Line | UTF-8, LF or CRLF; max 512 characters [Proposed] |
| Form | `<noun> <verb> [args] [--flags]` |
| Login | `auth login <user>` then password prompt (echo off); idle logout [TBD] min |
| Modes | `mode text` (human) / `mode json` (machine, one JSON object per line) |
| Tagging | `#17 zone list` → reply carries `"id":17` |
| Events | `stream on [--types zone,alarm]` → event lines interleaved with replies |
| Help | `help`, `help <noun>`, `help --json` (whole catalogue) |
| Version | `version` → firmware, CLI protocol `major.minor`, API version |

JSON mode lines:

```json
{"id":17,"ok":true,"data":{"zones":[{"id":1,"name":"Front door","state":"normal","type":"entry"}]}}
{"id":18,"ok":false,"error":{"code":"E_ROLE","message":"installer role required"}}
{"evt":"zone","seq":5012,"ts":"2026-11-18T10:21:03.120+02:00","data":{"id":1,"state":"alarm"}}
```

## 4 Error codes (shared with the API)

| Code | HTTP | Meaning |
|---|---|---|
| E_AUTH | 401 | Not logged in or token expired |
| E_ROLE | 403 | Role too low for this operation |
| E_NOTFOUND | 404 | No such zone, device, user or path |
| E_PARAM | 400 | Missing or invalid parameter (field named) |
| E_STATE | 409 | Not allowed in the current state (e.g. arm when not ready, config change while armed) |
| E_BUSY | 409 | Another job is running (firmware, scan, walk test) |
| E_LOCKOUT | 429 | Too many failed codes or logins; locked for the lockout time |
| E_BUS | 502 | COMBUS device did not answer |
| E_STORE | 500 | Flash write failed |
| E_INTERNAL | 500 | Unexpected error (logged with a trace id) |


## 5 Commands by group

### auth

| Command | Min role | What | API |
|---|---|---|---|
| `auth login <user>` | none | Log in; returns a bearer token (API) or opens the CLI session | `POST /auth/login` |
| `auth logout` | user | End the session | `POST /auth/logout` |
| `auth whoami` | user | Current user, role and session expiry | `GET /auth/whoami` |

### system

| Command | Min role | What | API |
|---|---|---|---|
| `system info` | none | Product, serial, hardware rev, target (P4/S31), firmware and API versions | `GET /system/info` |
| `system health` | installer | CPU load, heap, task stacks, uptime, reset cause, temperatures | `GET /system/health` |
| `system time` | user | Current time, source (RTC/SNTP/manual) and validity | `GET /system/time` |
| `system time set <iso8601>` | installer | Set the clock manually | `PUT /system/time` |
| `system reboot` | installer | Reboot the controller | `POST /system/reboot` |
| `system factory-reset --confirm` | engineer | Erase configuration and logs (keeps identity and certificates) | `POST /system/factory-reset` |

### status

| Command | Min role | What | API |
|---|---|---|---|
| `status` | user | Partition arming state, alarms, faults, ready flag, mains/battery | `GET /status` |

### arming

| Command | Min role | What | API |
|---|---|---|---|
| `partition list` | user | List partitions (MVP: 1) | `GET /partitions` |
| `partition arm <id> away\|stay [--force]` | user | Arm Away or Stay; force-arm needs permission | `POST /partitions/{id}/arm` |
| `partition disarm <id>` | user | Disarm and silence | `POST /partitions/{id}/disarm` |
| `alarm list` | user | Active and unacknowledged alarms | `GET /alarms` |
| `alarm ack <id>` | user | Acknowledge an alarm memory | `POST /alarms/{id}/ack` |

### zones

| Command | Min role | What | API |
|---|---|---|---|
| `zone list` | user | All zones with state, type, bypass and source (onboard/expander) | `GET /zones` |
| `zone get <id>` | user | One zone including the last raw voltage | `GET /zones/{id}` |
| `zone set <id> [--name ..] [--type ..] [--flags ..]` | installer | Configure name, type, flags, debounce, thresholds | `PATCH /zones/{id}` |
| `zone bypass <id> on\|off` | user | Bypass or un-bypass for the armed period | `POST /zones/{id}/bypass` |

### devices

| Command | Min role | What | API |
|---|---|---|---|
| `device list` | user | Enrolled COMBUS devices with link state | `GET /devices` |
| `device scan` | installer | Sweep the address block of the selected device type one address at a time (16-bit addresses from 10; DEC-47; type sweep DEC-53, decided provisionally 15 December 2026; no general-call discovery) and list responders for the installer to confirm | `POST /devices/scan` |
| `device enrol <addr> [--name ..]` | installer | Enrol a device found by scan | `POST /devices` |
| `device get <addr>` | user | Identity, capabilities, endpoints, diagnostics | `GET /devices/{addr}` |
| `device set <addr> [--name ..] [--config k=v ..]` | installer | Name and product configuration (e.g. Atmo thresholds) | `PATCH /devices/{addr}` |
| `device remove <addr>` | installer | Remove a device | `DELETE /devices/{addr}` |
| `device locate <addr> [--seconds n]` | installer | Blink the node LEDs to find it | `POST /devices/{addr}/locate` |
| `device diag <addr>` | installer | Bus counters, resets, VCOM, uptime | `GET /devices/{addr}/diagnostics` |

### telemetry

| Command | Min role | What | API |
|---|---|---|---|
| `telemetry latest [--addr n]` | user | Latest telemetry per device | `GET /telemetry` |
| `telemetry history <addr> [--since ..] [--field ..]` | user | In-memory history (≥ 24 h) | `GET /telemetry/{addr}/history` |

### outputs

| Command | Min role | What | API |
|---|---|---|---|
| `output list` | user | Siren and PGM outputs and their state | `GET /outputs` |
| `output set <id> [--source ..] [--mode ..]` | installer | Configure output source and mode | `PATCH /outputs/{id}` |
| `output control <id> on\|off\|pulse` | master | Manual control (PGM); siren test | `POST /outputs/{id}/control` |

### events

| Command | Min role | What | API |
|---|---|---|---|
| `event list [--since ..] [--type ..] [--limit n]` | user | Read the event log | `GET /events` |
| `event export --format csv\|json` | installer | Export the whole log | `GET /events/export` |
| `event clear --confirm` | engineer | Clear the log (logged as the first new event) | `DELETE /events` |

### users

| Command | Min role | What | API |
|---|---|---|---|
| `user list` | master | List users (no codes) | `GET /users` |
| `user add <name> --role .. ` | master | Create a user | `POST /users` |
| `user set <id> [--role ..] [--code] [--password]` | master | Change role, code or password | `PATCH /users/{id}` |
| `user delete <id>` | master | Delete a user | `DELETE /users/{id}` |

### config

| Command | Min role | What | API |
|---|---|---|---|
| `config get [<path>]` | installer | Read the whole configuration or one branch | `GET /config` |
| `config set <path> <value>` | installer | Change one or more configuration values (validated) | `PATCH /config` |
| `config export [--secrets --passphrase ..]` | installer | Signed JSON export | `GET /config/export` |
| `config import <file>` | installer | Validate and apply an exported configuration | `POST /config/import` |

### network

| Command | Min role | What | API |
|---|---|---|---|
| `net get` | installer | Ethernet and Wi-Fi settings and status | `GET /network` |
| `net set [--eth ..] [--wifi-ssid ..] ..` | installer | Change network settings | `PATCH /network` |
| `net wifi-scan` | installer | Scan for Wi-Fi networks (S31 target) | `POST /network/wifi/scan` |

### firmware

| Command | Min role | What | API |
|---|---|---|---|
| `fw info` | installer | Controller slots and node firmware versions | `GET /firmware` |
| `fw upload controller <file>` | installer | Upload a signed controller image to the inactive slot | `POST /firmware/controller` |
| `fw activate controller` | installer | Reboot into the new slot (rollback if not confirmed) | `POST /firmware/controller/activate` |
| `fw upload node <addr> <file>` | installer | Update one node over COMBUS | `POST /firmware/nodes/{addr}` |
| `fw job <id>` | installer | Progress of an update job | `GET /firmware/jobs/{id}` |

### commissioning

| Command | Min role | What | API |
|---|---|---|---|
| `walktest start [--minutes n]` | installer | Start walk test | `POST /walktest/start` |
| `walktest stop` | installer | Stop walk test and return results | `POST /walktest/stop` |

### diagnostics

| Command | Min role | What | API |
|---|---|---|---|
| `bus stats` | installer | COMBUS cycle time, slot use, CRC errors, retries per address | `GET /bus/stats` |
| `bus monitor on\|off` | engineer | Stream decoded COMBUS frames to this session | `POST /bus/monitor` |
| `power` | user | Mains, battery, VCOM, +12V aux readings and faults | `GET /power` |

### simulation

| Command | Min role | What | API |
|---|---|---|---|
| `sim status` | engineer | Simulation mode state and virtual devices | `GET /sim` |
| `sim enable on\|off` | engineer | Enable or disable simulation mode (logged) | `POST /sim/enable` |
| `sim node add <addr> <product>` | engineer | Create a virtual COMBUS device | `POST /sim/nodes` |
| `sim node set <addr> [--ep n=0\|1] [--tamper ..] [--telem k=v]` | engineer | Drive endpoints, tamper and telemetry of a virtual device | `PATCH /sim/nodes/{addr}` |
| `sim node remove <addr>` | engineer | Remove a virtual device | `DELETE /sim/nodes/{addr}` |
| `sim zone <id> short\|normal\|alarm\|open\|<mV>` | engineer | Override an onboard zone reading | `POST /sim/zones/{id}` |
| `sim fault <type> [--addr n] [--duration s]` | engineer | Inject a fault (missing node, CRC, mains fail, battery low ...) | `POST /sim/faults` |

### test

| Command | Min role | What | API |
|---|---|---|---|
| `test <io\|bus\|leds\|siren\|zones>` | engineer | Production self-tests | `POST /test/{name}` |

### stream

| Command | Min role | What | API |
|---|---|---|---|
| `stream on [--types ..] / stream off` | user | Live event stream (WebSocket / CLI JSON events) | `GET /ws` |


### CLI-only

| Command | What |
|---|---|
| `help [--json]` | Command list or the catalogue as JSON |
| `mode text\|json` | Output mode |
| `version` | Versions, CLI protocol version |
| `echo on\|off` | Local echo |
| `log tail [--level ..]` | Debug log (engineer) — also in API as part of `/system/health` [TBD] |

## 6 Parity table

65 operations; every API operation has a CLI command (IF-API-004). The firmware build regenerates this table and fails if a catalogue entry lacks either form.

| API operation | HTTP | CLI | MVP |
|---|---|---|---|
| authLogin | `POST /api/v1/auth/login` | `auth login <user>` | Y |
| authLogout | `POST /api/v1/auth/logout` | `auth logout` | Y |
| authWhoami | `GET /api/v1/auth/whoami` | `auth whoami` | Y |
| systemInfo | `GET /api/v1/system/info` | `system info` | Y |
| systemHealth | `GET /api/v1/system/health` | `system health` | Y |
| systemTimeGet | `GET /api/v1/system/time` | `system time` | Y |
| systemTimeSet | `PUT /api/v1/system/time` | `system time set <iso8601>` | Y |
| systemReboot | `POST /api/v1/system/reboot` | `system reboot` | Y |
| systemFactoryReset | `POST /api/v1/system/factory-reset` | `system factory-reset --confirm` | Y |
| statusGet | `GET /api/v1/status` | `status` | Y |
| partitionList | `GET /api/v1/partitions` | `partition list` | Y |
| partitionArm | `POST /api/v1/partitions/{id}/arm` | `partition arm <id> away\|stay [--force]` | Y |
| partitionDisarm | `POST /api/v1/partitions/{id}/disarm` | `partition disarm <id>` | Y |
| alarmList | `GET /api/v1/alarms` | `alarm list` | Y |
| alarmAck | `POST /api/v1/alarms/{id}/ack` | `alarm ack <id>` | Y |
| zoneList | `GET /api/v1/zones` | `zone list` | Y |
| zoneGet | `GET /api/v1/zones/{id}` | `zone get <id>` | Y |
| zoneSet | `PATCH /api/v1/zones/{id}` | `zone set <id> [--name ..] [--type ..] [--flags ..]` | Y |
| zoneBypass | `POST /api/v1/zones/{id}/bypass` | `zone bypass <id> on\|off` | Y |
| deviceList | `GET /api/v1/devices` | `device list` | Y |
| deviceScan | `POST /api/v1/devices/scan` | `device scan` | Y |
| deviceEnrol | `POST /api/v1/devices` | `device enrol <addr> [--name ..]` | Y |
| deviceGet | `GET /api/v1/devices/{addr}` | `device get <addr>` | Y |
| deviceSet | `PATCH /api/v1/devices/{addr}` | `device set <addr> [--name ..] [--config k=v ..]` | Y |
| deviceRemove | `DELETE /api/v1/devices/{addr}` | `device remove <addr>` | Y |
| deviceLocate | `POST /api/v1/devices/{addr}/locate` | `device locate <addr> [--seconds n]` | Y |
| deviceDiag | `GET /api/v1/devices/{addr}/diagnostics` | `device diag <addr>` | Y |
| telemetryLatest | `GET /api/v1/telemetry` | `telemetry latest [--addr n]` | Y |
| telemetryHistory | `GET /api/v1/telemetry/{addr}/history` | `telemetry history <addr> [--since ..] [--field ..]` | Y |
| outputList | `GET /api/v1/outputs` | `output list` | Y |
| outputSet | `PATCH /api/v1/outputs/{id}` | `output set <id> [--source ..] [--mode ..]` | Y |
| outputControl | `POST /api/v1/outputs/{id}/control` | `output control <id> on\|off\|pulse` | Y |
| eventList | `GET /api/v1/events` | `event list [--since ..] [--type ..] [--limit n]` | Y |
| eventExport | `GET /api/v1/events/export` | `event export --format csv\|json` | Y |
| eventClear | `DELETE /api/v1/events` | `event clear --confirm` | Y |
| userList | `GET /api/v1/users` | `user list` | Y |
| userCreate | `POST /api/v1/users` | `user add <name> --role .. ` | Y |
| userSet | `PATCH /api/v1/users/{id}` | `user set <id> [--role ..] [--code] [--password]` | Y |
| userDelete | `DELETE /api/v1/users/{id}` | `user delete <id>` | Y |
| configGet | `GET /api/v1/config` | `config get [<path>]` | Y |
| configSet | `PATCH /api/v1/config` | `config set <path> <value>` | Y |
| configExport | `GET /api/v1/config/export` | `config export [--secrets --passphrase ..]` | Y |
| configImport | `POST /api/v1/config/import` | `config import <file>` | Y |
| networkGet | `GET /api/v1/network` | `net get` | Y |
| networkSet | `PATCH /api/v1/network` | `net set [--eth ..] [--wifi-ssid ..] ..` | Y |
| networkWifiScan | `POST /api/v1/network/wifi/scan` | `net wifi-scan` | Y |
| firmwareGet | `GET /api/v1/firmware` | `fw info` | Y |
| firmwareUpload | `POST /api/v1/firmware/controller` | `fw upload controller <file>` | Y |
| firmwareActivate | `POST /api/v1/firmware/controller/activate` | `fw activate controller` | Y |
| firmwareNodeUpdate | `POST /api/v1/firmware/nodes/{addr}` | `fw upload node <addr> <file>` | Y |
| firmwareJob | `GET /api/v1/firmware/jobs/{id}` | `fw job <id>` | Y |
| walktestStart | `POST /api/v1/walktest/start` | `walktest start [--minutes n]` | Y |
| walktestStop | `POST /api/v1/walktest/stop` | `walktest stop` | Y |
| busStats | `GET /api/v1/bus/stats` | `bus stats` | Y |
| busMonitor | `POST /api/v1/bus/monitor` | `bus monitor on\|off` | Y |
| powerGet | `GET /api/v1/power` | `power` | Y |
| simGet | `GET /api/v1/sim` | `sim status` | Y |
| simEnable | `POST /api/v1/sim/enable` | `sim enable on\|off` | Y |
| simNodeAdd | `POST /api/v1/sim/nodes` | `sim node add <addr> <product>` | Y |
| simNodeSet | `PATCH /api/v1/sim/nodes/{addr}` | `sim node set <addr> [--ep n=0\|1] [--tamper ..] [--telem k=v]` | Y |
| simNodeRemove | `DELETE /api/v1/sim/nodes/{addr}` | `sim node remove <addr>` | Y |
| simZoneSet | `POST /api/v1/sim/zones/{id}` | `sim zone <id> short\|normal\|alarm\|open\|<mV>` | Y |
| simFault | `POST /api/v1/sim/faults` | `sim fault <type> [--addr n] [--duration s]` | Y |
| testRun | `POST /api/v1/test/{name}` | `test <io\|bus\|leds\|siren\|zones>` | Y |
| streamSubscribe | `GET /api/v1/ws` | `stream on [--types ..] / stream off` | Y |
