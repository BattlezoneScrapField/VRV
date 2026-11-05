# Network move buffers and input encoding

<!-- procedure-contracts: 0x1d7070 0x1d722f 0x1d731f 0x1d7486 0x1d76b5 0x1d7791 0x1d9e1e 0x1da13f 0x1da2e9 0x1da3e9 0x1da6b8 0x1e0236 0x1e029d 0x1e0315 0x1e0373 0x1e04ca 0x1e057e 0x1e0590 0x1e05a2 0x1e06f4 0x1e07bc 0x1e0839 0x1e0858 0x1e087a 0x1e0909 0x1e0917 -->

This page explains **26 complete recorded bodies / 6,182 span bytes** in the
public185 capture. The labels below describe roles; they are not recovered C++
symbols. Every body decodes completely, ends at a return and has no unresolved
or escaping intrabody branch. Calls, allocator exceptions and external callbacks
remain separate evidence boundaries. No game process or network packet was run.

The retained source is `_BZ_REA/evidence/deep/network/move-contracts.json`,
extracted by `_BZ_REA/tools/network_moves.py`. It includes the carrier and
inventory identities, original bytes, body hashes, every instruction, direct
call sites and referenced literals. This is file-backed Capstone evidence,
**not REA Evidence**. [Carrier convention](BINARY-CARRIERS.md),
[network context](NETWORK.md), [surface anchors](NETWORK-SURFACE.md).

## Per-timestep object

`self` is incoming ECX. Stack argument numbers are counted after the return
address; widths below come from the actual instructions, not guessed types.
All descriptions assume valid memory and normal completion. In particular,
AL booleans say nothing about the upper 24 EAX bits.

| Offset | Measured use |
|---|---|
| `+0x00..+0x09` | ten input bytes, copied as two dwords and one word |
| `+0x0c` | signed timestep; reset sentinel `-990` (`0xfffffc22`) |
| `+0x10` | owned command-data buffer pointer |
| `+0x14` | unsigned 16-bit used length |
| `+0x16` | unsigned 16-bit allocation capacity |
| `+0x18` | one-byte reason/status value |
| `+0x19` | primary input flag |
| `+0x1a` | secondary input flag |
| `+0x1b` | synthetic input flag |
| `+0x1c,+0x20,+0x24` | three indexed dwords |
| `+0x28,+0x48,+0x68` | three `0x20`-byte list-like subobjects |
| `+0x90,+0x140` | two additional subobjects, initialized/reset by helpers |

Primary/secondary are deliberately neutral names. Their setters and predicates
are established below; a flag name such as "acknowledged" is not established.

### 0x1e0236 — reset_timestep_input

103 bytes. Clears the ten input bytes, sets timestep to `-990`, clears the used
length and all four status bytes. It **preserves the buffer pointer and capacity**.
If stack argument 2 is zero, it also clears the three indexed dwords, zeroes
four header fields in each list-like subobject, and calls a reset helper for
`+0x90` and `+0x140`. A nonzero argument skips that extra work. Stack argument 1
is not read in this body. Returns with `RET 8`; no C++ return value is inferred.

### 0x1e029d — construct_timestep_input

120 bytes. Initializes three `0x20`-byte subobjects through the vector-construction
helper and initializes/resets the two larger subobjects. It sets the ten input
bytes, buffer pointer, used length, capacity, four flags and three indexed dwords
to zero, sets timestep to `-990`, and returns `self` in EAX. Constructors behind
those helper calls are not expanded here; this is their measured invocation
contract, not a description of their internals.

### 0x1e0315 — destroy_timestep_input

94 bytes. If the buffer pointer is nonzero, passes it to the inventory-named
`free` entry, clears the pointer and clears the 16-bit capacity. It does not clear
the used length. It then invokes the vector-destruction helper for three
`0x20`-byte elements starting at `+0x28`. This body contains MSVC exception-frame
bookkeeping; no destruction of the two larger subobjects is visible here.

