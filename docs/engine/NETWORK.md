# Network model: transport, lockstep turns, resync and desync causes

<!-- procedure-contracts: 0x191d81 0x1c2cd0 0x1c3791 0x1c386a 0x1c3a3b 0x1c4269 0x1cec70 0x1cee6a 0x1cfb15 0x1d04d6 0x1d2b41 0x1d3a62 0x1d451e 0x1d4b0d 0x1d7d7f 0x1d8ae7 0x1d8c57 0x1d93d7 0x1d9e1e 0x1da6b8 0x1da904 0x1e0373 0x1e0b5d 0x1e0dfc 0x1e1c1f 0x1e1e27 0x1e2a8f 0x1e32e6 0x1e3c0c 0x1e4184 0x1e445d 0x1e57ba 0x1e9e6a 0x1ec451 0x1ec91e 0x2a3fec 0x2a4099 0x2af8f5 0x2d7b10 0x333aeb -->

[Engine reference](README.md) · [Networking surface](NETWORK-SURFACE.md) · [Residual contracts](NETWORK-RESIDUAL.md) · [Sources](SOURCES.md)

This page explains how the shipped public 2.0.185 engine runs a multiplayer
game, where a desynchronisation can enter, what the engine already does about
it, and what a later agent should change first. It is written for the work that
follows: improving, extending or replacing the multiplayer path without
guessing at its contract.

Reviewed **2026-10-28**. **Observed** means bytes read from the named capture
or a document that quotes it; **inference** means a reading no execution
confirms; **inherited** means the historical 1.3.7.2 source pack describes the
same mechanism and the 2.0.185 image still carries it, but the behaviour has
not been re-established on this build. Addresses are RVAs on the capture unless
the text says VA.

## What the engine is

The multiplayer simulation is **host-seeded lockstep**: every peer runs the same
world from the same per-turn command stream, and the engine detects divergence
by comparing per-turn CRCs. It is not a state-replication shooter and not a
server-authoritative simulation with client prediction. Three consequences
follow directly, and they decide most of the design advice below:

- A peer's *local* state (hardware input, menu settings, selection, iteration
  order, random draws, wall-clock) must never change simulation state. Only the
  received command stream may.
- The transport's job is to deliver every peer's commands for turn `tW` to
  every peer, exactly once, before that turn is simulated. Late or missing
  commands are a correctness problem, not a latency problem.
- The received history comparator retains 18 records per player and can locate
  the first unequal nonzero pair in a matching 32-value window. That bounded
  history does not identify an object or establish the earliest divergence
  outside its window; [the exact control contracts](NETWORK-CONTROL.md) separate
  it from the resync scheduler and full state transfer.

RakNet is linked statically into `battlezone2.exe`: 344 export rows belong to
`RakNet` classes (`BitStream`, `PluginInterface2`, `USystemAddress`, NAT
punchthrough, `UDPProxyClient`, …), and the executable imports only the socket
and clock primitives it needs (`WSASocketA`, `WSAIoctl`, ordinal Winsock
entries, `timeGetTime`, `QueryPerformanceCounter`, `GetTickCount`). There is no
RakNet DLL to replace; a transport rewrite means replacing the layer above
these sockets and leaving the engine's own packet and session code in place, or
replacing both.

### The RakNet receive path, measured

Two adjacent procedures carry the transport's own file identities, so their
role is read from the executable rather than guessed from a class name.

| RVA | Bytes | Embedded identity | Measured shape |
| --- | ---: | --- | --- |
| `0x2a4099` | 8,972 | `e:\bigboat\bz2\source_3rdparty\raknet\source\rakpeer.cpp` | 2,406 instructions, 165 direct calls to 48 inventory targets, 47 indirect calls, one direct caller immediately below its start |
| `0x2af8f5` | 3,964 | `e:\bigboat\bz2\source_3rdparty\raknet\source\reliabilitylayer.cpp` | 1,076 instructions, 59 direct calls to 37 targets, 13 indirect calls, one direct caller at `0x2a408d` |

The second is reached from `0x2a408d`, which lies in a 173-byte helper at
`0x2a3fec` immediately before `0x2a4099`; the same helper also calls `0x2a4099`
at `0x2a4033`. The receive path therefore enters the reliability layer through
that small helper, not directly from the 8,972-byte body. The containment is a
measured row boundary, not an assumption about adjacency.

The literals in `0x2af8f5` name the reliability layer's receive work directly:
`incomingAcks.Deserialize failed`, `incomingNAKs.Deserialize failed`,
`incomingAcks minIndex > maxIndex or maxIndex is max value`,
`incomingNAKs minIndex>maxIndex`, `congestionManager.OnGotPacket failed`,
`CreateInternalPacketFromBitStream failed`,
`internalPacket->orderingChannel >= NUMBER_OF_ORDERED_STREAMS`,
`holeCount > 1000000` and `holeCount > typeRange/(DatagramSequenceNumberType) 2`.
Read together, they place ACK/NAK deserialisation, ordered-stream validation,
packet reconstruction, hole accounting and the congestion callback in this one
procedure. The surrounding bound `length <= 2 || buffer == 0` and the
`dhf.isValid==false` guard are the entry checks that precede that work.

This is still attribution, not a recovered signature: RakNet 3.x is statically
linked, the symbols are absent, and the class/method names are not in the
image. What is established is narrower and sufficient for a transport
replacement: the receive path runs from `rakpeer.cpp` into
`reliabilitylayer.cpp` at these two addresses, and the listed literals are the
observable contract of that hand-off. No runtime trace exists, so packet order,
threading and retransmission timing remain unmeasured.

### The session and master-server chain

