# SEN-PRO-001 – COMBUS Protocol Specification

**SENTINEL | SMART HOME ALARM SYSTEM | SEN-PRO-001**

| Field | Value |
|---|---|
| Document number | SEN-PRO-001 |
| Title | COMBUS Protocol Specification |
| Parent documents | [SEN-SAS-001](../00_Baseline/SEN-SAS-001_System_Architecture_Specification.md), [SEN-NOD-001](../06_Design/SEN-NOD-001_COMBUS_Node_Base_Specification.md) |
| Revision | 0.9 DRAFT |
| Date | 20 December 2026 |
| Owner (role) | Firmware lead |
| Owner (name) | [TBD] |
| Prepared by | Brendan van Breda (Aderbtech engineering) |
| Status | DRAFT – for technical review; not approved |
| Purpose | COMBUS RS-485 protocol at byte level |

## Revision history

| Rev | Date | Description | Author | Approved |
|---|---|---|---|---|
| 0.1 DRAFT | 18 November 2026 | First issue. Sentinel document set modelled on the MineLink One set (structure, numbering, document control). | B. van Breda | [TBD] |
| 0.2 DRAFT | 10 December 2026 | Bit rate (IF-CB-002, DEC-07) and frame and CRC (IF-CB-006, DEC-08, section 4) marked decided (User, 10 December 2026). OI-PRO-01 closed; legacy FW-001/C# frame retired. Section 6 timing note: OI-PRO-04 resolved. New §5.5: SH009 telemetry layout v1 includes sound_dba10 (offset 17, u16, 0.1 dBA), 19 octets total (OI-ATM-06, decided 10 December 2026). Command codes, other payload layouts and SYNC_TIME period stay Proposed. | B. van Breda | [TBD] |
| 0.3 DRAFT | 10 December 2026 | Address map 0x00 general call, 0x01–0x07 reserved, 0x08–0x1F nodes; controller has no bus address (DEC-33). EXPBUS separate port, no bus ID byte (DEC-34). New §6.1 slot table with service-slot rules (DEC-05, DEC-39, firmware secondary). SYNC_TIME every 10 min and at boot (DEC-35). Sequence diagram nodes at 0x08/0x09. | B. van Breda | [TBD] |
| 0.4 DRAFT | 10 December 2026 | Address scheme corrected (DEC-44, replaces DEC-33): reserved 0–9, devices from 10, type base + DIP, up to 256 devices; new section 3.1 with block-fit arithmetic, frame options and scheduler note; slot table relabelled as node-slot indices; OTA delivery (DEC-45). | B. van Breda | [TBD] |
| 0.5 DRAFT | 10 December 2026 | Frame B1 (16-bit little-endian ADDR, direction in CMD bit 7, overhead 8, max frame 72, FW_BLOCK 24.5 ms); section 3.1 decision record; section 6 timing; section 6.1 scheduler for up to 256 devices (Proposed) with cycle and latency tables; section 6.2 bus authentication options (open). New OI-PRO-13 (two-byte frame sync 0xA5A5 or 0xA558, proposed, open) referenced from section 4. New DEC-53 (Proposed) enrolment and key sharing, new section 6.3; section 6.2 direction: hybrid selective seal; firmware-block rule (signed FW_BLOCK unsealed); reserved address 3 = unenrolled (Proposed). | B. van Breda | [TBD] |
| 0.6 DRAFT | 15 December 2026 | Final COMBUS frame (DEC-56, DEC-57; B. van Breda, 10 December 2026): 2-octet sync A5 58, 16-bit little-endian ADDR, CMD (bit 7 = direction), LEN, payload 0–24 with octets 0–3 reserved for the seal (20 data octets), CRC-16/CCITT-FALSE sent little-endian; no SEQ; overhead 8, 32 octets total; retry rule and idempotency (§4.2). New §4.1 payload rules (DEC-54) with the 20-octet fit check, FW_BLOCK 16 data octets (≈ 12.6 ms, ≈ 11.5 min per node) and §4.3 security levels (DEC-55). Address map confirmed (DEC-51): 32-wide blocks, stride 37, devices 10–485, 3 unenrolled only, 4–9 future special functions. §5.5 SH009 20-octet data area (DEC-58). §6 and §6.1 timing re-derived (POLL 7.86 ms, round-robin ≈ 94 devices, ≈ 71 alarm-class nodes among 256). §6.1 step 5 and §6.3: type-block sweep replaces general-call discovery (DEC-53, decided provisionally 15 December 2026). OI-PRO-13, -14, -15 closed; OI-PRO-16 opened. | B. van Breda | [TBD] |
| 0.7 DRAFT | 15 December 2026 | DEC-59 (B. van Breda, 15 December 2026): STATUS at D0 and FAULT at D1 on every node. §5.5 SH009 layout rearranged (D0 STATUS, D1 FAULT, D2 EV_SEQ (Proposed), D3 zone, then measurements; 16 of 20 used, 4 reserved, 0 spare); new §5.6 common STATUS/FAULT bit tables and the SH009 fault mapping; §4.1 fit table updated. New OI-ATM-08. IAQ endpoint kept (DEC-60): zone bit 4; no TVOC value; OI-ATM-07 closed. | B. van Breda | [TBD] |
| 0.9 DRAFT | 20 December 2026 | Rev 0.9 DRAFT preparation: wrote serial-number addressing (DEC-61, DEC-69, DEC-70, DEC-123, DEC-144) into §3, §3.1, §6.1 and §6.3 with old DIP type-block map marked superseded; aligned §4, §4.3, §5.6, §6.2 and §8 with DEC-68 (COMBUS seal dropped) and DEC-71 (4 former seal octets released as data); marked §6.1 scheduler Decided per DEC-72. | B. van Breda | [TBD] |

> **Status of content.** **Doc** = taken from an existing Sentinel source (sentinel-docs hardware pages, STM32U375 pin map, Sentinel WL specs). **User** = decided by B. van Breda in chat (Oct–Nov 2026). **Proposed** = an engineering proposal in this draft that needs confirmation. **[TBD]** = not chosen yet. **[verify]** = needs a datasheet, standard or bench check. No measured results, approvals or certifications are claimed.

## 1 Purpose

Byte-level definition of COMBUS, the RS-485 bus between the SH001 controller and the Sentinel nodes. The physical layer, slot count and terms (POLL, TELEMETRY, EVENT_PENDING, zone_mask, product ids, COMBUS_CAP_*) come from the hardware pages (Doc). **The bit rate (38 400 bit/s 8N1, DEC-07) and the frame format and CRC (DEC-08) are decided: B. van Breda adopted this document's frame on 10 December 2026, replacing the legacy FW-001/C# frame (32-byte maximum, 4 auth bytes), which is retired and not reused (OI-PRO-01 closed).** The command codes, payload layouts and other timing details below stay Proposed until confirmed.

Not to be confused with the MineLink "COMBUS" (a host–radio SPI link). See [SEN-SRC-001](../00_Source/SEN-SRC-001_Source_Register_and_Decision_Log.md).

## 2 Requirements raised