### 0x1e0373 — append_command_data

332 bytes. Stack arguments are an opaque word, source pointer, byte count and
timestep. A mismatching timestep logs `AddCmdData has m_Timestep %d != %d timestep`
and then continues. Before any size rejection it submits a three-dword
`(count, opaque word, 0)` record to a separate helper.

The append guard is **unsigned `sum < 1404`**, where `sum` is the 32-bit sum of
the zero-extended used length and incoming count. At instruction `0x1e03ec` the
comparison is against `0x57c`; `JAE` skips to the epilogue. Thus an ordinary,
non-wrapping append can produce at most **1,403 bytes**. Rejection does not copy
the new bytes or update the used length, but the earlier helper/log effects have
already happened. No success/failure return contract is established (`RET 0x10`).

Accepted growth rounds `(sum + 63) & ~63`, reuses the allocation if capacity
suffices, or allocates a replacement, copies the existing used bytes, stores the
new pointer/capacity and frees the old allocation. It then calls the
inventory-named `memcpy` for the new bytes and increments used length.
The allocation-like helper can transfer control externally; this routine has
no local null-result branch.

The diagnostic that prints **1,444** (`0x5a4`) belongs to a **different guard**:
rounded capacity greater than `65535`. It is not the initial append rejection
log. With ordinary valid, non-wrapping sizes accepted by the first guard, that
capacity condition cannot occur. Negative/oversized counts and 32-bit addition
wrap are not independently rejected before the unsigned comparison.

### 0x1e04ca — copy_timestep_input

176 bytes. Copies ten input bytes, timestep and all four status bytes from the
stack-argument object. If the destination buffer is nonzero it is freed, its
pointer cleared and both length/capacity words cleared. A nonzero source buffer
causes allocation of the **source capacity**, copying of the **source used length**,
and storage of the new pointer. With a null source and initially null destination,
this body leaves destination length/capacity as they were; constructor/reset
invariants are therefore relevant.

Finally copies each indexed dword and invokes assignment of each of the three
list-like subobjects. The assignment helper copies list storage, while element
pointers remain pointer values. This is not proof of deep copying their pointees.
**Self-assignment is unsafe at this level:** it frees the destination before
reading the source buffer and offers no identity check. The two larger subobjects
are not copied here. Returns with `RET 4`; no independent result is promised.

### 0x1e057e — has_primary_or_synthetic_input

18 bytes. Returns AL=1 if either `+0x1b` or `+0x19` is nonzero, otherwise AL=0.
It does not inspect timestep, command length or the secondary flag.

### 0x1e0590 — has_secondary_or_synthetic_input

18 bytes. Returns AL=1 if either `+0x1b` or `+0x1a` is nonzero, otherwise AL=0.
It does not inspect timestep, command length or the primary flag.

### 0x1e05a2 — append_initial_command_data

330 bytes. The five stack arguments include the same opaque word, source and
count as the first append routine, plus another opaque word in argument 5.
It logs if the stored timestep is **not zero**, rather than comparing it with an
incoming timestep. It submits `(count, argument 1, argument 5)` to the same
record helper, then applies the same unsigned **sum < 1404** guard, 64-byte
growth, retained-byte copy, old-buffer free and append behavior. The capacity
assertion here prints **1,404**, unlike the other append routine's 1,444.
Returns with `RET 0x14`; it does not establish a bool result or local allocation
failure recovery. Argument 4 is not read in this body.

### 0x1e06f4 — set_primary_or_synthetic_input

200 bytes. Stack arguments are input pointer, timestep and a one-byte synthetic
selector. If stored timestep is not `-990` and **both primary and secondary flags
are zero**, it emits an overwrite diagnostic and returns without replacing input.
The diagnostic path may invoke external reporting helpers.

