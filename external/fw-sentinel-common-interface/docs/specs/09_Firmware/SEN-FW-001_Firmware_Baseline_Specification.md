# SEN-FW-001 – Firmware Baseline Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-FW-001**

| Field | Value |
|---|---|
| Document number | SEN-FW-001 |
| Title | Firmware Baseline Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md) |
| Child documents | [SEN-FW-002](SEN-FW-002_Controller_Firmware_Specification.md), [SEN-FW-003](SEN-FW-003_COMBUS_Node_Firmware_Specification.md), [SEN-FW-004](SEN-FW-004_WL_Radio_Firmware_Specification.md) |
| Revision | 0.5 DRAFT |
| Date | 10 December 2026 |
| Owner (role) | Firmware lead |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | All firmware images, common rules, budgets |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Node image runtime: Zephyr throughout (DEC-25). | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | Update flow: OTA delivery path (DEC-45); S31 self-update (DEC-46); general call = address 0. | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | Memory table: 64 KB bootloader (MCUboot measured 43–50 KB), flash size open. | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

The firmware baseline for Sentinel: which images exist, how they are layered, the rules every image follows, and the update, storage, logging and security model. Child specifications: [SEN-FW-002](SEN-FW-002_Controller_Firmware_Specification.md) controller, [SEN-FW-003](SEN-FW-003_COMBUS_Node_Firmware_Specification.md) node, [SEN-FW-004](SEN-FW-004_WL_Radio_Firmware_Specification.md) WL radio (later).

## 2 Images

| Image | What | Part | Runtime | Boot / update | Spec |
|---|---|---|---|---|---|
| IMG-C | Controller application | ESP32-S31 (target), ESP32-P4 (dev) | ESP-IDF ≥ v6.1, FreeRTOS | ESP-IDF bootloader, A/B OTA slots, secure boot on S31 production | SEN-FW-002 |
| IMG-N | Node application FW-003-SENTINEL-NODE | STM32U375CEUxQ | Zephyr throughout (OS, threads, message queues); bare-metal / STM32 HAL drivers where a Zephyr driver is missing or adds complexity (DEC-25, decided 10 December 2026) | Sentinel node bootloader (2 slots, signed images, ECDSA P-256; bootloader checks the signature – DEC-28, decided 10 December 2026) | SEN-FW-003 |
| IMG-W | WL radio (later) | STM32WL33CC | Bare-metal CubeWL3 (as WL spec) | WL bootloader per WL spec | SEN-FW-004 |
| IMG-H | PC host build of the alarm core | PC (Linux/Windows) | C, CMake | — | SEN-SIM-001 |
| WEB | Web app bundle | Embedded in IMG-C web partition | Static SPA | Shipped with IMG-C | SEN-WEB-001 |


```mermaid
flowchart TB
  subgraph CTL["Controller (S31 / P4)"]
    BLC["ESP-IDF bootloader<br/>OTA slot A/B"] --> IMGC["IMG-C controller app<br/>+ web bundle"]
  end
  subgraph NODE["Each COMBUS node (U375)"]
    BLN["Node bootloader<br/>slot A/B, ECDSA"] --> IMGN["IMG-N FW-003"]
  end
  IMGC <-->|COMBUS| IMGN
  WB["Workbench"] -->|CLI: fw upload| IMGC
  IMGC -->|FW_BLOCK over COMBUS| BLN
  USB["USB DFU (bench)"] --> BLN
  PC["IMG-H PC host build"] -. same core source .- IMGC
```

## 3 Common rules

| Rule | Text |
|---|---|
| FWB-01 | No module above the board layer calls ESP-IDF or STM32 HAL drivers directly. |
| FWB-02 | Alarm decisions live only in the controller alarm core; nodes classify and report endpoints (hub-centric, Doc). |
| FWB-03 | No dynamic allocation in the alarm core, COMBUS master or node firmware after start-up (static buffers), following the Sentinel platform reliability rules (Doc). |
| FWB-04 | Every interface (REST, CLI) goes through the command catalogue and its permission check. |
| FWB-05 | Every image is signed; every image has a rollback path. |
| FWB-06 | Every image reports version, build hash, reset cause and health. |
| FWB-07 | Test hooks (sim, factory) are compiled in but disabled in production configuration and logged when enabled. |
| FWB-08 | Watchdogs are always on in release builds. |


## 4 Common services

| Service | Controller | Node |
|---|---|---|
| Configuration | 2-copy CRC store, schema version, revision counter | Product config block with CRC; master copy on controller |
| Logging | Event log ring ≥ 2000 + debug log (RAM ring, CLI `log`) [Proposed] | Event queue (latched endpoint changes) + counters |
| Time | RTC + SNTP/CLI; SYNC_TIME to nodes on the general call (address 0, DEC-44 Proposed), every 10 min and at boot (DEC-35) | RTC on LSE, set by general call |
| Health | CPU, heap, stacks, uptime, reset cause | Uptime, resets, bus counters, VCOM |
| Update | ESP-IDF OTA A/B with confirm timeout; self-update through web portal, Workbench over USB or file drop onto its own web server (DEC-46); image signing is an open note (OI-FW-06) | 2 slots, signed, received over COMBUS, confirm after first good POLL cycle [Proposed] |
| Watchdog | Task WDT + interrupt WDT | IWDG |