`raknetmanager.cpp` owns the engine's own RakNet session wrapper. Five of its
procedures carry enough literals to separate the roles, and two of the links
between them are direct calls measured inside the caller's span.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1e445d` | 4,757 | 1,148 instructions, 54 direct targets, one direct caller | `Connect() to NatNegServerAddress began successfully...`, `Attempting connection to server at %s:%u`, `RakNet began DetectNATType() call...`, `Detected NAT Type: %s (%s) And External Address %s`, `Attempt to Open UDP forwarding failed, lost connection to server?`, the bounded `Too many (%d) loop iterations pumping RakNet TCP` and `... looking for RakNet packets` guards |
| `0x1e0dfc` | 3,619 | 969 instructions, 38 direct targets, one direct caller at `0x1e48c4` | `POST`, `/lobbyServer/`, `.bzn`, `BZCC`, `battlezone99mp.webdev.rebellion.co.uk` |
| `0x1e2a8f` | 1,014 | 209 instructions, 9 direct targets, one direct caller at `0x1e49b4` | `POST to master server, RESPONSE LOST @ wallclock %d`, `DELETE ...`, `GET ...`, `EMPTY RESPONSE`, `Error unregistering matchmaking from server` |
| `0x1e3c0c` | 1,400 | 350 instructions, 19 direct targets, three direct callers | `Raknet DeleteFromMasterServer - ERROR %d from socket()/connect()/send()`, DNS failure, `DELETE` |
| `0x1e57ba` | 1,225 | 336 instructions, 20 direct targets, seven direct callers | `Attempting connection to server at %s`, `Connect() to NatNegServerAddress began successfully...` |

The call sites sit inside the caller, not merely near it: `0x1e48c4` and
`0x1e49b4` both lie in `0x1e445d`'s span, and they are the sole direct callers
of `0x1e0dfc` and `0x1e2a8f`. The pump therefore owns the lobby HTTP client and
the response watchdog as its two legs. `0x1e3c0c` and `0x1e57ba` are separate
entry points with their own callers; no edge between them and the pump is
claimed here.

What this establishes is a topology, not a protocol: the NAT/connect pump
(`0x1e445d`) drives a lobby POST client (`0x1e0dfc`) and a response-loss
watchdog (`0x1e2a8f`), while unregister and NatNeg-connect live in sibling
procedures. The HTTP body layout, the lobby schema, the watchdog's timeout and
the threading model are not measured by this read.

The receiving end of that response is now measured where it lands: [server
browser contracts](NETWORK-BROWSER.md) retain the four bodies that copy the
response into a 1,406-byte row, check six document gates and fill up to 16
player rows. That page starts at the wrapper `0x1e763e`; the reporter
`0x1e1c1f` above is a different procedure with its own copy of four of the same
literals, and no edge between the two is claimed.

### Admission, send failure and teardown

Four of these procedures sit downstream of the pump, and one is a teardown
worker with no direct caller.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1e1e27` | 937 | 290 instructions, 15 direct targets, one direct caller inside `0x1e445d` | `REJECTED connect from %s:%d reason %d full %d crcOK %d` |
| `0x1e4184` | 505 | 155 instructions, 8 direct targets, five direct callers; two are inside `0x1e1e27` | `Raknet send failed. p=%08X len=%d pri=%d rel=%d chan=%d. BZ2Type %d`, the same fields in an `ERROR:` variant |
| `0x1e32e6` | 470 | 118 instructions, 8 direct targets, one direct caller inside `0x1e445d` | `failed reconnect`, `Raknet client connect failing with status code %d from identifier %d (%s) from %s` |
| `0x1e1c1f` | 520 | 130 instructions, 9 direct targets, one direct caller inside `0x1e2a8f` | `Raknet master server returned blank data`, `... data with parse error`, `... data with no object`, `Server POST session returned ERROR %s.` |
| `0x1e0b5d` | 671 | 177 instructions, 3 direct targets, no direct caller in the inventory | `BackgroundRelease`, plus the `DeleteFromMasterServer` socket/DNS/connect/send errors |

The measured edges are one-directional and local: `0x1e445d` calls the admission
gate at `0x1e53b6` and the reconnect reporter at `0x1e4b02`; the admission gate
calls the send-failure reporter at `0x1e1f64` and `0x1e21a9`; the response
watchdog calls the master-server parse reporter at `0x1e2d7d`. So a rejected
connection and a failed reconnect both touch the pump, while send failure is
reached from the admission path, not from the pump directly.

`0x1e0b5d` has no caller in the linear decode. `BackgroundRelease` and the
master-server errors place it on a shutdown path, but registration or indirect
dispatch may own the call; this page does not claim which. No state enum, no
transition table and no teardown order is recovered here.

### State identity, join admission and player teardown

A second group carries the session's own consistency checks and its player
lifecycle. These are not the per-turn world CRC (that is `0x1d04d6`); they are
the variable cache, the join validator and the leave path around it.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1d2b41` | 1,788 | 446 instructions, 14 direct targets, two direct callers | `network.session.ivar`, `network.session.svar`, `ERROR: CRC cache changed! %s -> 0x%08X != 0x%08X`, `UHOH: ivar %d REMOVED from memory`, `UHOH: ivar %d moved in memory`, ` .. now a string`, ` .. now a float`, `UHOH: ivar differs from cache: %s -> %d != %d` |
| `0x1d3a62` | 2,077 | 448 instructions, 26 direct targets, two direct callers outside the network module | `LOBBY`, `MPConnect string not valid`, `Game name is much too long to be valid, aborting join`, `Invite mods list not valid`, `Invite string not valid`, `Password not valid`, `Mod list returned from has size 0, invite failing` |
| `0x1c4269` | 2,511 | 578 instructions, 28 direct targets, ten direct callers | `--DeletePlayer at ts=%d on DPID %08X, serverPlayerDPID=%08X. ServerIdx=%d ToShell=%d`, `EntryLPS=%d EntryDPS=%d, WSD=%d WLD=%d`, `quitTimestep = %d`, ` = Leaving idx = %d, timestep to kill at = %d, entry state was %d`, `Switching to CLEANUP, player deleted`, `Bailing from init, player deleted` |
| `0x1d451e` | 729 | 184 instructions, 25 direct targets, one direct caller | `CLEANUP`, `Switching to CLEANUP, player in morgue`, `Bailing after INIT, player in morgue` |
| `0x1c2cd0` | 1,217 | 281 instructions, 36 direct targets, three direct callers | `(HOST)`, `(CLIENT)`, `Calling Delete Player Because Received Packet from %s %s`, `DELETEPLAYER received from server`, `DELETEPLAYER received from client` |

The leave path is connected: `0x1c2cd0` calls `0x1c4269` at `0x1c2e2d`, and
`0x1c4269` is also called by the NAT/connect pump at `0x1e51a5` and by the
reconnect reporter at `0x1e349a`. So the same deletion routine is reached from
a received `DELETEPLAYER` packet, from the pump and from a failed reconnect.
That is a topology fact, not a claim about which branch runs first.