Otherwise copies ten bytes and the timestep, clears the secondary flag and sets
primary to 1 for a zero selector or 0 for a nonzero selector. A nonzero selector
also sets synthetic to 1; a zero selector does **not** explicitly clear synthetic.
When synthesizing over a previously primary-flagged entry, and the byte global
at VA `0x129aa0d` is zero, it also sets reason to 5. Returns with `RET 0x0c`.
These asymmetries make a preceding reset part of the intended lifecycle.

### 0x1e07bc — set_move_reason

125 bytes. Calls the primary-or-synthetic predicate. If true, stores the low byte
of stack argument 1 at `+0x18`; otherwise reports the unavailable-input case
without that store. The reporting path has optional external display/network
helpers. `RET 4`; it is not a setter with a measured success result.

### 0x1e0839 — get_synthetic_reason

31 bytes. Writes a zero-extended reason byte to the caller's output dword and
returns AL=1 **only when the synthetic flag is set**. Otherwise writes zero and
returns AL=0. The output pointer is dereferenced on both paths; there is no null
guard.

### 0x1e0858 — get_available_reason

34 bytes. Uses the primary-or-synthetic predicate instead of the synthetic-only
test; writes the zero-extended reason and AL=1 when available, or zero and AL=0
otherwise. It always writes the output dword and has no null guard.

### 0x1e087a — set_secondary_input

143 bytes. When synthetic is zero, copies ten bytes from argument 1, stores
argument 2 as timestep and sets secondary=1. It does not clear primary or reason.
When synthetic is nonzero, it reports the conflicting-input case and performs
none of those stores. Returns with `RET 8`; no bool is established.

### 0x1e0909 — get_world_word

14 bytes. Returns the dword at `self + 0x1c + 4*argument1`. The constructor's
three-slot pattern supports a three-world interpretation, but this getter
contains **no index check** and no recovered enum type.

### 0x1e0917 — set_world_word

17 bytes. Stores argument 1 into `self + 0x1c + 4*argument2`. There is no index
check, null guard or defined result. Returns with `RET 8`.

## Ten-byte input codecs

The following six routines process the ten-byte input record, not the appended
command bytes. Delta arithmetic is bytewise modulo 256; it is **not XOR**.
The two decoders add each decoded delta to the corresponding baseline byte.
An all-zero baseline therefore also decodes an absolute stream.

### 0x1d7070 — absolute_nibble_encode

447 bytes. ECX points at input; stack arguments are output and an in/out capacity
pointer. Encodes ten input bytes into a high-nibble-first control/payload stream.
A control nibble uses low three bits as count and bit 3 as literal-versus-repeat.
A nonzero repeat count is followed by one byte repeated that many times; a literal
count is followed by that many bytes. Runs are limited to seven per token.
A zero repeat control means the remaining source suffix is zero. The odd final
source byte uses a literal-count-one token. Payload bytes can straddle output
byte boundaries; controls occupy four bits, not a whole byte.

It chooses runs using adjacent-byte lookahead, so callers must provide readable
lookahead beyond the ten logical bytes. Capacity guards use `JAE`: prospective
space equal to capacity is rejected rather than accepted. On success stores the
rounded-up byte count and returns AL=1; failure returns AL=0, does not commit a
new count and may leave partial output. It is not transactional.

### 0x1d722f — absolute_byte_encode

240 bytes. Same input/output/capacity interface, using byte controls. A control
with high bit set introduces `control & 0x7f` literal bytes; a nonzero control
without that bit introduces one byte repeated `control` times. Zero encodes a
remaining zero suffix. It has a literal-count-one last-byte path, adjacent-byte
lookahead, conservative `JAE` capacity rejection, partial-output failure and
AL-only result. Success replaces the capacity dword with actual byte count.

### 0x1d731f — delta_nibble_decode