| ID | Requirement | Rationale | Parent |
|---|---|---|---|
| IF-CB-001 | COMBUS shall use RS-485 half-duplex on the 4-core bus RS485_P, RS485_N, GND, VCOM, with terminal pin order 1 RS485_P, 2 RS485_N, 3 GND, 4 VCOM on every board. | One wiring rule for installers. | SYS-002, SYS-032 |
| IF-CB-002 | COMBUS shall run at 38 400 bit/s, 8 data bits, no parity, 1 stop bit, with frames separated by an idle gap of at least 3.5 character times. | Fits the POLL transactions and service slots of the scheduler (SEN-PRO-001 §6.1). | SYS-002 |
| IF-CB-003 | The controller shall be the only bus master. COMBUS addresses 0–9 shall be reserved for special functions that every device can respond to (0 general call, 1 broadcast, 2 controller, 3 unenrolled nodes only, 4–9 reserved for future special functions); node and device addresses shall start at 10, with one address block per device type and 5 open addresses between blocks, and a node's address shall be its type base plus its 5-bit DIP switch value. The address shall be 16-bit, device blocks 32 wide with 5 open addresses between blocks, and the system shall support up to 256 devices; the keypad is a node like any other (DEC-48). | Deterministic scan; I2C-style reserved low block (DEC-47, decided 10 December 2026; builds on DEC-44, replaces DEC-33; map confirmed DEC-51). | SYS-002 |
| IF-CB-004 | The controller shall poll enrolled devices only, alarm-class nodes every cycle and telemetry-only nodes one cycle in 8, with a 25 ms service slot after every 8 polls; service-slot priority: alarm spill-over, then SYNC_TIME and LOCATE, then enrolment and discovery, then firmware blocks last. | Scheduler for up to 256 devices (DEC-50, Proposed, awaiting Brendan; replaces the fixed 32 × 25 ms, 800 ms scan of DEC-05). | SYS-002, SYS-006 |
| IF-CB-005 | A node shall start its reply within 2 ms of the end of the request and release the driver (CB_DE low) within 1 character time after its last stop bit. | Bus turnaround. | SYS-002 |
| IF-CB-006 | Every frame shall carry the 2-octet sync A5 58, a 16-bit little-endian address, a command whose bit 7 is the direction (CMD with bit 7 set = node to controller), a length (0–24), a payload whose octets 0–3 are reserved for the seal (at most 20 data octets) and a CRC-16/CCITT-FALSE over header and payload sent little-endian, with no sequence field and at most 32 octets in total. | Integrity and framing (DEC-56, DEC-57, decided 10 December 2026). | SYS-002, SUB-SEC-009 |
| IF-CB-007 | The POLL reply shall carry the 8 endpoint bits, flag bits TAMPER, FAULT, EVENT_PENDING, TELEM_READY, CFG_REQ and BOOT, and the node event sequence number. | Endpoint model. | SUB-NOD-004, SUB-NOD-006 |
| IF-CB-008 | The IDENTIFY reply shall carry product id, capability flags (COMBUS_CAP_*), zone_mask, firmware version, hardware revision and 96-bit unique id. | Enrolment. | SUB-NOD-005 |
| IF-CB-009 | Telemetry shall be read with GET_TELEMETRY when TELEM_READY is set, using a per-product field layout identified by product id and layout version. | Telemetry without growing POLL. | SUB-NOD-013 |
| IF-CB-010 | Firmware transfer over COMBUS shall use FW_BEGIN, FW_BLOCK (16 data octets; 18-octet payload, DEC-56), FW_END and FW_ACTIVATE, interleaved with normal polling so alarm reporting continues. | Update without losing supervision. | SUB-NOD-009, SYS-019 |
| IF-CB-011 | The controller shall retry a failed transaction once in the same cycle and declare a device missing after 3 consecutive failed cycles. | Supervision timing. | SYS-008 |
| IF-CB-012 | Bus protection on every device shall include TVS on A/B, fail-safe bias at the controller and a termination option at each end of the bus. | Field robustness. | SYS-002 |
| IF-CB-013 | The general-call address (address 0, DEC-47) shall be used for time sync and global commands; a node that supports the command acts on it, others ignore it, and no reply is sent (unless a command later defines slotted replies). | Global commands (DEC-33, carried into DEC-44). | SYS-021 |


## 3 Physical layer

| Item | Value | Basis |
|---|---|---|
| Medium | RS-485 half-duplex, 4-core: 1 RS485_P, 2 RS485_N, 3 GND, 4 VCOM | Doc |
| Transceiver | SP3485-class, DE from MCU (node: PB1 CB_DE; RE tied) | Doc |
| Rate | 38 400 bit/s 8N1 | Decided – User, 10 December 2026 (DEC-07) |
| Termination | 120 Ω switchable at controller and last node | Proposed |
| Bias | Fail-safe bias at controller only | Proposed |
| Topology | Daisy chain; stubs ≤ [TBD] m | Proposed |
| Addresses | 16-bit, little-endian; 0 general call, 1 broadcast, 2 controller, 3 unenrolled nodes only, 4–9 reserved for future special functions; devices from 10 upward assigned dynamically by S31 (next free 16-bit address stored with node STM32 96-bit unique device ID); no DIP switch; up to 256 devices | Decided (DEC-51, DEC-61, DEC-69, DEC-70, DEC-123, DEC-144) |

**Address map (Rev 0.9 DRAFT — serial-number addressing: DEC-51, DEC-61, DEC-69, DEC-70, DEC-123, DEC-144).** Addresses are **16-bit**. Borrowing I2C's all-call idea, addresses 0–9 are reserved for special functions. Device addresses start at 10 and are assigned dynamically by the S31 controller during enrolment.

| Address | Meaning | Status |
|---|---|---|
| 0 | General call: reaches every device, including unenrolled ones, for broadcasts that need no reply (SYNC_TIME, LOCATE); never answered and not used for discovery | Decided (DEC-47, DEC-53) |
| 1 | Broadcast: enrolled devices only, for group commands; none defined yet | Decided (DEC-51, locked in 18 December 2026) |
| 2 | Controller: used only where a frame must name the controller (§3.1) | Decided (DEC-51, locked in 18 December 2026) |
| 3 | Unenrolled: answered only by nodes that are not yet enrolled; used during enrolment (§6.3). Enrolled nodes ignore it. (Bus-seal key sharing on address 3 is no longer needed after DEC-68 dropped the bus seal.) | Decided (DEC-51, DEC-61, DEC-68, DEC-123) |
| 4–9 | Reserved for future special functions, to be assigned later (not spare); nodes ignore them | Decided (DEC-51) |
| 10 upward | Device addresses: dynamically assigned by the S31 controller (next free 16-bit bus address) and stored paired with the node's STM32 96-bit unique device ID | Decided (DEC-61, DEC-69, DEC-70, DEC-144) |

**Serial-number addressing (Rev 0.9 DRAFT — DEC-61, DEC-69, DEC-70, DEC-123, DEC-144).** There is **no DIP switch** on node PCBs (DEC-61; OI-NOD-07 closed by DEC-77). Each node has a unique factory-burned serial number, which is the **STM32 96-bit unique device ID** (DEC-70). New nodes are enrolled one at a time, and the installer can enter the serial number directly on the master to trigger enrolment (DEC-123). During enrolment, the node responds with its serial number and device type, the installer confirms each node (DEC-61), and the S31 assigns the confirmed node the **next free 16-bit bus address** (from 10 upward) and stores it with the node's serial number (DEC-69). Device type is learned from the identity response rather than inferred from the address (DEC-61). Replacement nodes appear as unenrolled and are recommissioned through the same enrolment flow (DEC-61). The system supports up to **256 devices**. The keypad is a node like any other with normal polling (DEC-48). The frame in §4 carries the 16-bit address (DEC-47, option B1). *Unspecified:* exact command codes and payload layout for serial-based address assignment, and address-reuse policy when a node is un-enrolled.

