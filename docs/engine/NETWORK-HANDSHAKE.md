# Join requests, deferred snapshots and player-slot exchange

Eight complete recorded bodies connect the initial player roster, the received
1,024-byte comparison block, scheduled player selection and slot exchange.
They expose state and queue mutations without establishing that any live
connection was authenticated or completed a join.

<!-- procedure-contracts: 0x1c4e00 0x1dfcc6 0x1d32ae 0x1dde1a 0x1e9363 0x1e9437 0x1e9767 0x1ebfcf -->

Evidence: `_BZ_REA/evidence/deep/network/handshake-contracts.json`, generated
by `_BZ_REA/tools/network_handshake.py`. The verifier
`_BZ_REA/tools/verify_network_handshake.py` checks current source bodies,
decision witnesses and this exact authored scope. File-backed static extraction,
not REA Evidence or runtime traffic. Capture SHA-256:
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Code addresses are RVAs except explicit VAs in the
[public185 carrier](BINARY-CARRIERS.md). Labels describe bounded behavior,
not recovered C++ symbols.

Player record base is `U32(VA 0x129aa54)+slot*0xf70`. Signed player count,
local slot and upstream slot reside at VAs `0x129aa58`, `0x123da00` and
`0x123d9fc`. Nonzero byte VA `0x129aa0d` denotes server mode. Numeric states
are retained as numbers; no complete state enum is established by these bodies.

## Receiving a peer's comparison block

### `0x1c4e00` — receive_peer_snapshot (1,140 bytes)

ECX is a packet and EDX a sender slot. Require server mode and a nonnegative
local slot. Then branch on local record byte `+0x45`:

- When zero, initialize a temporary address-like object, copy the sender's
  record dwords `+0x98/+0x9c` and word `+0xa0` into it, and copy **1,029 bytes**
  of the packet after its 16-byte object area. Append **1,048 bytes** from that
  temporary to the vector ending at VA `0x16097cc`, whose capacity-end is
  VA `0x16097d0`. Use a direct copy when space remains, otherwise insertion
  helper `0x2504a`. The trailing three padding bytes are not explicitly
  initialized in this body. This deferred branch does not check sender sign
  or upper bound before reading its record. Return after appending.
- When nonzero, require sender nonnegative and sender dword `+8` equal to
  sentinel `0xfffffc22`. There is no sender<count check. Copy **1,024 bytes**
  from packet `+4` to record `+0xb6c`, XOR every one of its 256 dwords with
  manager dword `U32(VA 0x12a21a0)+0x68c`, and set record byte `+0x45` to one.

The ready branch saves the sender's state dword, temporarily writes **1000**
to record `+8`, calls peer-block comparator `0x1ed556`, and restores the
previous `+8`. That comparator may report/announce a mismatch, but this
caller does not receive or test a boolean rejection result. Saved states 6
or 7 exit after optional debug output. Other saved states continue below
even after the comparator call returns. The compared bytes' producer and
semantic contents are not established here.

When global dword VA `0x12a21bc` is nonzero, report waiting players and select
numeric turn **1**. The displayed count starts at -1 and increments for each
nonlocal player with negative dword `+8`; it is not simply player count.
Otherwise compute a turn with native signed 32-bit comparisons/arithmetic:

1. Let `q = trunc(world[+0xc4]/10)`, `t = world[+0x64]`. Query helper
   `0x1ea9c1`. If its result is not sentinel and is at least `t+q`, reuse
   that result directly, without the later odd-turn adjustment.
2. Otherwise start `candidate=t+2*q+1`. If candidate is below
   `U32(VA 0x129aa04)+q`, replace it with `U32(VA 0x129aa04)+2*q`.
3. Query manager helper `0x1dd416` for local slot. If candidate is below
   its result+q, query it again and select that second result+2*q; otherwise
   select candidate. If this selected value is even, increment it.

Store selected turn in sender dword `+8`. The helper query's meaning, clock
units and two-query stability are not established. It is not an unconditional
round-to-odd rule or a single mathematical maximum.

Construct type `0x89` with sender dword ID, record byte `+0x12`, selected
turn, byte ID, 16 bytes from record `+0x88`, stored name length and name;
pass length `31+nameLength` to manager helper `0x1dcc41`. Construct type
`0x9f` with ID, address fields and 21 bytes from record `+0xa8`; pass length
**46** to the same helper. That contact packet's explicitly assigned fields
end at offset 44; padding and its final byte are not initialized here.
There is no direct send call for these two packets in this body: helper
queuing/caching behavior is a separate contract. For nonnegative selected
turn, zero global VA `0x12a21bc`, and a nonlocal sender, also call scheduling
helper `0x1dcbef` with sender/turn.