359 bytes. ECX is baseline and EDX the encoded stream. Stack argument 1 is output
and argument 3 is a pointer to a consumed-byte dword; argument 2 is unused here.
Reads the nibble grammar, adds repeated/literal delta bytes to baseline and
copies baseline unchanged for a zero-repeat remainder. Rejects a token whose
count would take output beyond ten bytes. Returns AL=1 when ten bytes are
produced, AL=0 on that overflow path. If the consumed dword initially equals zero,
stores the rounded-up number of input bytes consumed; otherwise preserves it.
There is **no encoded-input length check**. Earlier output is not rolled back on
failure, and zero-length literal controls are not separately rejected.

### 0x1d7486 — delta_nibble_encode

559 bytes. ECX is baseline, EDX the target ten-byte record, stack argument 2 is
output and argument 3 the in/out capacity pointer; argument 1 is unused here.
Computes target minus baseline modulo 256 and emits the same nibble repeat/literal
grammar. Equal baseline/target suffixes use zero-repeat termination. It preserves
the absolute nibble encoder's seven-count tokens, lookahead, conservative capacity
guards, AL-only success, committed size on success and partial output on failure.

### 0x1d76b5 — delta_byte_decode

220 bytes. Same baseline/stream/output/consumed interfaces as the nibble decoder.
Reads byte controls, reconstructs each output byte as baseline plus delta, copies
the remaining baseline on control zero and rejects output counts beyond ten.
It writes consumed byte count only if the caller's initial word is zero. There
is no input-size argument enforced in this body and no rollback of earlier
output. A literal control of `0x80` makes no output progress but consumes a token.

### 0x1d7791 — delta_byte_encode

356 bytes. Same register/stack interface as delta_nibble_encode, but byte control
tokens. Encodes target-minus-baseline modulo 256, emits a zero token for an
unchanged suffix and applies byte encoder capacity/lookahead rules. The high bit
selects literal data; an unflagged nonzero count repeats one delta. Returns AL=1
and commits actual count only on success; partial output can remain on failure.

### 0x1da13f — choose_input_encoding

330 bytes. Four stack arguments supply target-input pointer, baseline pointer,
output pointer and output-size pointer. Calls all four encoders with 20-byte
scratch capacities. Failed encodings receive a comparison cost of 20. Copies the
smallest candidate to output, commits its size and returns a full EAX mode:

| Mode | Encoding | Measured encoder RVA |
|---|---|---|
| 0 | absolute byte controls | `0x1d722f` |
| 1 | absolute nibble controls | `0x1d7070` |
| 2 | baseline delta, byte controls | `0x1d7791` |
| 3 | baseline delta, nibble controls | `0x1d7486` |

Equal-size candidates prefer mode 1, then 0, then 2, then 3. There is no separate
"all encoders failed" result or output-capacity argument checked by this selector.
The caller must supply room for the selected candidate.

## Packet assembly and synthetic input

### 0x1d9e1e — append_move_subpacket

801 bytes. The first stack argument is an unsigned player index; values above 15
return AL=0 immediately. Timestep is argument 2. The turn slot is `timestep & 511`;
per-player records are separated by `0x3e010`, per-turn slots by `0x1f0`, and the
per-timestep object starts 16 bytes into each slot. Thus the command length read
at slot `+0x24` is the per-timestep object's `+0x14` field.

Ensures a current packet exists. Before appending, flushes/restarts when
`packet_length + command_length + 17 >= 1444` or packet byte `+4 >= 32`.
Seventeen is the local worst-case allowance; this is not an independently
established global MTU. The local expanded subpacket has a six-byte header:

| Bytes | Observed content |
|---|---|
| 0 | flags: low two bits are selected codec mode |
| 1..4 | little-endian timestep |
| 5 | one-byte player tag from player row `+0x11` |
| 6 onward | encoded ten-byte input, followed by command bytes if present |

The command-presence flag is `0x04`. If argument 4 equals zero, flag `0x08` is
set and packet-header byte `+3` becomes 1. Argument 3 is forwarded to the flush
routine when a preflight flush is needed. Command bytes are appended from the
per-timestep buffer; there is **no separate command-length field added here**.
How a receiver recovers that length is outside this body's contract.