**EXPBUS (DEC-34, decided 10 December 2026, B. van Breda).** EXPBUS is a separate physical port from COMBUS, so devices that are not alarm-related can be connected. No bus ID byte is needed in this frame; the bus is identified by the port the frame arrives on.

Historical note: the earlier resistor ladder on ADC_ADDR (DEC-09) and the subsequent 5-bit DIP switch (DEC-44, DEC-47) are both superseded by serial-number addressing above (DEC-61; OI-NOD-07 closed by DEC-77).

### 3.1 Address scheme: ADDR rule (DEC-51), serial-number addressing (Rev 0.9 DRAFT) and superseded DIP map

**Decided (B. van Breda, 10 December 2026, card answers):** 16-bit addresses; 32-wide type blocks with 5 open addresses between blocks (stride 37); 0–9 reserved with the split 0 general call, 1 broadcast, 2 controller, 3–9 spare; frame option B1 (§4). DEC-44 parts that said "undecided" are superseded by DEC-47. **Confirmed later the same day (B. van Breda, voice call, DEC-51):** blocks are 32 wide (the 5-bit DIP range) with a stride of 37, i.e. 5 padding addresses between blocks, so devices span 10–485, which fits in 16 bits; address 3 is reserved for unenrolled nodes only; 4–9 are reserved for future special functions, to be assigned later.

**Why 16-bit.** With 0–9 reserved, 8-bit addresses give 10–255 = 246 usable addresses, below the 256 devices required even with no gaps, and 32-wide blocks with 5 open fit only 6 of the 13 types (top address 226; a 7th would end at 263). With 16-bit addresses, 13 × 32 + 12 × 5 = **476** addresses are used (top **485**), and 13 × 32 = 416 device addresses cover the 256 required.

**Superseded historical reference — old DIP type blocks (replaced in Rev 0.9 DRAFT by serial-number addressing, DEC-61 / DEC-69 / DEC-70 / DEC-123 / DEC-144; retained for revision history only).**

| Type | Block | Type | Block | Type | Block |
|---|---|---|---|---|---|
| SH002 Keypad | 10–41 | SH007 Glass | 195–226 | SH012 Eye Pro | 380–411 |
| SH003 | 47–78 | SH008 Expander | 232–263 | SH013 Flood | 417–448 |
| SH004 | 84–115 | SH009 Atmo | 269–300 | SH014 Contact Plus | 454–485 |
| SH005 | 121–152 | SH010 Eye Dual | 306–337 | | |
| SH006 | 158–189 | SH011 Vector | 343–374 | | |

SH003–SH005 are not COMBUS nodes in the docs and SH006 is a WL radio device, but they keep a block so that "every type SH002–SH014 can connect". Not every type needs all 5 DIP bits; unused values stay free.

**Frame options considered (character 260.4 µs at 38 400 8N1; turnaround 2.0 ms; guard 0.91 ms).**

| Option | Frame | Overhead | POLL transaction | FW_BLOCK transaction (25 ms slot) | Result |
|---|---|---|---|---|---|
| Current (superseded) | 5-bit address in the ADDR/DIR octet | 7 octets | ≈ 7.3 ms | 24.0 ms | Cannot carry the scheme |
| A | 8-bit ADDR + separate DIR/flags octet | 8 octets | ≈ 7.9 ms | 24.5 ms | Cannot reach 256 devices (8-bit) |
| **B1 (chosen)** | **16-bit ADDR, direction in CMD bit 7** | **8 octets (+1)** | **≈ 7.9 ms (+0.5)** | **24.5 ms, fits** | **Decided (DEC-47)** |
| B2 | 16-bit ADDR + separate DIR/flags octet | 9 octets (+2) | ≈ 8.4 ms (+1.0) | 25.05 ms, over by about 0.05 ms | Not chosen |

**Byte order (Decided – B. van Breda, 10 December 2026, DEC-57).** ADDR is sent little-endian, low octet first, like every other multi-octet field. The CRC was flipped from big-endian (DEC-08) to little-endian, low octet first, so the whole frame uses one byte order.

**Active scheme in Rev 0.9 DRAFT (DEC-61, DEC-69, DEC-70, DEC-123, DEC-144):** The 32-wide DIP-based type-block map shown above for history is **superseded** by serial-number addressing (§3 and §6.3). Each node is identified by its STM32 96-bit unique device ID (DEC-70); there is no DIP switch on the PCB (DEC-61). New nodes are enrolled one at a time, and the installer can enter the serial number directly on the master to trigger enrolment (DEC-123). The S31 assigns each confirmed node the next free 16-bit bus address and stores it with the node's serial number (DEC-69). Device type is learned from the identity response rather than inferred from the address. Replacement nodes appear as unenrolled and are recommissioned through the same enrolment flow. DEC-61 is separate from DEC-51.

**The ADDR rule and the special addresses (ADDR rule Decided, DEC-51 locked in 18 December 2026; address map confirmed).** With a 16-bit ADDR and the direction in CMD bit 7, **ADDR is always the node address**: in a request it names the destination node (or 0 general call, 1 broadcast, 3 unenrolled); in a reply it is the replying node's own address. The controller is the single master and is the implicit other end of every frame, so address 2 is not put in ADDR of an ordinary frame. Address 2 is used only where a frame must name the controller explicitly: a source address inside a payload, a second master (the Workbench acting as the controller over USB–RS-485), or a future gateway. Nodes never answer to 2 and never accept it as their own address. General call 0 reaches every device including unenrolled ones, for broadcasts that need no reply (SYNC_TIME, LOCATE), and is never answered; it is not used for discovery. Broadcast 1 reaches enrolled devices only, and no broadcast command exists yet, so nodes stay silent on 1; 3 is answered only by unenrolled nodes (§6.3); 4–9 are ignored until assigned. The ADDR rule and the use of 1 and 2 were locked in as Decided by B. van Breda on 18 December 2026 ("lock DEC 51 in"). The old DIP-based type-block address map is superseded in Rev 0.9 DRAFT by serial-number addressing (DEC-61, DEC-69, DEC-70, DEC-123, DEC-144).

## 4 Frame

Status: **Decided – User, 10 December 2026 (DEC-08), amended by DEC-47 (16-bit address, direction folded into CMD, option B1), DEC-56 (2-octet sync A5 58, no SEQ, 32-octet total frame), DEC-57 (ADDR and CRC little-endian), DEC-68 (COMBUS seal dropped; bus traffic unencrypted), and DEC-71 (four former seal octets left out and used as data, up to 24 data octets).** This frame and CRC are the COMBUS standard. The legacy FW-001/C# frame is retired and not reused (OI-PRO-01 closed).

```text
+---------+------------------------+------------------------------------------+-------------+
| SYNC (2)| HEADER (4)             | PAYLOAD (0..24)                          | CRC16 (LE)  |
| A5 | 58 | ADDR lo, hi | CMD | LEN | DATA (0..24 octets; no seal, DEC-68/71)  | lo   | hi   |
+---------+------------------------+------------------------------------------+-------------+
     2                4                               24                             2
```
Absolute offsets in a full 32-octet frame: sync 0–1, ADDR 2–3, CMD 4, LEN 5, payload data 6–29, CRC 30–31.