There is **no packet-length argument**. The deferred copy reads 1,029 bytes;
the ready payload copy reads through offset 1027. Packet storage validity,
queue allocation success and any slot changes made by called helpers are
external invariants. The dispatcher restricts type `0x81` to server mode.

## Registration and initial messages

### `0x1dfcc6` — register_peer_and_send_roster (1,211 bytes)

ECX is a packet, EDX a candidate slot, and one stack argument an address-like
object. If slot is within current count and its byte `+0x3b` is nonzero,
return. Copy 16 bytes from packet `+0x34` onto the stack and call helper
`0x1bda27` with packet and address object; nonzero AL returns. A nonnegative
slot outside count bypasses the first flag check and is not rejected by a
separate range guard later in this body.

Zero a 40-byte name scratch and copy from packet `+0x4b` with requested count
`min(packet[0x4a],31)` through the four-argument target at VA `0x1133958`.
For a negative candidate slot, choose old player count as the new slot and
call initializer `0x1de434`. Copy the name to record `+0x14` with destination
size 33/count -1, scan to NUL and set length byte `+0x10`. Initialize byte
`+0x12` to 15 and `+0x3b` to zero; copy packet `+0x34` address fields to
record `+0x98/+0x9c/+0xa0`. Ask helper `0x2924d2` on the supplied address
object for a field pointer and copy 21 bytes from it to record `+0xa8`.
Increment player count. There is no independently checked capacity limit
around this append; the initializer's storage policy remains external.

Raise global dword VA `0x123d734` to at least 3. When it was lower, a
global-object property comparison can additionally call helper `0xf21fb`
with CL=1. Set selected record byte `+0x3b` to one. Call registration helper
`0x1df192` with packet ID `+4`, inline block `+0x24`, local scratch name,
selected slot and byte results from helpers `0x1df064`/`0x1df047`. Copy packet
byte `+0x44` to record `+0x13`, then normalize its name through `0x1e01b5`.

Build and send type `0x90` to selected slot via the outgoing envelope guard:

| Packet field | Source |
|---|---|
| `+4`, byte | two-bit mask from helper `0x1ea87e` for indices 0/1 |
| `+5`, `+6` | byte results of helper `0x1ea88d` for those indices |
| `+7`, `+8`, `+9` | globals at VAs `0x129aa0c`, `0x123db2e`, `0x124737c` |
| `+0xa`, dword | manager dword `+0x68c` |
| `+0xe`, byte | low byte of player count |
| `+0xf` | variable player rows |

Each row is **28+nameLength bytes**: byte ID, record byte `+0x12`, low state
byte, dword ID, dword `+4`, 16-byte record block `+0x88`, name-length byte,
then exactly that many name bytes without an explicitly appended NUL.
Build one row per signed player count, without a pre-write packet-space
budget. Supplied send length is `15+sum(rowLengths)`. The envelope guard
can reject an oversized result after construction; it does not protect the
earlier ring-buffer writes or reconcile a count truncated to one byte.

Then send type `0x93`, length 116, containing the 16/10-dword arrays and
two scalar dwords described by the fixed-array receiver. Prepare type
`0x89` for the selected player with turn -1, and type `0x9f` with its address
fields and 21-byte fixed field. A later scheduling branch tests that `0x89`
turn for nonnegativity; its assigned -1 normally skips that branch. Finally
send both prepared packets to every slot except selected slot and local
slot, clearing checksum words before each envelope call. The add packet
uses `31+nameLength`, the contact packet 46 bytes. Notifications and optional
scheduling are external helper effects; envelope/transport return values
are not tested for successful delivery.

There is no body-level server-mode test or total input-size argument. Source
fields read by called validation/address/copy helpers can extend beyond the
direct reads above. See [player packet contracts](NETWORK-PLAYERS.md) for the
paired receivers and the numeric dispatch guards.

## State assignment and slot exchange

### `0x1d32ae` — assign_player_state (124 bytes)

ECX is a player-record pointer; three stack arguments are new 32-bit state,
source file and line. When state differs and debug byte VA `0x129aa2b` is
nonzero, log old/new values, player identity/name and caller location.
Then **always store** the supplied state in record dword `+0xc`, including
when unchanged or debug is disabled. Return with `RET 12`. No allowed-value,
pointer or transition-graph validation occurs; the log is not a transition gate.

