# SEN-PRO-003 – REST and WebSocket API Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PRO-003**

| Field | Value |
|---|---|
| Document number | SEN-PRO-003 |
| Title | REST and WebSocket API Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md), [SEN-WEB-001](../07_Platform/SEN-WEB-001_Web_Application_Specification.md) |
| Revision | 0.1 DRAFT |
| Date | 18 November 2026 |
| Owner (role) | Software engineer |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | Controller API (OpenAPI in api/) |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

The controller REST and WebSocket API used by the web app, the workbench (over network) and integrators. The machine-readable contract is `api/sentinel-controller.openapi.yaml` (REST) and `api/sentinel-controller-ws.asyncapi.yaml` (events), generated from the same catalogue as the CLI ([SEN-PRO-002](SEN-PRO-002_CLI_Command_Reference.md)). Status: Proposed.

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-WEB-001 | The web app shall be served by the controller from flash, work in current Chrome, Edge, Firefox and Safari, and need no internet resource. | Offline browser use. | SYS-011, SYS-020 |
| SUB-WEB-002 | The web app shall provide pages for status, arm/disarm, zones, devices, outputs, environment, event log, users, network, system, firmware and diagnostics. | Full front end. | SYS-011 |
| SUB-WEB-003 | The web app shall use only the public REST and WebSocket APIs. | Guarantees API and CLI parity. | SYS-012 |
| SUB-WEB-004 | The API shall be versioned under /api/v1 and described by an OpenAPI 3.1 file kept in the document set. | Contract. | SYS-012 |
| SUB-WEB-005 | The API shall return JSON with a common error object (code, message, field) and standard HTTP status codes. | Consistent clients. | SYS-012 |
| SUB-WEB-006 | The WebSocket stream shall push zone, endpoint, alarm, fault, arming, telemetry and log events with a sequence number so clients can detect gaps. | Live views. | SYS-036 |
| SUB-WEB-007 | The web server shall serve at least 4 concurrent sessions and 2 WebSocket clients without affecting alarm timing. | Household plus installer use. | SYS-019, SYS-011 |
| SUB-WEB-008 | The web app shall show a live device list with address, product, firmware, link state, tamper and last-seen time. | Commissioning. | SYS-022 |
| SUB-WEB-009 | The web app shall plot SH009 telemetry for at least the last 24 h from controller memory. | Environment view. | SYS-010 |
| SUB-WEB-010 | The web app compressed size shall fit in a 1 MB flash partition. | Flash budget. | SYS-011 |
| SUB-WEB-011 | The web app shall offer configuration export and import as a signed JSON file. | Backup. | SYS-025, SYS-040 |
| SUB-WEB-012 | The web app shall upload controller and node firmware images and show update progress. | Field update. | SYS-017, SYS-018 |
| IF-API-001 | The REST API shall be rooted at /api/v1 over HTTPS, JSON bodies, and described in 10_Interfaces/api/sentinel-controller.openapi.yaml. | Contract. | SUB-WEB-004 |
| IF-API-002 | Authentication shall be POST /api/v1/auth/login returning a bearer token; every other call shall carry it. | Session model. | SUB-SEC-003 |
| IF-API-003 | The WebSocket endpoint /api/v1/ws shall use the same token and deliver event envelopes {seq, ts, type, data}. | Live data. | SUB-WEB-006 |
| IF-API-004 | Every resource shall have a matching CLI command listed in the parity table. | Parity. | SUB-CLI-001 |
| IF-API-005 | Error responses shall use {error: {code, message, field}} with codes shared with the CLI. | One error model. | SUB-WEB-005, SUB-CLI-006 |


## 3 Conventions

| Item | Rule |
|---|---|
| Base | `https://<host>/api/v1` (HTTP allowed only on P4 bench builds) |
| Auth | `POST /auth/login` → bearer token; `Authorization: Bearer ..` on every other call |
| Body | JSON, UTF-8; times ISO 8601 with offset; units SI (°C, %RH, hPa, lux) |
| Errors | `{"error":{"code":"E_PARAM","message":"..","field":"type"}}` with the codes in [SEN-PRO-002](SEN-PRO-002_CLI_Command_Reference.md) §4 |
| Paging | `?limit=&since=` on lists that grow (events, history) |
| Concurrency | `PATCH /config` takes `If-Match: <config revision>`; mismatch → E_STATE |
| Versioning | Breaking change → `/api/v2`; additive changes keep v1 |
| Rate | Login failures lock out per SUB-SEC-004 |
| CORS | Off (web app is same-origin) |

## 4 Roles

| Role | Can |
|---|---|
| none | Login, system info |
| user | Arm/disarm, bypass, view status, zones, telemetry, events |
| master | Users and codes, manual outputs |
| installer | Configuration, devices, network, firmware, walk test, export |
| engineer | Simulation, bus monitor, factory reset, self-tests, log clear |


Higher roles include lower ones. Whether installer access needs the master user's permission once the site is handed over is TBD (OI-SEC-02).

## 5 Resource groups

| Group | Operations |
|---|---|
| auth | 3 |
| system | 6 |
| status | 1 |
| arming | 5 |
| zones | 4 |
| devices | 8 |
| telemetry | 2 |
| outputs | 3 |
| events | 3 |
| users | 4 |
| config | 4 |
| network | 3 |
| firmware | 5 |
| commissioning | 2 |
| diagnostics | 3 |
| simulation | 7 |
| test | 1 |
| stream | 1 |


Full list with paths and CLI twins: [SEN-PRO-002](SEN-PRO-002_CLI_Command_Reference.md) §6.

## 6 WebSocket

`GET /api/v1/ws` upgrades with the same token (query `?token=` allowed because browsers cannot set headers on WebSocket [Proposed]). Server → client:

```json
{"seq":5012,"ts":"2026-11-18T10:21:03.120+02:00","type":"zone","data":{"id":1,"state":"alarm"}}
```

Client → server: `{"subscribe":["zone","alarm","telemetry"]}`. `seq` gaps mean the client must re-read state with GET calls. Delivery target ≤ 500 ms (SYS-036).

## 7 Example: arm

```http
POST /api/v1/partitions/1/arm
Authorization: Bearer eyJ..
Content-Type: application/json

{"mode":"away","code":"****"}
```

```json
{"data":{"partition":1,"state":"exit_delay","exit_s":45}}
```