Overhead **8 octets** (2 sync + 4 header + 2 CRC); **total frame cap 32 octets**, so the payload is at most 32 − 8 = **24 octets** (one constant, `COMBUS_MAX_PAYLOAD` in the mock firmware). On 18 December 2026 **DEC-68** dropped the COMBUS seal completely so bus traffic is unencrypted (CRC-16 and signed firmware images stay). On 20 December 2026 **DEC-71** closed OI-PRO-16: the four octets formerly reserved for the seal in payload octets 0–3 are left out and used as data, so all **24 payload octets** can carry data. How existing command layouts written against the earlier 20-octet data limit (§4.1) move into the 4 released octets is not yet stated.

**Decided (B. van Breda, 10 December 2026, voice call, DEC-56 and DEC-57; final):** 2-octet sync A5 58 (no third sync octet); 16-bit ADDR, little-endian; CMD (bit 7 = direction); LEN; **no SEQ**; payload up to 24 octets with octets 0–3 reserved for the seal (20 data octets); CRC-16/CCITT-FALSE, 2 octets, sent little-endian; 8 octets overhead; 32 octets total. History: the 1-octet sync of DEC-08 and the 72-octet B1 frame (DEC-47); the 2-octet sync proposal (OI-PRO-13, A5 58 preferred over A5A5); a 64-octet payload allowed and then withdrawn for a 32-octet cap; SEQ dropped and briefly replaced by a third sync octet (OI-PRO-15); Brendan then ruled the sync is two octets and the address 16-bit, which gives a 24-octet payload (OI-PRO-14, “23 vs 25”, closed: 24). The retired legacy 32-byte C# frame stays retired (OI-PRO-01): this cap is a size limit on the SEN-PRO-001 frame, not a return to the legacy layout.


- ADDR: 16-bit **little-endian** (low octet first; ruled by B. van Breda, 10 December 2026, DEC-57), the node address, or 0 general call, 1 broadcast, 3 unenrolled (§3.1). Example: a node assigned address 269 = 0x010D is sent as 0D 01.
- CMD bit 7 is the direction: 0 = controller to node, 1 = node to controller. A request carries the command code (0x00–0x7F); the reply carries the same code with bit 7 set (cmd | 0x80). NACK is 0x7F | 0x80 = 0xFF. The separate DIR bit of the old ADDR/DIR octet no longer exists.
- No SEQ (DEC-56). **Retry rule:** the master matches the reply by address. It waits for the reply with a timeout; if none arrives it retries the same request, at most **two retries**, then moves on to the next device. A late reply (after the timeout, or from an address the master is not waiting for) is discarded. Consequence: a retried command that the node already executed, whose reply was lost, is executed again, so **commands set absolute state, never toggles** (idempotency rule, §4.2).
- CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF, no reflect, no xorout; algorithm unchanged) over the 4-octet header (ADDR both octets, CMD, LEN) and PAYLOAD, not over the sync, **sent low octet first** (DEC-57; was high octet first under DEC-08). Example: POLL to 269 has header 0D 01 01 00, CRC value 0xB947, frame A5 58 0D 01 01 00 47 B9; a reply with payload 00 20 00 has CRC value 0x4BDF, frame A5 58 0D 01 81 03 00 20 00 DF 4B.
- Multi-octet payload fields are little-endian.
- A frame ends at LEN-defined length; a gap ≥ 3.5 characters resets the receiver.
- **Sync decided (OI-PRO-13 and OI-PRO-15 closed, DEC-56):** the sync is the two octets A5 58; there is no third sync octet. A5A5 was rejected because it repeats every octet, so a receiver re-syncing one octet late can still see a valid sync when ADDR lo is 0xA5 (addresses 165 and 421); A5 58 cannot. The receiver skips any octets before A5 58. The CRC does not cover the sync octets (unchanged): the sync is only a delimiter, the length field and CRC protect the header and payload.

### 4.1 Payload rules (DEC-54) and the 20-octet data budget

**Payload rules (Decided – B. van Breda, 10 December 2026, DEC-54).** (1) State is sent as bit-packed register bits, never as text; (2) measured values are scaled engineering units (for example 0.1 °C, Pa, lux), never raw ADC counts; (3) a node returns its **full data set in one poll reply** (no multi-frame reads); (4) maximise density. The expander (SH008) reports 8 status bits and 8 fault bits plus 2-bit zone states with EOL supervision.

**Fit check: every command and node data set against the 20 data octets** (24-octet payload minus the 4-octet seal space).

| Item | Data octets | Fits 20? |
|---|---|---|
| POLL reply (endpoints, flags, ev_seq) | 3 | Yes |
| IDENTIFY reply (product 1, caps 2, zone_mask 1, fw 3, hw_rev 1, uid 12) | 20 | Yes, exactly; no room to grow |
| GET_TELEMETRY SH009 Atmo (§5.5) | 20 (16 used, 4 reserved, 0 spare) | Yes, full |
| SH008 Expander data set (8 status + 8 fault bits, 8 zones × 2 bits) | 4 | Yes |
| SH002 keypad reply (key events, tamper) | ≈ 3–5 (estimate) | Yes |
| SH007, SH010, SH013, SH014 (zone, status and fault bits) | ≈ 2–3 (estimate) | Yes |
| SH011, SH012 (with optional alignment or confidence) | ≈ 3–5 (estimate) | Yes |
| GET_EVENTS reply (count 1 + 7 per event) | 15 (2 events) | Yes, capped at 2 events per reply |
| GET_DIAG reply (17; the mock adds time_status = 18) | 17–18 | Yes |
| SET_CONFIG request (offset 2 + chunk ≤ 16 + crc 2 on the last chunk) | ≤ 20 | Yes (chunk cut from 60 to 16) |
| GET_CONFIG reply | ≤ 20 | Yes (len ≤ 20) |
| FW_BEGIN (size 4, version 3, sha256 prefix 8) | 15 | Yes |
| FW_BLOCK (block_no 2 + 16 data) | 18 | Yes |
| FW_END (sha256 prefix 8) | 8 | Yes |
| SYNC_TIME (unix_s 4, ms 2) | 6 | Yes |
| NACK (reason) | 1 | Yes |

SH001 is the controller; SH003–SH005 are not COMBUS nodes and SH006 is a WL radio device, so they have no bus data set. Node budgets other than SH008 and SH009 are estimates until each product's layout is written.

**FW_BLOCK size and update time (re-derived for the final frame).** Block = block_no (2, an absolute block index, so a retried block rewrites the same flash location) + **16 data octets** (flash-aligned) = 18 data octets, a 26-octet frame. Transaction: request 26 octets (6.8 ms) + turnaround 2.0 ms + reply 11 octets (2.9 ms) + guard 0.9 ms ≈ **12.6 ms**, inside the 25 ms service slot. One block per service slot; with 64 enrolled devices the worst-case cycle is ≈ 741 ms with 8 service slots, ≈ 10.8 blocks/s ≈ 173 octets/s, so the 119 332-octet mock image (7 459 blocks) takes ≈ **11.5 minutes per node** (≈ 3 minutes with the old 62-octet blocks).

### 4.2 Retries and idempotency (DEC-56)

There is no SEQ, so a node cannot tell a retry from a new request. The master matches replies by address, waits with a timeout, retries at most twice and discards late replies. Every command must therefore be safe to execute twice: **commands set absolute state, never toggle** (for example LOCATE carries a duration, SET_CONFIG carries an offset and the bytes, RESET carries the mode, FW_BLOCK carries its absolute block number and FW_BEGIN restarts a transfer). GET_EVENTS acknowledges by from_seq, so a repeated read returns the same events. Recorded by B. van Breda on 10 December 2026.

### 4.3 Security levels (DEC-55 — superseded for COMBUS seal by DEC-68 and DEC-71)