### `0x1dde1a` — exchange_player_slots (445 bytes)

ECX and EDX are two signed slots. Return unless both are nonnegative, below
player count and different. Exchange references in global local/upstream slot
variables when either points at one of these slots; log resulting indices
when a tracked index moved. Use copy-construction helper `0x2789e` to save
the first record to stack storage, then assignment helper `0x27a9b` twice to
assign second to first and saved first to second. These calls establish a
helper-mediated exchange, not proof of raw memcpy or deep ownership semantics.

Also exchange two associated per-slot objects. Slot storage has **0xa010**
stride at VA `0x160db90`, with its second half at VA `0x1612b98` (difference
`0x5008`). Initialize two stack temporaries via `0x1bc756`, save the first
slot's halves via `0x1bc6bb`, assign the second slot's halves into the first,
and assign saved halves into the second through that same helper. Finally
call `0x1ea976` and `0x1df3f8`, check stack cookie and return. There is no
failure rollback or success boolean; copy-helper internals and cleanup of
their contained resources remain separate contracts.

## Selecting and preparing scheduled players

### `0x1e9437` — find_next_scheduled_player (57 bytes)

ECX points to a signed cursor and EDX is an exact turn value. Start at
cursor+1; scan upward for the first player whose dword `+8` equals the turn.
Write that slot back through the cursor, or -1 if the scan reaches count.
The check is signed slot<count; there is no lower-bound guard. Callers here
initialize the cursor to -1. It does not filter local slot, state, flags or
sentinel values, and does not remove the matching schedule.

### `0x1e9363` — begin_player_join_phase (126 bytes)

ECX is a slot. Require `0 <= slot < count` and global byte VA `0x125703f`
zero. Assign player state **8** with source location, set byte VA `0xb674486`
to one, and, when object VA `0x12a233c` is nonnull, call its virtual slots
`+0x38` and `+0x34` with argument 1. Invoke world helper `0x222a6b`, clear
dword VA `0xb674bb4`, and copy world clock `+0x78` to VAs `0xb674bb0` and
`0x12a229c`. Numeric phase, callback effects and clock units remain distinct
from proof that network joining succeeded.

### `0x1e9767` — begin_player_resync_phase (133 bytes)

Require the same slot and global-byte guards. Assign player state **9**,
clear byte VA `0x12a21aa`, set byte VA `0xb674487`, and call virtual slots
`+0x38/+0x34` with 1 on optional object VA `0x12a2340`. Invoke the same world
helper, clear VA `0xb674bb4` and write clock `+0x78` to VAs `0xb674bb0` and
`0x12a229c`. This body does not send state data or wait for an acknowledgment.

### `0x1ebfcf` — prepare_scheduled_players (396 bytes)

ECX supplies the turn used for ordinary scheduled-player selection. If the
pending-resync flag is nonzero, instead clear dwords VAs `0x12a229c` and
`0x123dc50`, and set VA `0x123dc4c` to world `+0x60` plus **2**. A client
calls the state-9 helper for a valid upstream slot; a server calls it for
every nonlocal slot. Set world dword `+0x64` and global VA `0x123d9f8` to
world `+0x60` and return. The supplied ECX turn is not used for that resync
branch's turn choice.

Without pending resync, repeatedly use `find_next_scheduled_player` from
cursor -1 to find records whose dword `+8` equals the supplied turn. Skip
local slot. For every other match, call the state-8 helper and format a
notification, displaying it when the record's current state is not 5.
If record byte `+0x38` is zero, call helper `0xa057a` with its dword ID,
byte `+0x12` and stack argument 1, then set that byte to one. Assign state 5,
call the state-8 helper again, optionally report `Set tts`, and update
VA `0x123d9f8` from current world turn before finding the next match.

With stable enabling conditions, this includes an **8 -> 5 -> 8** assignment
sequence, not one normalized transition. When the state-8 helper's global
guard disables it, its stores/callbacks are skipped but the direct state-5
assignment remains. No successful save, send, peer response or state agreement
is established by this preparation worker.

## Remaining boundary

The packet-validation, queue-insertion, record-copy/assignment and registration
helpers still have separate internal contracts. Contents of the XOR comparison
block, full state enum, inbound packet-size provenance, actual sender authority
and two-peer completion remain open. The row exchange and state writes above
are measured control flow, not runtime observations.