For the same player tag and a timestep advance of 1..7, it sets flag `0x10`,
stores the delta in bits 5..7, omits the five explicit timestep/tag bytes and
subtracts five from the subpacket length. Otherwise it copies the expanded
header. The compressed-input selector uses the previous ten-byte input at
manager `+0x23d` as baseline, updated after the copy. It increments packet count,
packet length, last timestep and last player tag, then returns AL=1.

The later subpacket and final packet **>=1444** diagnostics call an assertion
helper and then have continuation code if it returns; they are not unconditional
local rejection branches. No allocation failure behavior is recovered here.

### 0x1da3e9 — begin_move_packet

271 bytes. Obtains a packet from an external helper, stores pointer at manager
`+0x228`, clears header count byte `+4`, initializes packet length to 5, selects a
`0xcc`-byte cache record using manager sequence `+0x200`, clears the ten-byte
baseline and resets last timestep to `-990` and last player tag to `0xfb`.
It derives a turn from a world-global field and player-state rows and passes the
result to the cache helper. The overwritten-cache diagnostic's branch compares
that turn with cached bounds. No null-packet return is handled locally. The
other packet-header bytes are not all initialized by this routine itself.

### 0x1da2e9 — flush_move_packet

256 bytes. A null packet pointer is a no-op. A nonnull packet with zero count is
simply detached by clearing manager `+0x228`. For a nonempty packet, first submits
pointer/length/argument1 to the cache helper, increments sequence modulo 8192,
then dispatches through the packet-envelope routine according to the global
mode byte at VA `0x129aa0d`.

With the mode byte nonzero, iterates player rows, excludes the local player and
selects peers using row states 5/7/4 plus an external eligibility helper. Before
each selected dispatch it clears the packet's word at `+1`. With mode zero, it
dispatches only if the signed server-index global is nonnegative. Finally clears
the current packet pointer. **No `free` call appears in this body**: detachment
must not be documented as proof that the packet storage was freed. Cache helper
ownership and delivery success remain external.

### 0x1da6b8 — synthesize_missing_move

588 bytes. Stack arguments are player index, timestep and a byte reason.
The upper bound check uses signed `index >= 16`; negative indices are not
rejected here, so valid caller indices 0..15 are a precondition. Uses the same
512-turn ring, `0x1f0` slot stride and `0x3e010` player stride as packet assembly.
It logs/asserts if a slot is already synthetic, then continues if the assertion
returns.

If secondary input exists, copies its ten input bytes into a local record. When
the player's stored turn plus 3 is less than requested timestep, multiplies the
first four signed 16-bit words by the captured float
`0.9200000166893005` (bytes `1f856b3f` at VA `0x11fd254`), truncates toward zero
and clears the fifth word. Otherwise retains all ten bytes. With no secondary
input, passes a shared ten-byte default record instead; its contents are not
inferred here. It calls set_primary_or_synthetic_input with selector 1.

The reason write is conditional: global mode nonzero and previously nonsynthetic
forces reason zero; otherwise a nonzero caller reason is passed to set_move_reason.
Finally calls a manager update helper. This proves **local input fabrication and
attenuation**, not whether the decision is replicated, host-authorized or ordered
identically on all peers. Those require callers and live multi-peer evidence.

## Verification and remaining boundaries

Run `python tools/network_moves.py` in `_BZ_REA` to regenerate retained bytes;
`python tools/verify_network_moves.py` checks freshness, exact per-function scope,
body headings, instruction witnesses and key explanatory claims. Mutation tests
exercise a removed function, altered bound, changed opcode and truncated body.

These contracts recover actual buffer and codec branches beyond the string-only
surface. They do not establish the complete packet protocol, packet receive
parser, delivery order, ACK behavior, command-specific lengths, all world-state
transitions, two-client convergence or the entire networking subsystem. No
function outside the explicit scope declaration is counted through this page.
