# Multiplayer networking: an improvement design

<!-- procedure-contracts: 0x1c386a 0x1cee6a 0x1d04d6 0x1d8c57 0x1d9e1e 0x1da6b8 0x1da904 0x1e0373 0x1e9e6a 0x1ec91e -->

This page is a **design**, not a description of the shipped protocol. It takes
the measured constraints in [the network model](NETWORK.md) and [the networking
surface](NETWORK-SURFACE.md) and asks the engineering question those pages leave
open: *what would we build, where would it attach, and what would prove it
works?* Every number quoted as a constraint was read from the image or its
inventory; every proposed number is labelled as a choice.

Read [network model](NETWORK.md) first for the state machine and the desync
taxonomy, and [networking surface](NETWORK-SURFACE.md#measured-command-buffer-bounds)
for the measured bounds. This page does not repeat either.

## What the current layer costs

| Constraint | Measured value | Source | Consequence for a redesign |
| --- | ---: | --- | --- |
| Turn rate | 20 turns/s compile-time default (`BZCC_DEFAULT_TPS`); a high-TPS toggle is exported | installed `ScriptUtils.h`, [API reference](API-REFERENCE.md#enablehightps) | a turn is 50 ms at the default, 20 ms at 50 turns/s; nothing may assume one rate |
| Command append guard | resulting length **<1,404**, maximum 1,403 | `playertimestepinput.cpp`, RVA `0x1e0373`; [move contracts](NETWORK-MOVES.md) | a rejected append is silently skipped, with no established failure return |
| Capacity diagnostic | logs 1,444 when rounded allocation exceeds `0xffff` | same procedure, separate branch | this message does not report the ordinary append threshold |
| Packet assembly guard | projected extent >=1,444 or count >=32 flushes/begins a packet | `playerinputmanager.cpp`, RVA `0x1d9e1e` | batching policy; later assertions can return into continued execution |
| Length field | 16-bit | same guard | capacity diagnostics are not proof of a hard failure boundary |
| Growth unit | 64 bytes (`and ecx, 0xffffffc0`) | same guard | reallocation churn per turn |
| Session vocabulary | 375 string keys | VA `0x0117a69c` | the vocabulary is a string table; opcode numbering is not established |
| Join transfer | LZMA payload + 6 CRC words | `stjoinhandlers.cpp`, RVA `0x1ec91e` | the documented path transfers a full save; no delta path is visible |
| Join deadline | 120 s (`syncjoinwaitseconds`) | registrar RVA `0x1cee6a` | a slow transfer is a timeout, not a progress problem |
| Lag policy | `maxping` 750 | same registrar | unit unestablished; the name implies ms |
| Transport | RakNet 3.x, 344 export rows, statically linked | [export surface](EXPORTS.md) | not replaceable by swapping a DLL |
| Divergence signal | per-turn CRC, mismatch only | `netmgr.cpp`, RVA `0x1d04d6` | tells *that*, never *where* or *when first* |
| Received history comparison | 18 entries of base turn + 32 values; first unequal nonzero pair in a matching window | [control contracts](NETWORK-CONTROL.md) | bounded turn localization; producer, full-world coverage and object attribution unresolved |

Two of these are the real cost centres. The **strict 1,404-byte append threshold**
can silently omit an append from a busy turn, and the **limited divergence attribution**
does not identify which object or command caused a mismatch. A redesign that fixes
nothing else should fix those two.

## Goals, and what is explicitly out of scope

Goals, in priority order:

1. A turn's command set is either complete on every peer or the turn does not
   advance. No fabricated input, no silent local drop.
2. A divergence is localised to a turn and a bucket of objects before anyone
   opens a debugger.
3. A late join or a resync transfers a delta, not the world, and is verified
   after load.
4. The wire format is versioned and testable without the game.
5. Every change is adoptable in stages, each stage independently shippable.

Out of scope: client-side prediction of unit movement, server-authoritative
replication, matchmaking, and anything that changes the mission SDK surface.
Those are separate products; the exported API stays as it is
([API reference](API-REFERENCE.md)).

## Target architecture

Five layers, each with one owner and one testable contract. The names are
proposals; the boundaries are the design.

```
SessionControl   join handshake, manifest, resync, kick policy
SnapshotStore    keyframes, deltas, resume, post-load verification
Integrity        per-turn digest ring, divergence localisation
TurnChannel      per-turn command framing, chunking, dedupe, cap policy
Transport        reliable-ordered messages, MTU, RTT, NACK, pacing
```

The shipped engine already has all five concerns; they are interleaved in
`sessionmgr.cpp`, `playerinputmanager.cpp`, `playertimestepinput.cpp`,
`netmgr.cpp` and `stjoinhandlers.cpp`. The redesign is mostly a **separation**
job: give each concern an interface, then replace implementations behind it.

### Transport

Keep RakNet behind an interface for the first stage; do not pretend it can be
removed from the executable. The interface needs only:

```c
typedef struct NetTransport NetTransport;
int  net_open(NetTransport **out, const NetConfig *cfg);
void net_close(NetTransport *t);
int  net_send(NetTransport *t, uint8_t channel, const void *data, size_t len);
int  net_poll(NetTransport *t, NetEvent *out, int max_events, uint32_t now_ms);
uint32_t net_rtt_ms(const NetTransport *t, uint8_t peer);
```

Contract: `net_send` is best-effort and never blocks; `net_poll` returns
`MESSAGE`, `PEER_JOINED`, `PEER_LEFT`, `PEER_TIMEOUT` and nothing else. Ordering
and reliability are **TurnChannel's** job, because it knows which messages are
turn-critical and which are cosmetic. That split is what lets a later transport
swap keep the game logic untouched.

If the transport is replaced, the smallest viable shape is reliable UDP with a
32-bit sequence, a 64-packet selective-ack bitfield, NACK-driven retransmit and
a 1,200-byte payload target. TCP is not an option: one lost packet would stall
every channel, including the digest stream.

### TurnChannel: a turn as a transaction

Current behavior skips an ordinary non-wrapping append whose resulting command
length is >=1,404. Its separate capacity diagnostic prints 1,444; it is not
the failure feedback for that append. The replacement removes that cliff:

- **Chunking.** A turn's command blob is split into chunks of at most 1,200
  bytes. Header: `turn`, `player`, `chunk_index`, `chunk_count`, `total_len`,
  `seq`. Reassembly buffer: 64 KiB per `(player, turn)`; a chunk beyond that is
  refused before allocation.
- **Dedupe.** Key `(player, turn, seq)`. Receiving the same key twice is a
  no-op. This is what makes retransmission safe.
- **Deterministic cap.** If a turn still exceeds the cap, every peer drops by
  the same sort key — `(player index, seq)` — and the digest records the drop.
  The engine's current guard is local; a local drop is a divergence.
- **No fabricated moves.** Replace `FakeOneMove` with a *stall*: the turn waits
  until the missing input arrives or the lag deadline expires. On expiry, the
  peer is removed by an explicit session decision that every peer observes,
  not by a move invented on the server only.

The 1,404 guard is the compatibility path: keep it for peers that negotiate
protocol version 1, refuse it for version 2. A turn message should never be
sized by the old constant again.

### Integrity: a digest that localises

The shipped history comparator can identify a mismatch within a matching
32-value window; its history producer and object attribution remain unrecovered
([measured control bodies](NETWORK-CONTROL.md)). The proposed digest ring below
adds explicit state coverage, retained command context and object attribution.

Per turn, compute a 128-bit digest with these properties:

- **Order-independent.** XOR of per-object hashes, not a hash of an ordered
  list. Two peers that hold the same objects in different container order must
  agree, because container order is exactly the class of bug being hunted.
- **Incremental.** Each object's 64-bit hash is recomputed only when a field
  the digest covers changes; the turn digest is the XOR of the live set.
- **Bucketed.** Also maintain 16 bucket digests, keyed by `handle & 15`. A
  mismatch in bucket 7 names one sixteenth of the object space before any
  snapshot is compared.
- **Fixed record.** 4 bytes turn + 16 digest + 16 bucket digest + 4 command-set
  hash = 40 bytes. A 256-turn ring is 10 KiB per peer.

On mismatch, peers exchange the ring and find the **first** turn whose digest
differs. That is a binary search over history that already exists, not a new
recording. Then they exchange the bucket record for that turn and name the
first differing object handle in the bucket.

The engine's own CRC stays as a coarse sanity check; it is not replaced, because
removing a working signal before the replacement is proven is how a regression
becomes invisible.

### SnapshotStore: keyframes and deltas

- A keyframe every 600 turns (30 s at the default rate), retained 3 deep.
- A delta chain against the last acknowledged keyframe, capped at 600 turns.
- A join sends `keyframe + deltas + manifest hash + post-load digest`; the
  joiner verifies the digest after load and fails the join loudly on mismatch.
- A resync picks the last turn both peers agree on from the digest ring, then
  sends the nearest keyframe plus deltas. Full-world transfer becomes the
  fallback, not the default.
- The join deadline becomes a **progress** deadline: reset on every chunk, and
  report bytes remaining. A fixed 120 s wall clock cannot distinguish a slow
  link from a hung sender.

### SessionControl: identity before the first turn

Join handshake, in order, each step refusing with a reason code:

1. protocol version;
2. build identity (image hash);
3. content manifest hash over every file the simulation can read — ODF, CFG,
   AIP, BZN, Lua, pak contents, mod data;
4. mod list and load order;
5. keyframe/state offer.

`svar8` remains a cheap compatible subset for stock peers; it is not the
complete check. A mismatch must fail the join, never "repair" into a different
rule set.

## Wire format (protocol version 2)

One envelope for every message; little-endian, because the engine is x86-32 and
every peer is too.

| Offset | Size | Field | Meaning |
| ---: | ---: | --- | --- |
| 0 | 2 | `magic` | `0x5A42` ("BZ"), rejects stray traffic early |
| 2 | 1 | `version` | 2 for this design; 1 is the compatibility path |
| 3 | 1 | `type` | `TURN_CHUNK`, `DIGEST`, `NACK`, `JOIN_*`, `CONTROL` |
| 4 | 4 | `session` | random per session, rejects a stale peer |
| 8 | 2 | `player` | sender index |
| 10 | 4 | `turn` | 32-bit turn number; 0 until the session starts |
| 14 | 2 | `length` | payload bytes, excludes this header |
| 16 | 4 | `crc32c` | over header+payload, corruption only |
| 20 | … | payload | type-specific |

`crc32c` is **not** an anti-cheat mechanism. The shipped message "State
corruption or cheating detected" conflates corruption with cheating; a checksum
cannot distinguish them. Authentication, if wanted, is a separate keyed MAC and
a separate decision.

Turn chunk payload:

| Field | Size | Meaning |
| --- | ---: | --- |
| `chunk_index` | 2 | 0-based |
| `chunk_count` | 2 | total chunks for this `(player, turn)` |
| `total_len` | 4 | whole command blob |
| `seq` | 4 | per-player monotonic command sequence |
| `commands` | … | opcode + varint args, engine-defined |

## What changes in the binary or the mod

Anchors are evidence references, not patch sites in a source tree.

| Anchor | Current behaviour | Change |
| --- | --- | --- |
| `0x1e0373` `AddCmdData` | skips total >=1,404; mismatched timestep logs and continues; grows in 64-byte units | append to a chunked turn arena with explicit failure feedback and timestep policy |
| `0x1d9e1e` subpacket writer | flushes at projected extent >=1,444 or count >=32; later overflow assertions may return | explicit chunk continuation and a defined failure contract |
| `0x1d8c57` envelope check | total length 4..1,443; destination sentinel can suppress send; type is read for diagnostics | add version, session and declared-length validation |
| `0x1c386a` sync notice | schedules a resync | emit digest report, name first divergent turn |
| `0x1d04d6` CRC mismatch | logs and reacts | feed the ring, localise, then schedule |
| `0x1ec91e` join transfer | LZMA world + 6 CRC words | keyframe+delta offer, manifest hash, post-load digest |
| `0x1e9e6a` join deadline | fixed countdown | progress deadline with bytes remaining |
| `0x1da904` lost packet | request by turn | NACK with selective-ack bitfield |
| `0x1da6b8` `FakeOneMove` | fabricates a move | stall, then explicit removal |
| `0x1cee6a` registrar | session variables | new documented knobs (`net.turnmaxbytes`, `net.keyframeinterval`, `net.stallms`) |

Three of these can be done inside a mod without touching code that the engine
owns: the digest ring, the manifest exchange and the logging. They are stage 1
because they make every later stage measurable.

## Delivery plan

Each stage ships alone, is testable with two clients, and has a rollback.

| Stage | Change | Rollback | Exit criterion |
| ---: | --- | --- | --- |
| 0 | Digest ring + first-divergent-turn report + command log + manifest hash | disable the knobs | a planted divergence names the correct turn and bucket |
| 1 | Chunked turn channel, version 2 handshake, old peers on version 1 | negotiate version 1 | 10% loss, 200 ms jitter, no lost turn |
| 2 | Deterministic cap and stall-instead-of-fake | keep `FakeOneMove` behind a flag | both peers' accepted sets are identical for 10,000 turns |
| 3 | Keyframe/delta join and resume | full-world transfer | a join at a non-keyframe turn (6,300 with a 600-turn interval) transfers a delta smaller than one keyframe |
| 4 | Transport interface and a reliable-UDP implementation | RakNet behind the interface | same acceptance as stage 1–3 on the new transport |

The order is deliberate: instrumentation first, because every later claim is
otherwise unfalsifiable.

## Test matrix

| Axis | Values | What it catches |
| --- | --- | --- |
| peers | 2, 4 | per-peer ordering and fan-out |
| loss | 0, 1, 5, 10% | retransmit, dedupe, stall policy |
| jitter | 0, 50, 200 ms | jitter buffer and turn pacing |
| reorder | none, 10% | chunk reassembly |
| MTU | 576, 1,200, 1,500 | fragmentation boundary |
| late join | turn 0, 1,000, 6,300 | keyframe vs delta path |
| reconnect | drop 30 s, return | session identity and resume |
| content | one ODF byte changed, one Lua file changed | manifest completeness |
| determinism | x87 vs SSE build, two CPUs | float-branch divergence |
| soak | 8 h, 4 peers | ring growth, handle leaks, resync storms |

A test that only proves "no crash" proves nothing about lockstep. The pass
condition is **identical digest rings** at every turn.

## Effort, honestly

The stages are not equal. Stage 0 is instrumentation and can be done in days;
stage 1 is a protocol change with a compatibility path, weeks; stage 3 touches
save/load and the join path, where the corruption diagnostics live,
and is the riskiest; stage 4 is a transport replacement and should not start
before 0–3 are green. The largest unknown is not code volume but the engine's
determinism: if the simulation is not deterministic under the test matrix, no
transport will save it, and stage 0's digest is what will say so first.

## What this page does not claim

- It is not a recovered protocol. Complete message ordering, opcode enumeration
  and the state serialization schema remain unknown. The [state consumer](NETWORK-STATE.md)
  now establishes checksum 1b's CRC-32C kernel and same-buffer call arguments;
  the wire format above
  remains a proposal.
- The measured bounds are per-turn command buffers, not the packet MTU. Nothing
  here proves the engine's actual datagram size.
- The effort figures are planning estimates, not measurements.
- `maxping`'s unit is not established; the design treats it as a policy
  threshold, not a millisecond value.
- No implementation is claimed. Nothing on this page was compiled, linked or
  run against the game.

## Related

- [Network model](NETWORK.md) — transport, turn pipeline, resync, desync taxonomy.
- [Networking surface](NETWORK-SURFACE.md) — anchors, strings, netvars, bounds.
- [Export surface](EXPORTS.md) — why the transport is not a replaceable DLL.
- [Module inventory](MODULES.md) — the 21 network translation units.
- [API reference](API-REFERENCE.md) — the exported multiplayer functions a
  mission DLL can call.