The cache audit checks `network.session` variable-name hashes, registry-pointer
identity and cached integer values; it logs integer differences without repairing
them. These hashes identify **names**, not synchronized values. The complete
array dimensions, restoration workers and hash proof are in
[network variable contracts](NETWORK-VARIABLES.md). No evidence connects these
name keys to the per-turn world CRC. The join validator `0x1d3a62` is string-shaped only:
its callers are outside the network module, and the lobby packet layout it
consumes is not recovered here.

### Resync scheduling, measured

Two small procedures carry the scheduler's own log strings, and both are
reached from the packet handler above, not from a global timer loop.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1c3791` | 95 | 27 instructions, 4 direct targets, one direct caller inside `0x1c2cd0` | `-- Next Resync at tW=%d` |
| `0x1c3a3b` | 278 | 70 instructions, 9 direct targets, one direct caller inside `0x1c386a` | `Thinking about a resync at %d, but one's already scheduled for %d`, `-- Next Resync at tW=%d` |

The measured chain is `0x1c2cd0 -> 0x1c386a` at `0x1c3035`,
`0x1c386a -> 0x1c3a3b` at `0x1c3a31`, and `0x1c2cd0 -> 0x1c3791` at
`0x1c2fa7`. These are separate incoming dispatch cases: inner type `0x9a`
reaches the resync decider, and `0x91` reaches the small schedule writer.
The deletion case is `0x85`; sharing the dispatcher does not mean deletion
triggers resync. The decider also calls the outgoing envelope guard
`0x1d8c57`, establishing a send edge without excluding other state writes.
See the numeric routes and local guards in
[packet contracts](NETWORK-PACKETS.md#receive-routing).

Complete bodies now establish the 18-entry peer-history comparison, signed
turn thresholds, pending-turn queue and 8-byte `0x91` announcement in
[network control contracts](NETWORK-CONTROL.md#comparing-history-and-scheduling-a-resync).
This does **not** connect the history values' producer to the per-turn world CRC: `0x1d04d6`
(`CRC Mismatch %s`, `State corruption or cheating detected`) has a caller outside
`netmgr.cpp` and is not on this chain. The state-transfer CRC checks at
`0x1ec91e` are likewise separate; they sit behind `0x1d451e` and validate packed
and unpacked CRC words 1a/1b/1c during a join transfer. Three different checks
share the word "CRC" here, and this page keeps them apart.
The [state consumer](NETWORK-STATE.md) now proves that 1a/1b/1c each receive
the same entire buffer: three checksum entry points per packed/unpacked image,
not three disjoint regions. Its error branches call diagnostics without a
local unconditional abort; termination depends on those callees.

### Packet validation and command dispatch

The envelope guard `0x1d8c57` is already anchored above; these three procedures
are what surrounds it.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1cfb15` | 719 | 203 instructions, 13 direct targets, 17 direct callers | No literal beyond the `netcommands.cpp` path; it calls `0x1d8c57` at `0x1cfdb0` |
| `0x1d8ae7` | 136 | 40 instructions, 4 direct targets, two direct callers | `State from server is corrupt :( Cannot continue...` |
| `0x1cec70` | 380 | 112 instructions, 9 direct targets, four direct callers | `ERROR: Could not find NetIVarCRCs[%d], hash 0x%08X`, `Could not find src NetSVarCRCs[%d], hash 0x%08X` |

The complete body now identifies `0x1cfb15` more narrowly than its fan-in did:
it constructs a role-dependent player leave/kick command, type **`0x8c`**, rather
than serving as a generic dispatch wrapper. Its fields and the send chain are
documented in [packet contracts](NETWORK-PACKETS.md). The envelope guard accepts
lengths **4..1443 inclusive** with an unsigned subtraction/range check; the type
byte is used in the error message and does not index a type/size table here.

The corrupt-state abort `0x1d8ae7` is reached from the admission gate `0x1e1e27`
at `0x1e20a8` and from one other packet path. Its literal says the peer cannot
continue; this page does not claim it is the only fatal path.

`0x1cec70` restores session variables using 384 integer name hashes and up to
160 string-name hashes. It also sets item flag bit 0, applies cached overrides
and resets related state. Missing-key messages are error branches inside that
worker, not its whole behavior. Its per-index policy is documented once in
[network variable contracts](NETWORK-VARIABLES.md).

### The NetVar CRC tables, as far as the bytes show

A second lookup site lives in `netvars.cpp`, not `netcommands.cpp`, and its
message differs by more than the file path.

| RVA | Bytes | Measured shape | Literals that identify it |
| --- | ---: | --- | --- |
| `0x1d7d7f` | 195 | 49 instructions, 4 direct targets, three direct callers; two share one caller, the third has no inventory owner | `Could not find src  NetIVarCRCs[%d], hash 0x%08X` (double space, no `NetSVarCRCs` variant) |

The complete body of `0x1d7d7f` is a **rate-limited cache-restoration worker**:
when unsigned `now-last >= 3000` caller time units, it overwrites differing
registry integers from cached values. The unit is not established as milliseconds.
That changes the reading of its miss string: this procedure can mutate state.

`NetIVarCRCs` and `NetSVarCRCs` are arrays of **case-folded variable-name keys**.
The registrar calls the same routine used for ODF keys, and all **544** keys
agree both with complete-name hashing and with the audit's seeded decimal-suffix
route. The array locations, naming rules and key proof are retained in
[network variable contracts](NETWORK-VARIABLES.md). Per-turn world-CRC folding
remains unresolved; a name-key match is not a world-state checksum.

## The pieces, and where they live

The build names 21 translation units in `network`; each name is recovered from
its own `__FILE__` literal, so the list is a lower bound on the module.

| Area | Translation units | What the code owns |
| --- | --- | --- |
| Session and hosting | `sessionmgr.cpp`, `raknetmanager.cpp`, `raknetserverbrowser.cpp`, `joinblocker.cpp`, `stjoinhandlers.cpp` | lobby, session state machine, RakNet peer/room, join blocking and the state transfer a joiner receives |
| Turn input | `playerinputmanager.cpp`, `playertimestepinput.cpp`, `inpacket.cpp` | per-player move lists keyed by timestep, command payloads, application of received packets |
| Packet plumbing | `packetiomanager.cpp`, `cachedmovepacket.cpp`, `netcommands.cpp` | packet type/size envelope, cached move records, command serialisation |
| Divergence checks | `netmgr.cpp`, `filecrcs.cpp`, `filestocheck.cpp` | per-turn CRC comparison, file/asset CRCs, protected asset list |
| Variables and chat | `netvars.cpp`, `chatline.cpp`, `playermgr.cpp` | `network.session` variable families, network chat, player rows |
| Shell/adjacent | `gamespyirc.cpp`, `gamespyvoice.cpp`, `mpvehicles.cpp`, `recylist.cpp`, `mpvehicles.txt` helpers | IRC/voice and the multiplayer vehicle/recycler lists |

`NETWORK-SURFACE.md` lists every file and the anchored procedures; the machine
record is `_BZ_REA/evidence/deep/network/network-surface.json`.

### Address anchors

| RVA | Evidence | Reading |
| --- | --- | --- |
| `0x1c386a` | `push "Sync error noticed at timestep %d for %s"`, `push "Thinking about a resync at %d"`; context `inpacket.cpp` | notices a disagreement and calls the scheduler; the separate schedule writers at `0x1c3791` and `0x1c3a3b` are described above |
| `0x1d04d6` | `push "CRC Mismatch %s"`; context `"State corruption or cheating detected"`, `netmgr.cpp` | CRC comparison failure path |
| `0x1d4b0d` | `push "UHOH: GameObj desynch: team #%d != userTeam# %d…"` plus nine related `UHOH: Player net index…` checks | object/player identity validator: team, net index and DPID consistency |
| `0x1ec91e` | `push "ERROR... packed CRC 1a mismatch %08X %08X"` (and 1b/1c, unpacked 1a/1b/1c), `LockStepSave`, `LzmaUncompress failed`; `stjoinhandlers.cpp` | join state transfer: decompress, unpack, verify six CRC words, load |
| `0x1ec451` | `push "Adding player %s from join packet at index %d"`, host-state reconciliation strings | join player-row creation and reconciliation against the host |
| `0x1e9e6a` | `push "Sync Join Timeout Expired"`, `"Only %d seconds left to sync join"`; `sessionmgr.cpp` | join-sync deadline and countdown |
| `0x1d8c57` | `push "Error: packet type 0x%02X has size %d, out of range"`; `packetiomanager.cpp` | packet envelope validation |
| `0x1d9e1e` | `push "Subpacket overflow! (%d %d / %d)"`; `playerinputmanager.cpp` | subpacket writer bound |
| `0x1e0373` | `push "Command data buffer overflow - cur %d + new %d exceeds MAX_PACKET_SIZE(%d)"`, `"AddCmdData has m_Timestep %d != %d timestep"`; `playertimestepinput.cpp` | per-turn command buffer and its timestep guard |
| `0x1da904` | `push "Send lost packet request at %d with %s"`; `playerinputmanager.cpp` | gap recovery for the move stream |
| `0x1da6b8` | `push "Request to fake move that is present for idx=%d timestep=%d posn=%d"` | synthetic move inserted to keep a lagging peer moving |
| `0x1d93d7` | `push "!!!Server FakeOneMove'd ahead of ours (%d now, %d head) for timestep %d"` | server advanced a peer past its own head |
| `0x2d7b10` | `"Deleting a protected network variable '%s' -> 0x08X"`, `varitem.cpp` | netvar registry: protected/non-deletable entries |
| `0x333aeb` | `"CRC collision with a protected network variable"`, `varitem.cpp` | netvar name-hash collision guard |
| `0x191d81` | `"Sync join packet could not be loaded… host is cheating"`, `worldpart.cpp`, `StartSync`, `RequestSTJoinLoad` | fatal join-load path in the world/shell glue |
| `0x1cee6a` | registers `network.session.syncjoinwaitseconds`, `maxping`, `highbandwidthserver`, `namecrc` and the rest of the family | the netvar registrar: names, defaults and storage for this layer |

The remaining anchors — HELO, delete-player, state-corrupt, save overflow, lag
and message names — are in the generated table with their nearest procedure.

## The state machine and its vocabulary

A contiguous array of 375 string pointers sits at VA `0x0117a69c` (RVA
`0x39a69c`). It begins with
`GameStats\Game Ended`, carries the whole join/status vocabulary and ends with
the session-failure names. The four resync keys — `AboutToResyncStr`,
`DoingResyncStr`, `DidResyncClientStr`, `DidResyncServerStr` — occupy indices
298–301, which is what identifies the array as the session message key table.
The table is **observed**; its consumer is **inference**: a session state
machine keyed by these positions, expanded to localized text at runtime.

The same table names the join and failure states a later agent needs when
reading a log:

| Range (approx.) | Keys | Meaning |
| --- | --- | --- |
| 69–87 | `CheckingStr`, `ClientLoadedStr`, `WaitingGSStr`, `ServerWaitSyncStr`, `BadPasswordStr`, `BadVersionStr`, `TimedOutStr`, `ServerFullStr`, `NoNetworkStr`, `FindingNetworkStr`, `ScanningSessionsStr` | handshake and lobby states |
| 115–135 | `ClientBadAssetsStr`, `SyncError2Str`, `IsLagged1/2Str`, `HitBadPingStr`, `ClientBadPingStr`, `MaxPingStr` | asset and latency rejection |
| 284–301 | `NoPacketsReceivedStr`, `CantOpenSocketsStr`, `ServerNotPongingStr`, `ClientNotPongingStr`, `GoodbyeAllStr`, `TeamUserWrongDPIDStr`, `TeamWrongTeamStr`, `FakingMovesStr`, the four resync keys | late-session degradation and resync |
| 345–351 | `MovelagQuit1/2Str`, `ExcessLagStr`, `DelPlayerStr`, `QuittingStr`, `SyncJoinTimeout1/2Str` | lag-driven removal and join timeout |

The presence of `FakingMovesStr` next to the resync keys is not an accident:
the same subsystem that fakes moves for a lagging peer also owns the resync
decision. Lag and desync are handled by one policy layer.

## A turn, as the evidence describes it

The pipeline below is **inference assembled from named procedures and strings**.
No decompiled control flow proves the ordering; each step names the object that
implements it.

1. **Capture.** `PlayerInputManager` collects the local player's move/command
   for the next timestep. `PlayerTimestepInput::AddCmdData` logs a mismatched
   timestep and **continues**. For ordinary non-wrapping lengths it silently
   skips the append when the resulting length is **>= 1404**. The independent
   capacity diagnostic and packet flushing policy are detailed in
   [move contracts](NETWORK-MOVES.md).
2. **Distribute.** Commands travel in a per-player, per-timestep list. Missing
   ranges are requested (`Send lost packet request at %d`), and a peer that has
   not produced its move can receive a synthetic one (`FakeOneMove`) or be told
   the server already moved ahead (`!!!Server FakeOneMove'd ahead of ours`).
3. **Apply.** Received packets enter through `InPacket`; the session layer
   applies the turn's commands and advances the world. A join resets the move
   table for the join point (`ST_JOIN calling ClearMovesForTimestep`), which is
   why a late joiner cannot simply inherit the current turn's move history.
4. **Verify.** After the turn, `NetManager` compares the per-turn CRC. A
   mismatch logs `CRC Mismatch %s` and `State corruption or cheating detected`;
   the object validator logs the `UHOH: GameObj desynch` family when a team,
   player index or DPID disagrees.
5. **React.** `InPacket`'s sync path logs `Sync error noticed at timestep %d for
   %s`, then decides whether to schedule a resync. If one is already scheduled
   it says so and keeps the earlier turn (`Thinking about a resync at %d, but
   one's already scheduled for %d`). The scheduling arithmetic adds `0x32` (50)
   before comparing, which reads as a one-second guard at 50 turns/s — the unit
   is **inferred**.
6. **Resynchronise.** `AboutToResync → DoingResync`, then the server path
   (`DidResyncServer`) or the client path (`DidResyncClient`), ending in
   `WaitingForResync` while the state transfer completes. The server sends a
   compressed save (`LockStepSave`, LZMA via `LzmaLib.dll`), the client
   decompresses and compares three checksums over each packed/unpacked buffer.
   The [measured consumer](NETWORK-STATE.md) logs failures and invokes reporting
   or diagnostic helpers; its subsequent instructions remain reachable if
   those helpers return. This does not prove automatic rejection or recovery.

## Integrity checks the engine already performs

| Check | Location | What it catches |
| --- | --- | --- |
| Per-turn state CRC | `netmgr.cpp`, RVA `0x1d04d6` anchor | any simulation divergence the CRC covers |
| Packed/unpacked join CRCs (3 + 3) | `stjoinhandlers.cpp`, RVA `0x1ec91e` | corrupt or truncated state transfer, not live divergence |
| Object/player identity | `netmgr.cpp` validator, RVA `0x1d4b0d` anchor | team, net-index and DPID disagreement after a join or removal |
| Host-state reconciliation | `stjoinhandlers.cpp`, RVA `0x1ec451` | a joiner whose index/team does not match the host's table; it moves or kicks the row |
| File and asset CRCs | `filecrcs.cpp`, `filestocheck.cpp`, `AssetsOk/Bad` keys, `svar8` check ODF (inherited) | different game content between peers |
| Protected netvar names | `varitem.cpp`, `0x2d7b10`, `0x333aeb` | deletion of a network variable that must survive; name-hash collisions |

The static history comparator can name a mismatching turn within one matching
32-value window, skipping pairs with a zero value. It does not locate an object
or establish the first divergence across the whole session. Previous VRV traces
remain evidence of what those runs logged; they do not override the newly
decoded [history and scheduling bodies](NETWORK-CONTROL.md).

### The buffer bounds, measured

The [surface page](NETWORK-SURFACE.md#measured-command-buffer-bounds) inventories
comparison and log immediates. The complete branches are now decoded in
[move contracts](NETWORK-MOVES.md); a nearby pushed number is not necessarily
the limit checked on the ordinary append path:

| Path | Comparison | Reported | Meaning |
| --- | ---: | ---: | --- |
| `playertimestepinput.cpp` append | unsigned total `>= 0x57c` = 1,404 | none on this branch | skip the append; admitted ordinary total is at most 1,403 |
| Same body's capacity diagnostic | rounded capacity `> 0xffff` | `0x5a4` = 1,444 | separate log/assert path, unreachable for ordinary non-wrapping admitted append sizes |
| `playerinputmanager.cpp` packet builder | projected extent `>= 0x5a4` = 1,444, or packet count `>= 32` | 1,444 in later diagnostic guards | flush and begin a packet; later overflow assertions can return into continued execution |

Two more numbers follow from the same procedure and are worth knowing before instrumenting it.
The length and capacity fields are 16-bit. The grown capacity is rounded with
`and ecx, 0xffffffc0`, so allocation grows in 64-byte units. A late assertion is
not a guaranteed rejection if its handler returns. Neither allocation extent
nor a printed 1,444 establishes an admitted 1,444-byte command or packet.

The object the guard reads is a per-player, per-timestep buffer: a timestep at `+0xc`, a heap
pointer at `+0x10`, the current length at `+0x14` and the capacity at `+0x16`, both 16-bit. The
`AddCmdData has m_Timestep %d != %d timestep` diagnostic compares the incoming
timestep against `+0xc`, but **does not refuse or retag the append**. It proceeds
to the size check. Code that treats that message as proof of a dropped command
would infer behavior the branch does not implement.

## Reading a failure: log line to diagnosis

| Log evidence | What it establishes | Next check |
| --- | --- | --- |
| `CRC Mismatch %s` / `State corruption or cheating detected` | the checked world state differed | dump the digest ring on both peers and find the first differing turn |
| `Sync error noticed at timestep %d for %s` | the engine noticed at this turn | treat it as the end of the search window, not the cause |
| `Thinking about a resync at %d, but one's already scheduled for %d` | a repair is pending; the second error did not move it | verify the scheduled turn was honoured and both peers resynced |
| `AboutToResyncStr` … `DidResyncClient/ServerStr` | resync state transitions | correlate with both peers' logs and the state-transfer result |
| `Sync Join Timeout Expired` / `Only %d seconds left to sync join` | the joiner missed the deadline | measure transfer size and duration; check `syncjoinwaitseconds` |
| `State from server is corrupt` / `LzmaUncompress failed` | the join payload failed decompression or a CRC word | distinguish sender bug from truncation; verify all six CRC words |
| `Sync join packet could not be loaded` | fatal load failure in the shell/world glue | compare builds and content manifests before retrying |
| `AddCmdData has m_Timestep %d != %d timestep` | a command was refused for the wrong turn | trace the sender's turn numbering across the join boundary |
| `Command data buffer overflow` / `Subpacket overflow!` | a turn's payload exceeded its buffer | count commands per turn; merge or cap deterministically |
| `Send lost packet request at %d` | a gap in the move stream | measure loss and the accepted command sets per turn |
| `Request to fake move` / `!!!Server FakeOneMove'd ahead` | lag repair produced a synthetic or skipped move | check whether the repair is identical on every peer |
| `UHOH: GameObj desynch` / `UHOH: Player net index` | team, player index or DPID disagree | inspect the last join/leave and any mod handle remap |
| `MovelagQuit` / `ExcessLag` / `ClientNotPonging` | a peer was removed for lag | separate a policy kick from a divergence |

## MPI-specific variables that change simulation behaviour

The historical table in `vars.txt` documents the Instant Action and strategy knobs
that are host-owned. They are inherited semantics, but the 2.0.185 image still
carries the variable families; a client that reads a local copy of any of these
inside the simulation is outside the lockstep contract.

| Variable | Effect (inherited) | Why it matters for sync |
| --- | --- | --- |
| `ivar13` | CPU team race | must come from the host; a client-side race choice changes spawns |
| `ivar20` | multiworld frequency | pacing of prediction/visual worlds; changing it locally changes turn spacing |
| `ivar21`, `ivar22` | CPU turret / other-unit AI skill | AI decisions are simulation state |
| `ivar23`, `ivar24` | scrap cheat level (human / CPU) | economy divergence appears as a later CRC mismatch |
| `ivar25` | locked AI race (MPI) | a local override changes the enemy composition |
| `ivar28` | lifespan of a non-player pilot | timing of unit removal |
| `svar3` | AIP base name | different plans on different peers |
| `svar6` | starting-force file | different initial units |
| `svar8` | extra asset-check ODF | content verification coverage |
| `svar10` | alternate `aiplist.txt` | different AI plan set |
| `svar12` | CPU recycler base name | different CPU races available |

## Where desynchronisation enters

The taxonomy is ordered by how much evidence exists for it in this engine, not
by how often it is discussed in the community. Each entry names the mechanism
and the check or trace that would confirm it.

### 1. Peer-local state inside the simulation (highest confidence)

The lockstep contract allows only the command stream to affect the world. Any
code path that reads local input, a local menu setting, a local selection or a
local hardware key inside the simulation breaks that contract even when both
peers run the same binary.

- VRV's own MPI work found and fixed instances: `Strategy02::PreGetIn` and
  `StratInstant::PreGetIn` changed an allied AI pilot's team in visual-world
  callbacks; a hull/velocity hook clobbered `ECX` after `SetPredictionCounterpart`
  and reset orders/audio every second; the Jet HUD compared world-local player
  handles across worlds. These are **reported, reproduced and fixed** in the
  mod, and they demonstrate that the class is live in this engine, not
  hypothetical.
- The engine itself exposes the local-only surfaces that make this easy to get
  wrong: `GetAsyncKeyState` is imported and used by input code; the console has
  `options.instant.*` and hardware bindings; `network.session.ivar` values are
  host-owned while `civar/csvar` are per-client.
- **Check:** for every branch in simulation code, ask whether its inputs exist
  on both peers at the same turn. A branch that reads a local device, local
  selection or local UI state is a desync waiting for a divergent input.

### 2. Command-stream timing, loss and overflow

The move stream is per-player and per-timestep, and the engine has explicit
recovery machinery: lost-packet requests, `FakeOneMove`, `ClearMovesForTimestep`
on join, and three buffer-bound logs. Every one of those is also a place where
peers can disagree if the recovery decision differs.

- `AddCmdData has m_Timestep %d != %d timestep` means a command arrived for the
  wrong turn and was refused. If the refusal is local-only, the command is
  silently missing on one peer.
- `Command data buffer overflow` and `Subpacket overflow!` mean the turn's
  payload no longer fits. The bound check prevents memory corruption; it does
  not guarantee that both peers dropped the same command.
- `FakeOneMove` is a server-side repair: it fabricates a move so a lagging peer
  can keep up. The logs around it (`!!!Server FakeOneMove'd ahead of ours`,
  `Uhoh- overwriting moves at timestep m %d vs arg %d`) show the cases where the
  repair collides with real input.
- **Check:** instrument sender and receiver with `(player, timestep, sequence,
  byte length, accepted/dropped)` and compare the accepted sets per turn.

### 3. Content and mod divergence

`filecrcs.cpp` and `filestocheck.cpp` exist because the engine knows peers can
run different files. The message table carries `AssetsOkStr`, `AssetsBadStr`,
`ClientBadAssetsStr`, `HitBadAssetsStr` and `DupFilesStr`; `svar8` (inherited)
lets a mod supply an ODF listing extra files to check; `network.session.mymodchanged`
records that the local mod set changed.

- A mismatch that the check does not cover (Lua, CFG, an AIP, a new pak, a
  different load order) is invisible to the CRC of the simulation until it
  changes behaviour.
- **Check:** exchange a complete manifest (every file the simulation can read),
  not just the ODFs the stock check lists. Fail the join, do not "repair" it.

### 4. Join, leave and rejoin transitions

Joining mid-game is a state transfer plus a move-table reset. The engine
reconciles the joiner's player row against the host (`Moved player %s from join
index %d to %d to match host`, kicks for a missing row) and clears moves for
the join timestep. The measured arrival side of that transition is in
[handshake contracts](NETWORK-HANDSHAKE.md): a deferred snapshot defers the
1,024-byte comparison block until local record byte `+0x45` is set, roster
registration appends rows without an independently checked capacity limit, and
slot exchange runs through copy/assignment helpers at a `0xa010` stride rather
than a raw swap. A mod that keeps its own handles, jobs or timers across that
transition can hold identities the engine has just renumbered.

- The VRV reports document exactly this class: save/HNT tails that store handles
  must remap them after load; `Test-MpiRules` covers remapping and truncated
  snapshots, but a real two-client join remains the acceptance gate.
- **Check:** after every join/leave, compare the mod's handle table with the
  engine's player rows and object handles before the next turn is simulated.

### 5. State-transfer corruption (join failure, not divergence)

The [received-state consumer](NETWORK-STATE.md) compares three packed and
three unpacked checksums before passing the unpacked allocation to state
helpers. `LzmaUncompress failed` and checksum mismatch diagnostics are present,
but this body's control flow continues if reporting/assertion helpers return.
The separate `Sync join packet could not be loaded` path belongs to the world
loader and does not make every earlier checksum mismatch provably fatal.
Transfer integrity and live simulation divergence remain distinct questions.

### 6. Engine-side determinism hazards

- **Iteration order.** Handles, player indices and container order are visible
  to gameplay. The engine's own validator assumes team/net-index/DPID
  consistency, and VRV had to make ObjectScan, Hunt cohorts, group allocation
  and scavenger pool selection deterministic. Any new code that iterates a
  pointer-keyed container inherits the same hazard.
- **Random draws.** A random draw consumed in a different order, or a different
  number of times, diverges silently. VRV's rule — one draw per nonempty search,
  deterministic tie-breaks — is the pattern to copy.
- **Floating point.** The build is 32-bit MSVC and uses x87/SSE depending on the
  translation unit. Cross-CPU floating-point differences are a known lockstep
  hazard; this capture does not prove whether the simulation is float-clean.
  Treat every float comparison used for a branch as suspect until a two-CPU test
  proves it.
- **Wall clock.** `GetTickCount`, `QueryPerformanceCounter`, `timeGetTime` and
  `Sleep` are imported and are legitimate outside the simulation. Inside it,
  they make the turn depend on the machine.
- **Developer-known hazards.** Two literals say it outright: `Fixme. Armory
  Rally Nav needed to be rebuilt. Can cause sync errors.` and the factory
  equivalent. Nav/rally state rebuilt on one peer only is a documented desync
  source in the shipped code.

### 7. Resync policy itself

`Thinking about a resync at %d, but one's already scheduled for %d` records
suppression when the earliest nonnegative pending turn precedes the proposed
current-turn-plus-50 candidate. Equal or later pending turns do not take that
branch; this is not a blanket cooldown. The comparator separately requires a
signed turn difference greater than 64 from its previous notification.
Queue removal, missed-turn handling and successful recovery remain unrecovered.
`network.session.syncjoinwaitseconds` and
`Sync Join Timeout Expired` bound the join path: the registrar at RVA
`0x1cee6a` registers `syncjoinwaitseconds` with the initial value **120**
(dword at VA `0x0123db1c`) and `maxping` with **750** (dword at VA
`0x0123db10`). The wait is read as seconds from the name and the join countdown;
the `maxping` unit is not established, and the name implies milliseconds.
`sync lag kick`, `MovelagQuit`, `ExcessLag`, `ClientNotPonging` and
`ServerNotPonging` bound how long a slow peer is tolerated. Those thresholds are
gameplay policy as much as network policy: a peer kicked at the wrong moment
looks like a desync to the other players.

## Recommendations, in the order they pay off

### 1. Measure before changing anything

The shipped comparator identifies a mismatching turn within a retained window,
without an object-level explanation or evidence of which peer was right.
Extend diagnosis beyond that bounded history, in this order:

1. A per-turn digest over the simulation-visible state: object count, per-object
   `(handle, class, team, position, health, ammo, order)`, RNG state, pending
   command set. Hash it with the engine's own CRC or a stronger hash.
2. A ring buffer of the last N turns of `(turn, digest, command set, snapshot
   handle)` on every peer. On mismatch, dump the ring from both peers and diff
   the *first* differing turn, not the turn the engine noticed.
3. A sender/receiver log of `(player, turn, sequence, size, accepted)` for the
   command stream, and a resync log with `(turn, digest, cause, schedule)`.
4. A content manifest at join: every file the simulation can read, with hashes.

None of this needs a protocol change, and all of it makes the rest testable.

### 2. Enforce the lockstep contract mechanically

- Simulation code may read only: world state, the turn number, the command set
  for that turn, and seeded deterministic randomness. Ban device input, local
  settings, local selection, wall clock and host-only flags from that call path.
- Put every gameplay-affecting decision in world 0. Prediction/visual worlds may
  read world 0 and may not write shared state; VRV's world-0 guard is the
  working precedent.
- Make ordering explicit: sort by `(team, place, class, handle)` and break every
  tie by a synchronized key. Never iterate a hash/pointer container for a
  gameplay decision.
- Seed RNG from `(world seed, turn, purpose)` so a replay consumes identical
  draws. Keep "one draw per decision" as a review rule.
- For floats: either prove a translation unit is deterministic across the
  supported CPUs, or quantize the values that gameplay branches on. Do not
  assume x87 and SSE agree.

### 3. Harden the command stream

- Treat the per-turn command set as a transaction: `(player, turn, sequence)`,
  deduplicated, bounded, acknowledged. The engine already has lost-packet
  requests and `FakeOneMove`; instrument both before deciding whether to keep
  them.
- Make drop decisions identical on every peer: if a command cannot fit, every
  peer must drop the same command at the same turn, and the digest must say so.
- Prefer replay-from-snapshot over fabricated moves when a peer falls behind.
  A fabricated move is a guess; a rewind to the last common snapshot is a
  defined state.
- Keep the mod's commands inside the engine's native history (VRV's
  `MpiIntent`/HNTM work) so ordering and dedup are the engine's, not a second
  transport's.

### 4. Make content identity part of joining

- Hash every file the simulation can read, not only ODFs. Include Lua, CFG, AIP,
  BZN, pak contents and the mod's own data.
- Compare before the first turn; reject with a clear message. Do not let a
  mismatched peer "resync" into a different rule set.
- Keep `svar8`'s check-ODF mechanism for mods that want a cheap stock-compatible
  list, but do not treat it as complete.

### 5. Improve recovery, but treat it as recovery

- Add a digest to the resync payload so both peers can prove convergence after
  the transfer. A resync that silently leaves the worlds different is worse than
  a visible disconnect.
- Keep a snapshot ring so recovery can rewind to the last turn both peers
  agreed on, instead of always transferring a full save.
- Log the resync cause with the first divergent turn from the ring buffer, so
  repeated resyncs stop being opaque.
- Bound the resync rate and surface it in the UI; a resync storm is a bug, not a
  network condition.

### 6. If the transport is replaced

RakNet 3.x is old, statically linked and not separable from the executable. Two
viable shapes, with different costs:

| Shape | What it keeps | What it costs | When to choose it |
| --- | --- | --- | --- |
| Lockstep on a new transport (ENet, GameNetworkingSockets, a custom reliable-UDP layer) | determinism work, command stream, resync | you must keep every peer's command set complete and ordered; late join still needs a state transfer | the simulation can be made deterministic and the player count stays RTS-scale |
| Host-authoritative replication with prediction | no determinism requirement for peers | bandwidth for unit state, rollback/prediction for every interactive unit, much larger rewrite | determinism cannot be achieved or the player count/scale grows |

For this engine, the first shape is the smaller and safer change: the command
stream, per-turn CRC, resync states and state transfer already exist, and the
mod's own investigations have already paid part of the determinism cost. The
second shape only makes sense with a budget for a new simulation boundary, not
as a transport swap.

The recommended changes above are specified at the wire level in
[the improvement design](NETWORK-IMPROVEMENTS.md): message envelope, chunked
turn framing, the digest ring, keyframe/delta join, and the delivery plan.
This page remains the description of the shipped layer; that page is the change
proposal and clearly labels what is measured versus chosen.

A staged migration that keeps the game playable:

1. **Instrument** (digest, ring buffer, command log, manifest) without changing
   behaviour.
2. **Encapsulate** the socket/packet layer behind one interface; keep RakNet as
   the first implementation.
3. **Define** the turn contract (command encoding, digest, join snapshot,
   resync payload) and test it with two clients on one machine.
4. **Replace** the transport under that contract, then remove RakNet.
5. **Only then** consider prediction or an authoritative mode.

## What a later agent should read first

| Question | Start here |
| --- | --- |
| Which procedure logs a sync error or schedules a resync? | RVA `0x1c386a`, anchor `sync-error`/`resync-decide` in [the surface page](NETWORK-SURFACE.md) |
| Where is the per-turn CRC compared? | RVA `0x1d04d6`, anchor `crc-mismatch` |
| Where is the joiner's state decompressed and verified? | RVA `0x1ec91e`, anchors `crc-packed`, `lockstep-save` |
| Where are player rows reconciled against the host? | RVA `0x1ec451`, anchors `join-player`, `join-hoststate` |
| Where are per-turn commands bounded? | RVA `0x1e0373`, anchor `command-overflow` |
| Which session messages exist? | the 375-key table in [the surface page](NETWORK-SURFACE.md#session-message-key-table) |
| What do `ivar`/`svar`/`civar`/`csvar` mean? | `network.session.*` in the surface page, and the inherited `vars.txt` semantics below |
| Which network-bound procedures have no other page? | [Residual contracts](NETWORK-RESIDUAL.md) — the tail the coverage ledger could place in the module but no topic page cited |
| How does the mod currently handle MPI? | [MPI findings](../MPI_FINDINGS.md), [MPI parity plan](../MPI_PARITY_PLAN.md), [MPI fixes](../MPI_FIXES.md) |

### Inherited variable semantics

The 1.3.7.2 source pack ships `Source/network/vars.txt`, which documents the
variable numbers the 2.0.185 image still exposes as `network.session.ivar` and
`network.session.svar` (the expanded `ivar63` and `svar0` literals in the
capture match entries 63 and 0). It is **inherited**, not verified on this
build, but it is the best available map:

| Variable | Meaning (inherited) |
| --- | --- |
| `ivar3` | teamplay on/off |
| `ivar5` | game type for filtering (`2` = strategy/MPI) |
| `ivar7` | starting-vehicle mask (strategy) / game type (deathmatch) |
| `ivar8` | **sync join on/off** |
| `ivar10` | non-blocking joins: `0` pauses everyone until the joiner's move packets arrive, non-zero keeps going |
| `ivar20` | multiworld frequency, from the server |
| `ivar63` | server launched flag |
| `ivar64..127` | available to DLLs (recommended from 127 downward) |
| `svar0` | map name |
| `svar8` | ODF listing extra files to CRC-check for mods |
| `civar0` | the player's team (0 = team 1, 1 = team 2) |
| `civar1` | vehicle selection bitfield |
| `civar2` | commander preference (0 commander, 1 thug) |
| `csvar0` | player name |

Two entries matter directly for desync work: `ivar8` (sync join) selects whether
a join waits for the state transfer, and `ivar10` selects the pause-versus-keep-
going policy. Both are host-owned; a client that treats them as local settings
is already outside the contract.

## Limits of this page

- The initial topology uses string references and direct calls. Complete
  instruction-backed contracts now cover the [move/input](NETWORK-MOVES.md),
  [variable](NETWORK-VARIABLES.md), [packet-send](NETWORK-PACKETS.md),
  [history/control](NETWORK-CONTROL.md), [player-list](NETWORK-PLAYERS.md),
  [state-consumption](NETWORK-STATE.md), [input pacing/lag](NETWORK-LAG.md),
  [session end/teardown](NETWORK-LIFECYCLE.md),
  [player-manager roster/admission](NETWORK-PLAYERMGR.md) and
  [console commands](NETWORK-NETCOMMANDS.md) subsets.
  The overall turn ordering and remaining session states are still inferred
  from strings and inherited notes rather than a fully recovered call path.
- The full packet opcode enumeration, the per-command `MAX_CMDDATA_SIZE`, the
  state serialization format and the exact resync message sequence are **not
  established** as a complete protocol. The recovered subset now includes input
  codec modes, move-subpacket fields and the leave/kick command. The ordinary
  append accepts at most 1,403 command bytes; the envelope accepts 4..1,443 bytes.
  A 1,444-byte ring slot or log argument does not enlarge either accepted range.
- The 375-key table's consumer is inferred. It is a real array of string
  pointers; calling it the session message vocabulary is the reading that fits
  its contents, not a proven enum.
- Float determinism, CPU-dependent behaviour and the actual two-client behaviour
  of this build are untested here. The VRV MPI documents are the runtime
  evidence that exists, and they are mod-scoped.

## Open questions for the next pass

1. Which function advances the lockstep turn, and where is the per-turn CRC
   computed (as opposed to compared)?
2. Which exact serialized fields are covered by a state image, and how is
   its producer's peer selection ordered? The checksum 1b kernel is now
   established as uncomplemented seeded CRC-32C; all three checksum entries
   are supplied the same pointer and declared length.
3. Does the engine apply commands per player in a fixed player order, and is
   that order the same on every peer after a join?
4. Which remaining packet types complete the partial move/subpacket and variable
   schemas now documented in the three contract pages? Cross-packet sequencing
   and a full opcode enumeration remain open.
5. Which higher-level policy chooses `FakeOneMove`, and is that decision
   replicated or host-local? The bounded synthetic-input worker is now decoded
   in [move contracts](NETWORK-MOVES.md).
6. What does the resync payload contain besides the compressed save, and how is
   the post-resync turn chosen?
7. Is the simulation float-clean across the CPUs the game supports?