**Superseded (DEC-68, 18 December 2026; DEC-71, 20 December 2026):** The COMBUS seal is dropped completely, bus traffic is unencrypted, and the 4 former seal octets are released as data. CRC-16 frame integrity and end-to-end signed firmware images remain. The historical DEC-55 table is retained below for reference only:

| Level | What it adds |
|---|---|
| 1 | Per-node key exchange at enrolment (§6.3) |
| 2 | Level 1 plus time-based anti-replay |
| 3 | Level 2 plus the full 4-octet seal on critical commands (config, arm/disarm, reset, FW control) and on alarm/event replies (POLL, GET_EVENTS) |

The frame always reserves payload octets 0–3 for the seal, so the data layouts are the same at every level. Signed FW_BLOCK frames stay unsealed (the image is signed end-to-end). With the 32-octet frame a sealed FW_BLOCK would take ≈ 14.6 ms and would fit the slot; the rule is kept as ruled.

## 5 Commands

| Code | Name | Direction | Request payload | Reply payload | When |
|---|---|---|---|---|---|
| 0x01 | POLL | C→N | — | endpoints(1) flags(1) ev_seq(1) | Every cycle |
| 0x02 | IDENTIFY | C→N | — | product_id(1) caps(2) zone_mask(1) fw_major(1) fw_minor(1) fw_patch(1) hw_rev(1) uid(12) | Scan, enrol, after BOOT |
| 0x03 | GET_TELEMETRY | C→N | — | product data set, ≤ 20 data octets (SH009: §5.5; budgets §4.1) | TELEM_READY set |
| 0x04 | GET_EVENTS | C→N | from_seq(1) | count(1) then count × [seq(1) endpoint(1) kind(1) value(2) age_ms(2)], count ≤ 2 (20-octet data limit) | EVENT_PENDING set |
| 0x05 | SET_CONFIG | C→N | offset(2) chunk(≤ 16) [last chunk: crc(2)] | status(1) | Enrol, CFG_REQ, change |
| 0x06 | GET_CONFIG | C→N | offset(2) len(1), len ≤ 20 | chunk (≤ 20) | Verify |
| 0x07 | LOCATE | C→N | seconds(1) | status(1) | Installer |
| 0x08 | GET_DIAG | C→N | — | uptime_s(4) resets(2) reset_cause(1) rx_ok(4) crc_err(2) vcom_mv(2) temp_c10(2) | Diagnostics |
| 0x09 | RESET | C→N | mode(1): 0 reboot, 1 config to default | status(1) | Engineer |
| 0x10 | FW_BEGIN | C→N | size(4) version(3) sha256_prefix(8) | status(1) | Update |
| 0x11 | FW_BLOCK | C→N | block_no(2, absolute) data(16) | status(1) block_no(2) | Update |
| 0x12 | FW_END | C→N | sha256_prefix(8) | status(1) (signature result) | Update |
| 0x13 | FW_ACTIVATE | C→N | — | status(1) then node reboots | Update |
| 0x20 | SYNC_TIME | C→general call (address 0) | unix_s(4) ms(2) | none (general call) | Every 10 min and at boot (controller boot; node boot/join via BOOT flag) – decided 10 December 2026 (DEC-35) |
| 0x7F | NACK | N→C | — | reason(1): 1 bad cmd, 2 bad len, 3 bad param, 4 busy, 5 state, 6 auth | Any error |


**General-call support per command (DEC-33, carried into DEC-44 and DEC-47 with the general call at address 0).** Each command has a general-call support flag. Supported: SYNC_TIME (0x20) and LOCATE (0x07). All other commands, IDENTIFY included, are not supported on general call (ignored): general call is not used for discovery, which is done by the type-block sweep (DEC-53, decided provisionally by B. van Breda on 15 December 2026). A general-call frame is never answered. SYNC_TIME goes out every 10 minutes and at boot (DEC-35): when the controller boots, and when a node boots or joins, which the node signals with the BOOT flag (CFG_REQ/BOOT); the controller then sends a sync in a service slot.

**GET_DIAG time status (mock extension, Proposed).** The mock node firmware appends a `time_status` byte at GET_DIAG offset 17 (bit 0 = time not synced: never synced, or no SYNC_TIME for more than 2 × 10 min = 20 min), making the reply 18 octets. Not yet adopted here.

**Firmware updates from the controller (DEC-28, decided 10 December 2026).** STM32 firmware images are signed and the node bootloader checks them. Brendan stated that the ESP32 controller can update STM32 nodes over Modbus. *Note, not resolved:* this document defines the update commands FW_BEGIN/FW_BLOCK/FW_END/FW_ACTIVATE on COMBUS (SEN-PRO-001 frame); how a Modbus update path relates to them, and on which port it runs, is left open.

### 5.1 POLL reply flags

| Bit | Flag | Meaning |
|---|---|---|
| 0 | TAMPER | Node tamper open |
| 1 | FAULT | Node or sensor fault (detail in GET_DIAG/GET_EVENTS) |
| 2 | EVENT_PENDING | Event queue not empty |
| 3 | TELEM_READY | New telemetry (interval or threshold crossing) |
| 4 | CFG_REQ | Config missing or CRC bad |
| 5 | BOOT | First POLL since reset |
| 6–7 | — | Reserved |


### 5.2 Capability bits (IDENTIFY caps, 16-bit)

| Mask | Flag |
|---|---|
| 0x0001 | MIC |
| 0x0002 | PIR_MW |
| 0x0004 | ANTIMASK |
| 0x0008 | BEAM |
| 0x0010 | MMWAVE |
| 0x0020 | LAMP |
| 0x0040 | IMU |
| 0x0080 | CLIMATE |
| 0x0100 | LEAK |
| 0x0200 | TELEMETRY |
| 0x0400 | ZONES (new, Proposed) |


The names are from the hardware pages (Doc); the bit values and ZONES are Proposed.

### 5.3 Product ids

| Id | Product |
|---|---|
| 7 | SH007 Glass |
| 8 | SH008 Expander |
| 9 | SH009 Atmo |
| 10 | SH010 Eye Dual |
| 11 | SH011 Vector |
| 12 | SH012 Eye Pro |
| 13 | SH013 Flood |
| 14 | SH014 Contact Plus |


Product ids 1–6 for SH001–SH006 are reserved (SH001–SH005 are not COMBUS slaves; SH006 is WL). [Proposed]

### 5.4 Event kinds (GET_EVENTS)

| Kind | Meaning | Value |
|---|---|---|
| 1 | Endpoint change | New state 0/1 |
| 2 | Zone supervision | 0 normal, 1 short, 2 open |
| 3 | Tamper | 0 closed, 1 open |
| 4 | Sensor fault | Sensor index |
| 5 | Threshold crossing | Threshold id |
| 6 | Power | VCOM mV |

### 5.5 SH009 Atmo telemetry (GET_TELEMETRY reply)

Decided – User, 10 December 2026 (B. van Breda, voice call; DEC-58, supersedes the 19-octet layout v1 of OI-ATM-06), reordered on 15 December 2026 (DEC-59): **the STATUS byte is at D0 and the FAULT byte at D1 on every node, before the node's own data**, so the controller reads them from the same place on every device. SH009 has **no 4–20 mA channel**. The data area is **20 octets**; TVOC, layout_ver and board_temp are removed. All multi-octet fields are little-endian. Reserved octets are sent as 0 and ignored by receivers. D is the data offset; the frame offset is 10 + D (seal at 6–9).