## 5 Update flow

**Delivery path (DEC-45, decided 10 December 2026, B. van Breda).**

1. Nodes receive firmware over COMBUS (FW_BEGIN, FW_BLOCK, FW_END, FW_ACTIVATE; SEN-PRO-001 §5).
2. The SH001 (ESP32-S31) can check for new firmware over the internet automatically.
3. Alternatively the user gets the firmware manually, by email.
4. The user puts the firmware onto COMBUS by file transfer through the SH001 or the Sentinel Workbench.
5. COMBUS runs the update campaign and pushes the image to every node that needs it.

Firmware blocks have lower priority than device data (DEC-05, SEN-PRO-001 §6.1): they use only leftover service slots. The SH001 itself updates in the same spirit (DEC-46, SEN-CTL-001 §6): a downloaded binary installed from the web portal, from the Workbench over USB, or by dropping the file onto its own web server. Note, not decided: the S31 image needs signing too (DEC-28, OI-FW-06). Point 1 seems to resolve the DEC-28 clash (Modbus versus COMBUS FW_*) in favour of COMBUS FW_*; Brendan is asked to confirm what "via Modbus" meant (OI-FW-05). The single node MCU requirements, including OTA and one unified bootloader layout, are open (SEN-NOD-001 §8, OI-NOD-08).

```mermaid
flowchart LR
  NET["Internet check<br/>(S31, automatic)"] --> C
  MAIL["User gets firmware<br/>by email"] --> FT["File transfer via<br/>SH001 or Workbench"]
  FT --> C["SH001 controller"]
  C -->|"COMBUS campaign<br/>FW_* to every node that needs it"| N["Nodes"]
```

Message flow for one node:

```mermaid
sequenceDiagram
  participant W as Workbench / web
  participant C as Controller
  participant N as Node
  W->>C: fw upload node 2 <image> (chunks, via SH001 or Workbench file transfer)
  C->>C: verify signature header (product id, version)
  C->>N: FW_BEGIN (size, hash, version)
  loop each block (≤ 62 data octets), in spare slot time
    C->>N: FW_BLOCK n
    N-->>C: ACK n
  end
  C->>N: FW_END (hash)
  N-->>C: OK (signature verified)
  C->>N: FW_ACTIVATE
  N->>N: reboot to new slot
  C->>N: POLL / IDENTIFY
  N-->>C: BOOT flag, new version
  N->>N: confirm after good cycles, else roll back
```

## 6 Memory budgets (Proposed, to measure)

| Image | Flash | RAM |
|---|---|---|
| IMG-C | 2 × app slot [TBD, e.g. 3 MB each on 16 MB flash], web 1 MB, config 2 × 64 KB, log 512 KB, node image store 512 KB, NVS | Internal SRAM 512 KB + PSRAM for HTTP/TLS buffers and telemetry history |
| IMG-N | Bootloader 64 KB (MCUboot measured 43–50 KB, so ≤ 32 KB is not achievable; DEC-52, OI-NOD-08), then 1 MB suggested: slots 448 KB + 452 KB, settings 60 KB (recommended STM32U375CGU6Q); on a 512 KB CE the slots shrink to about 2 × 216 KB | [measure; static only] |

## 7 Security

Controller: signed OTA images; secure boot and flash encryption on S31 production (SUB-SEC-005, [verify] ESP-IDF S31 support); TLS key per device. Node: ECDSA P-256 signed images verified by the bootloader (SUB-SEC-006); RDP level ≥ 1 after production test (SUB-SEC-007). Keys: release keys offline (SEN-CSA-001).

## 8 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| SUB-SEC-001 | Passwords and user codes shall be stored as salted slow hashes; plain codes shall never be stored or logged. | Credential safety. | SYS-016, SYS-031 |
| SUB-SEC-002 | The web app and API shall be served over HTTPS with a per-device certificate; HTTP shall redirect to HTTPS. | Local network eavesdropping. | SYS-016 |
| SUB-SEC-003 | API sessions shall use bearer tokens with expiry (default 30 min idle) and per-role scopes. | Session control. | SYS-016 |
| SUB-SEC-004 | Five failed logins shall lock the account or interface for a back-off time (default 90 s, doubling). | Brute force. | SYS-016 |
| SUB-SEC-005 | Controller production builds shall enable secure boot and flash encryption on the ESP32-S31. | Firmware integrity and secrecy [verify S31 support in ESP-IDF]. | SYS-017 |
| SUB-SEC-006 | Node firmware images shall be signed with ECDSA P-256 and verified by the node bootloader before activation. | Node integrity. | SYS-017 |
| SUB-SEC-007 | Production nodes shall set STM32 readout protection (RDP level 1 or higher) after test. | IP and tamper. | SYS-017 |
| SUB-SEC-008 | Simulation and factory commands shall be disabled in production configuration unless an engineer enables them on site, and enabling shall be logged. | Test hooks are an attack path. | SYS-016, SYS-024 |
| SUB-SEC-009 | COMBUS frames shall carry a CRC; a later revision shall add message authentication [TBD]. | Bus integrity now; authentication later. | SYS-002, SYS-030 |
| SUB-SEC-010 | Configuration export shall exclude secrets unless the installer chooses an encrypted export with a passphrase. | POPIA and code safety. | SYS-031, SYS-025 |