| Data offset | Field | Type | Unit / note |
|---|---|---|---|
| D0 | STATUS | u8 | common STATUS byte (§5.6) |
| D1 | FAULT | u8 | common FAULT byte (§5.6) |
| D2 | EV_SEQ | u8 | newest queued event seq (**Decided**, DEC-63, 18 December 2026: kept, same as the other nodes' common header) |
| D3 | zone | u8 | endpoint bits (SEN-HW-009 §3): 0 freeze, 1 heat, 2 leak, 3 reserved, **4 IAQ threshold (kept, DEC-60)**, 5 transmitter contact, 6 tamper, 7 sensor-bus fault |
| D4–5 | temp | i16 | 0.1 °C |
| D6–7 | rh | u16 | 0.1 %RH |
| D8–10 | pressure | u24 | Pa |
| D11–13 | lux | u24 | lux (to 16 777 215, far above full sunlight) |
| D14–15 | sound | u16 | 0.1 dB SPL, MP34DT05-A |
| D16–19 | reserved | 4 × u8 | future expansion (a possible Atmo Pro with additional sensors); sent as 0 |

Total: **20 data octets**: 16 used, 4 reserved, **0 spare** (the two common octets STATUS and EV_SEQ took the 2 spare octets of DEC-58; if EV_SEQ is dropped, 1 octet is spare again, OI-ATM-08). **IAQ (DEC-60):** SH009 keeps the IAQ threshold endpoint (zone bit 4); the frame carries no TVOC value, so the controller sees only the threshold state. A possible future use of the 4 reserved Atmo Pro octets (D16–19) is an IAQ value; not asked for and not allocated. In an unsealed mock frame the reply is 8 + 20 = 28 octets. Full product definition: [SEN-HW-009](../06_Design/SEN-HW-009_SH009_Atmo_Hardware_Specification.md) §5.

### 5.6 Common node header: STATUS, FAULT, EV_SEQ (DEC-59)

**Decided (B. van Breda, 15 December 2026, DEC-59):** on every node the STATUS byte is at D0 and the FAULT byte is at D1, before the node's own data. EV_SEQ at D2 is the third octet of the common header, kept on SH009 by DEC-63 on 18 December 2026 (the event-queue counter, not the removed frame SEQ). The bit definitions below are those drawn in the node frame-layout diagrams (COMBUS_Frame_Layouts.pdf) and are **Proposed**.

| STATUS bit | Name | Meaning |
|---|---|---|
| 0 | TAMPER | Case tamper open (mirrors the TAMPER endpoint) |
| 1 | FAULT | Any bit of the FAULT byte is set (copy, one-bit test) |
| 2 | EVT_PEND | Event queue not empty: send GET_EVENTS |
| 3 | ALARM | Any alarm endpoint of this node is active |
| 4 | CFG_REQ | Configuration missing or its CRC is bad |
| 5 | BOOT | First POLL reply since reset (controller then sends SYNC_TIME) |
| 6 | ENROLLED | Node is enrolled with an assigned bus address; 0 = not enrolled, answers address 3 (bus-seal key dropped by DEC-68) |
| 7 | spare | 0 |

| FAULT bit | Name | Meaning |
|---|---|---|
| 0 | VCOM_LO | VCOM below the fault window (9 V in the docs; the app uses 11 V: OI-PWR-03) |
| 1 | VCOM_HI | VCOM above the fault window (15 V) |
| 2 | node-specific A | SH009: SENS_FLT, any of SHT30, HP203B, VEML7700, MP34DT05-A faulty |
| 3 | node-specific B | SH009: BUS_FLT, I2C1 bus dead (all three I2C sensors faulty together) |
| 4 | CFG_CRC | Stored configuration failed its CRC |
| 5 | STORE | Flash / config store error |
| 6 | TIME_NS | Clock not synced for more than 20 min (needed for security level 2) |
| 7 | SEAL_ERR | Historical / unused after DEC-68 dropped the COMBUS seal (was: last sealed frame rejected at level 2/3) |

**SH009 mapping of its earlier fault bits (collapse Decided, DEC-62, B. van Breda, 18 December 2026; was Proposed, from the node diagram).** VCOM_LO and VCOM_HI keep their meaning and move to bits 0 and 1; CFG_F (configuration CRC bad or flash store error) maps to CFG_CRC (bit 4) and STORE (bit 5); SHT30_F, HP203B_F, VEML_F and MIC_F collapse into SENS_FLT (bit 2) and I2C_F into BUS_FLT (bit 3), because the common layout has only two node-specific bits. Per-sensor detail is no longer in the frame; it stays available through the sensor-fault event (§5.4 kind 4, value = sensor index) and GET_DIAG. TIME_NS and SEAL_ERR are new for SH009. STATUS for SH009 can be built from existing node state, except ENROLLED, which needs the enrolment key store (DEC-53) that does not exist yet; the mock reports it as 1.

## 6 Timing

| Item | Time |
|---|---|
| Character at 38 400 8N1 | 260 µs (0.26 ms) |
| POLL request (8 octets) | 2.1 ms |
| Turnaround (≤ 2 ms) | 2.0 ms |
| POLL reply (11 octets) | 2.9 ms |
| Guard (3.5 characters) | 0.9 ms |
| **POLL transaction total** | **≈ 7.9 ms** (7.86 ms, final frame DEC-56: overhead 8 octets) |
| Spare in a 25 ms slot | ≈ 17.1 ms |
| Max frame (32 octets, frame cap DEC-56) | 8.3 ms |
| FW_BLOCK block_no 2 + 16 data (26-octet frame) + turnaround + reply (11) + guard | **≈ 12.6 ms ≤ 25 ms** (was 24.5 ms with 62 data octets in the 72-octet frame) |
| GET_EVENTS with one event (9-octet request, 16-octet reply) | ≈ 9.4 ms |
| SYNC_TIME to general call (14 octets, no reply) + guard | ≈ 4.6 ms |


**OTA delivery (DEC-45, decided 10 December 2026, B. van Breda).** Nodes receive firmware over COMBUS (FW_BEGIN/FW_BLOCK/FW_END/FW_ACTIVATE below). COMBUS runs the update campaign and pushes the image to every node that needs it. The image reaches COMBUS through the SH001 (which can check for new firmware over the internet automatically, or take a file the user got by email and transfers it by file transfer through the SH001 or the Sentinel Workbench). Firmware blocks stay below device data in priority (§6.1). Confirmed by Brendan (card answer, 10 December 2026): node updates go over these COMBUS FW_* transfers, not Modbus; DEC-28 is corrected and OI-FW-05 is closed.

A 25 ms slot is enough for POLL plus a short extra transaction (IDENTIFY, GET_EVENTS, GET_TELEMETRY up to 32 octets (DEC-56 frame cap)). FW_BLOCK at full size does not fit after a POLL in the same slot (true of the old 62-octet block; the final 18-octet block of §4.1 is much shorter). **OI-PRO-04 resolved (2026-12-10, Brendan):** the full 62-octet FW_BLOCK fits in a 25 ms slot at 38 400 bit/s when it takes the place of that slot's POLL; no change to block size or slot timing. **Update (2026-12-10, Brendan):** a firmware block still fits one slot, but firmware updates are secondary to device data: blocks only use service slots left over after device data traffic (polls, events, telemetry, expander traffic) and back off whenever device data is pending, so a block no longer has a guaranteed slot (§6.1).

Timing note (final frame, DEC-56: 2-octet sync A5 58, 16-bit ADDR, no SEQ, 8 octets overhead, 32-octet cap, payload ≤ 24): POLL transaction = request 8 octets (2.1 ms) + turnaround 2.0 ms + reply 11 octets (2.9 ms) + guard 0.91 ms → **≈ 7.9 ms** (7.86 ms). FW_BLOCK with block_no + 16 data octets = frame 26 octets (6.8 ms) + turnaround 2.0 ms + reply 11 octets (2.9 ms) + guard 0.91 ms → **≈ 12.6 ms ≤ 25 ms**. With the seal octets on the wire (OI-PRO-16) a POLL with seals both ways is ≈ 9.9 ms and a sealed FW_BLOCK ≈ 14.6 ms.

### 6.1 Scheduler for up to 256 devices (DEC-50 — Decided by DEC-72, 20 December 2026)

**Status: Decided (DEC-72, 20 December 2026: enrolled-only polling schedule accepted).** Built from Brendan's 10 December 2026 ruling "rework with the new info". The fixed 32-slot model of DEC-05 (24 node slots + 8 service slots, one node per slot, 800 ms cycle) cannot poll 256 devices (256 × 25 ms = 6.4 s) and is **superseded pending Brendan's ruling on this design**. What carries over: the 25 ms service slot, expander priority (DEC-39), firmware lowest priority (decided), SYNC_TIME every 10 min and at boot (DEC-35), keypad as an ordinary node (DEC-48).

**Design.**
1. The controller polls **enrolled devices only**, by their 16-bit address. A POLL transaction takes ≈ 7.9 ms (§6), not a fixed 25 ms slot.
2. A cycle is a ring of POLL transactions with a **25 ms service slot after every 8 polls**. An unused service slot is skipped, so the cycle shortens when nothing is queued. A node with EVENT_PENDING gets its GET_EVENTS (≈ 9.4 ms with one event) straight after its POLL.
3. **Two classes.** Class A (alarm nodes: expanders, glass, motion, contact, flood and the keypad, anything that can raise an alarm endpoint) is polled **every cycle**. Class B (telemetry-only nodes such as SH009 Atmo) is polled **one cycle in 8**, rotating. Class membership comes from IDENTIFY (caps), so the controller assigns it at enrolment. Up to about 8 expanders may be polled twice per cycle (start and middle) to keep the DEC-39 priority.
4. **Service-slot priority, highest first:** (a) spill-over of alarm traffic (config, a second event read); (b) SYNC_TIME to general call (14-octet frame, ≈ 4.6 ms, no reply) every 10 min and at boot, and LOCATE; (c) enrolment by type-block sweep (step 5, DEC-53); (d) **firmware blocks, lowest**. Firmware blocks back off whenever device data is pending.
5. **Enrolment (Rev 0.9 DRAFT — DEC-61, DEC-69, DEC-70, DEC-123, DEC-144).** The earlier DIP type-block sweep (DEC-53) is superseded by serial-number enrolment (§6.3): new nodes are enrolled one at a time, the installer can enter the node's STM32 96-bit serial number directly on the master to trigger enrolment, the node responds with serial number and device type, the installer confirms it, and the S31 assigns the next free 16-bit bus address. General call 0 remains for unanswered broadcasts only (SYNC_TIME, LOCATE).
6. A device is marked missing after 3 failed polls in a row (IF-CB-011); the controller then polls it once per cycle at most until it answers.

```mermaid
flowchart LR
  P1["POLL x 8<br/>(class A, then<br/>next class B group)"] --> S1["Service slot 25 ms<br/>alarm spill-over, SYNC_TIME,<br/>discovery, firmware (lowest)"]
  S1 --> P2["POLL x 8"] --> S2["Service slot"] --> P3["... until the ring ends"]
  P3 --> P1
```

**Cycle time against the device count** (final frame: POLL 7.86 ms; service slot 25 ms after every 8 polls; worst case assumes every service slot is used and 4 devices need a GET_EVENTS of 9.4 ms; alarm latency = 420 ms fixed + cycle, where 420 ms = ADC 50 + debounce 300 + event read 10 + alarm core 50 + siren 10, see SEN-PRO-005). Limit 1 500 ms (SYS-006).

*Table 1: every device polled every cycle (plain round-robin).*

| Enrolled devices | Idle cycle (polls only) | Worst-case cycle | Worst-case alarm latency | Against 1 500 ms |
|---|---|---|---|---|
| 8 | 63 ms | 126 ms | ≈ 546 ms | OK |
| 24 | 189 ms | 301 ms | ≈ 721 ms | OK |
| 64 | 503 ms | 741 ms | ≈ 1 161 ms | OK |
| 128 | 1 006 ms | 1 444 ms | ≈ 1 864 ms | **Over** |
| 256 | 2 012 ms | 2 850 ms | ≈ 3 270 ms | **Over** |

Round-robin of every device meets the limit only up to about **94 devices** with the final 8-octet overhead. Event-driven reporting is not possible on this half-duplex master/slave bus without collisions, so beyond 94 devices the two-class ring is needed.

*Table 2: two-class ring (class A every cycle, class B one cycle in 8).*

| Total devices | Class A | Class B | Polls per cycle | Idle cycle | Worst-case cycle | Worst-case alarm latency | Class B refresh | Against 1 500 ms |
|---|---|---|---|---|---|---|---|---|
| 128 | 32 | 96 | 44 | 346 ms | 534 ms | ≈ 954 ms | 4.3 s | OK |
| 128 | 64 | 64 | 72 | 566 ms | 829 ms | ≈ 1 249 ms | 6.6 s | OK |
| 128 | 96 | 32 | 100 | 786 ms | 1 149 ms | ≈ 1 569 ms | 9.2 s | **Over** |
| 256 | 16 | 240 | 46 | 362 ms | 549 ms | ≈ 969 ms | 4.4 s | OK |
| 256 | 32 | 224 | 60 | 472 ms | 709 ms | ≈ 1 129 ms | 5.7 s | OK |
| 256 | 48 | 208 | 74 | 582 ms | 869 ms | ≈ 1 289 ms | 7.0 s | OK |
| 256 | 64 | 192 | 88 | 692 ms | 1 004 ms | ≈ 1 424 ms | 8.0 s | OK, little margin |
| 256 | 96 | 160 | 116 | 912 ms | 1 324 ms | ≈ 1 744 ms | 10.6 s | **Over** |

With 256 devices the ring carries up to about **71 alarm-class nodes** inside 1 500 ms. Priority polling (two classes, with expanders twice per cycle) is therefore required for 256 devices; plain event-driven polling is not available. If more alarm-class nodes are needed, options are a shorter service-slot ratio (one per 16 polls), a faster bit rate, or a second COMBUS segment; none is proposed here. Check the class B refresh time against each product's telemetry interval. If the seal octets go on the wire in every frame (OI-PRO-16), POLL grows to ≈ 9.9 ms and these limits fall.

**Firmware throughput (final frame).** One FW_BLOCK per service slot, **16 data octets** per block (§4.1). For 64 enrolled devices the worst-case cycle has 8 service slots in 741 ms, about 10.8 blocks/s ≈ 173 octets/s, so the 119 KB mock image (119 332 B, 7 459 blocks of 16) takes about **11.5 minutes per node**, against about 3 minutes with 62-octet blocks (1 925 blocks). Nodes are updated one after another. Firmware never delays alarm traffic.

**Updated with this proposal (not final until Brendan rules):** SYS-002 (256 devices), SUB-CIE-018, IF-CB-004, SYS-006 rationale, ATP-B01 and ATP-R06; the expander latency study in SEN-PRO-005.

Sequence for two nodes in one ring:

```mermaid
sequenceDiagram
  participant C as Controller (master)
  participant N2 as Node (SH009, assigned addr)
  participant N1 as Node (SH008, assigned addr)
  Note over C,N2: ring step 1 (≈ 7.9 ms)
  C->>N1: POLL
  N1-->>C: endpoints 0x04, flags EVENT_PENDING
  C->>N1: GET_EVENTS from 17
  N1-->>C: 1 event: ep 2 → 1
  Note over C,N2: ring step 2 (≈ 7.9 ms)
  C->>N2: POLL
  N2-->>C: endpoints 0x00, flags TELEM_READY
  C->>N2: GET_TELEMETRY
  N2-->>C: 20 octets: T/RH/P/lux/sound, zone, fault
```

### 6.2 Bus authentication options (OI-PRO-02 — superseded by DEC-68 and DEC-71)

**Superseded (DEC-68, 18 December 2026; DEC-71, 20 December 2026; aligned by DEC-143):** The COMBUS seal is dropped completely so bus traffic is unencrypted, following Paradox EVO and Bosch Solution with keypads on the same bus. The four former seal octets are left out and used as data (up to 24 data octets). CRC-16 stays for error detection and firmware images stay signed end-to-end. The historical options analysis below is retained for reference only.

Brendan's card answer: "I need more info here". Timing at 0.26 ms per octet: a 4-octet truncated CMAC/HMAC tag = 1.04 ms, a 2-octet replay counter = 0.52 ms, so a tagged frame is +6 octets = **+1.56 ms**.

| Option | What is tagged | POLL transaction | Critical command | FW_BLOCK | Catches forged alarm replies? |
|---|---|---|---|---|---|
| 1 | Tag + counter on every frame, both directions | 7.9 → 11.0 ms (+3.1 ms, +40 %) | +3.1 ms | 27.6 ms: over 25 ms unless blocks are exempt | Yes |
| 2 | Only critical commands (config, arm/disarm, reset, FW control) | unchanged 7.9 ms | +3.1 ms (request and reply tagged) | unchanged | **No** (POLL and GET_EVENTS replies untagged) |
| 3 Hybrid | Critical commands, plus the alarm/event replies (POLL reply, GET_EVENTS reply) | 7.9 → 9.4 ms (+1.56 ms, +20 %) | +3.1 ms | unchanged | Yes |

**Recommendation (for Brendan, not decided): the hybrid.** Replay protection by a per-node counter (2 octets sent, 32 bits kept at each end, direction-separated), a per-node key, and a 4-octet truncated CMAC or HMAC. Signed firmware blocks need no tags (the image is ECDSA-signed). Which commands are tagged is fixed per command, so no flag bit is needed. Cost: +1.56 ms per POLL; for a 64-poll cycle that is about +100 ms (worst case 741 → 841 ms), for the 94-poll ring (about 70 alarm-class nodes among 256 devices) about +147 ms. Chip note (DEC-52): the STM32U375 has a SHA-256 HASH block with HMAC mode; AES-CMAC would be software, and keys sit in flash under RDP/TrustZone, not in a hardware key store. Open: key provisioning, counter reset on reboot, tag layout and failure handling.

**Direction chosen (B. van Breda, 10 December 2026, voice call): the hybrid selective seal, together with the node enrolment and key-sharing flow (DEC-53, Proposed).**

**Firmware-block rule.** Signed FW_BLOCK frames stay unsealed; the image is ECDSA-signed, so the blocks are already protected. (The original reason, a sealed block overrunning the 25 ms slot at about 27.7 ms, came from the 72-octet frame; with the final 32-octet frame a sealed FW_BLOCK is ≈ 14.6 ms and would fit. The rule stands as ruled.)

### 6.3 Node enrolment — serial-number addressing (Rev 0.9 DRAFT: DEC-61, DEC-68, DEC-69, DEC-70, DEC-123, DEC-144)

This section specifies the active Rev 0.9 DRAFT enrolment flow. It supersedes the earlier DIP type-block sweep and bus-seal key-sharing flow (DEC-53), which are no longer needed after DEC-61 replaced DIP addressing and DEC-68 dropped the COMBUS seal.

1. **Factory identity (DEC-61, DEC-70):** Each node ships unenrolled with its unique factory-burned serial number, which is the **STM32 96-bit unique device ID** (DEC-70). There is no DIP switch on the PCB (DEC-61).
2. **Unenrolled address (DEC-51):** Unenrolled nodes answer reserved address **3**; enrolled nodes ignore address **3**.
3. **One-at-a-time enrolment / direct serial entry (DEC-123):** New nodes are enrolled **one at a time**, and the installer can **enter the serial number directly on the master** to trigger enrolment.
4. **Identity response and confirmation (DEC-61):** During enrolment, the unenrolled node responds with its 96-bit serial number and device type (learned from the identity response rather than inferred from an address). The installer confirms the node on the master.
5. **Address assignment (DEC-69):** The S31 controller assigns the confirmed node the **next free 16-bit bus address** (from 10 upward) and stores that bus address paired with the node's 96-bit serial number.
6. **No bus-seal key exchange (DEC-68):** Because the COMBUS seal is dropped, no per-node bus-seal key is exchanged during enrolment.
7. **Replacement nodes (DEC-61):** A replacement node ships unenrolled and is recommissioned through the same enrolment flow after the controller clears the old node's enrolment record.

```mermaid
sequenceDiagram
  participant I as Installer
  participant M as Master (S31 controller)
  participant N as Unenrolled node (addr 3)
  I->>M: Start enrolment (one node at a time; may enter 96-bit serial)
  M->>N: Enrolment query via unenrolled address 3
  N-->>M: Identity response (STM32 96-bit serial + device type)
  M->>I: Display serial number and device type
  I->>M: Confirm node
  M->>M: Allocate next free 16-bit address (>= 10), store with serial
  M->>N: Assign bus address via address 3
  N-->>M: Enrolment acknowledgement
  N->>N: Store assigned address, enrolled (ignores addr 3)
```

**Unspecified details (not yet defined in recorded decisions):**
- Exact command codes, payload format, and confirmation handshake for enrolment and address assignment over address 3.
- Address reuse/reclamation policy after a node is un-enrolled.
- Local reset method to return an unreachable enrolled node to the unenrolled state.

**General call rule:** General call address 0 is kept only for broadcasts that are never answered (such as SYNC_TIME and LOCATE) and is not used for discovery.

## 7 Error handling

- CRC error or timeout: retry once in the same cycle if time allows, else next cycle; 3 failed cycles → device missing (IF-CB-011).
- NACK: logged with reason; config and firmware jobs abort on NACK 3/5/6.
- Address clash (two replies, CRC errors only on one address): reported as "address conflict suspected" in bus stats.
- Unknown product id: device listed, not enrollable until firmware support exists.

## 8 Security note

COMBUS is wired, in-enclosure or in protected conduit. Per **DEC-68 (18 December 2026)**, the COMBUS seal is dropped completely so bus traffic is unencrypted, following Paradox EVO and Bosch Solution (with keypads sharing the same bus). Per **DEC-71 (20 December 2026)**, the four former seal octets are left out and used as data (up to 24 data octets). CRC-16/CCITT-FALSE remains on every frame to reject corrupted frames, and node firmware images stay signed end-to-end so the bus cannot inject unsigned firmware.
