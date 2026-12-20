> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x29051d`
> Historical page: `AIP-CONSTRUCTION-RIG-SELECT-0x29051d.md`
> Historical page SHA-256: `6c2238443a272e6bd17a6b1aec0c015c3aaec1130d7657332b14c8ad418a459e`
> Revision ticket: T-610

# AIP construction-rig selection at `0x29051d`

123 instructions in a 428-byte body (`FUN_0107051d`, RVA `0x29051d`, VA `0x0107051d`).
`ecx` is the planner object (`mov ebx, ecx`), with three stack arguments (`ret 0xc`):
`[ebp+8]` a team number, `[ebp+0xc]` a reference position (optional), `[ebp+0x10]` a
further object or position (optional). Frame is 8-byte aligned (`and esp, 0xfffffff8`).
The census records three inbound sites — `0x446fa` (no function name in the inventory) and
`0x28484c` / `0x2849fc` in `FUN_0106478c` — and eight callees: the channel logger
`0x28d54a` four times, the position accessor `0xdeabb1` twice, the filter `0x106bc11` and
the constructor path `0x2906ec`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `f43d6259629a62219c82ea7c1cbdbae0cd9f76a50f2bbbd2c81cfc054e709a11`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x29051d.txt` (123
lines); census `evidence/deep/coverage/scout-t110-0x29051d.json`.

<!-- procedure-contracts: 0x29051d -->

## Contract

**Team argument default and hard stop.** `0x107055a` is reached only after the team number
is usable: `0x1070531`–`0x1070539` load the planner's own team index (`[ebx+0xc]`), scale it
by the 0x54-byte per-team stride (`imul eax, edx, 0x54`) and substitute
`[eax+0x65fecf4]` when the caller passed zero (`cmove ecx, dword ptr [eax+0x65fecf4]`). A
still-zero value logs `0x11c95d0` = `Don't know how to build construction rig... AIP's
'[Start]::consClass' line is invvalid` at `0x107054e` and returns 0 (`xor eax, eax`).

**Best-candidate seeding.** `0x107055a`–`0x1070568` seeds the search distance from the
float constant at `0x11fd7b0` and clears the best-candidate slot at `[esp+0xc]`. When both
`[ebp+0x10]` and `[ebp+0xc]` are non-null (`0x107056e`–`0x1070575`) the body calls the
position accessor `0xdeabb1` on `[ebp+0x10]` and forms the squared X/Z separation against
`[ebp+0xc]` in `xmm1`/`xmm0` (`subss …, [edx+0x38]` / `[edx]`, two `mulss`, `addss`),
storing that candidate and distance at `0x107059a`–`0x10705aa`.

**Scan of the rig list.** `0x10705b0`–`0x10705c1` walks the circular list rooted at global
`0x126d838` (`esi = dword ptr [esi+4]` per step), terminating when the entry's
`[+0xc]` matches the head's `[+0xc]` (`cmp edi, dword ptr [edx+0xc]`, `0x1070669`). Each
entry passes four tests before it can win:

- `[edi+0x478] == team` (`0x10705c1`);
- `([edi+0x2e8] & 0xf) == [ebx+0xc]` (`0x10705d4`–`0x10705dd`) — the shared team-slot idiom;
- the class record's `[+0x20]` equals `0x434e5354` or `0x434e5454` (`0x10705e8`,
  `0x10705f1`) — kept as literal dwords; the bytes read as `T S N C` and `T T N C`;
- `0x106bc11(edi)` returns non-zero (`0x10705fc`).

**Nearest-wins.** `0x107060f`–`0x1070655` recompute the squared X/Z distance for survivors
with the same accessor and constant, comparing against the incumbent with
`comiss xmm0, xmm1` / `jbe` and overwriting both the distance (`[esp+0x18]`) and the
candidate (`[esp+0xc]`). Without a reference position the first passing entry logs
`0x11c9580` = ` !! Build called for crig, but didn't specify where. Stealing first found one.`
(`0x10706a0`) and is returned immediately (`0x10706a9`).

**Fallback and failure.** A non-zero best candidate returns directly at `0x10706c0`. If the
scan found nothing, the planner byte `[ebx+0x54]` decides between building one — logging
`0x11c9640` = `Building new construction rig...` at `0x1070683` and calling `0x2906ec` with
the team argument (`0x1070690`) — and logging `0x11c9628` = `No construction rigs..` at
`0x10706b5`. Epilogue `0x10706c0`–`0x10706c6` (`ret 0xc`).

## Acceptance

`python tools/research_batch.py --rva 0x29051d --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`
`f43d6259629a62219c82ea7c1cbdbae0cd9f76a50f2bbbd2c81cfc054e709a11`, and it decodes to 123
instructions with 0 undecoded bytes. All eight call sites appear in the census `calls` list
and the three inbound sites in `callers`.

## What remains unknown

- The `No construction rigs..` arm returns the value held at `[esp+0x14]`, which is the raw
  list head saved at `0x10705b8`, not a zero. The page records that literal and does not
  claim to know whether the caller tolerates it.
- `[ebp+0x10]` and `[ebp+0xc]` are both consumed by the position accessor; which one is the
  builder and which the target is not decided by these bytes. The first is also stored
  verbatim as the candidate at `0x107059a`.
- The fourccs `0x434e5354` / `0x434e5454` are recorded as literals; no class name is
  asserted for them.
- `0x106bc11`'s predicate is outside this body, so the filter's meaning is unknown here.
- `0x446fa` has no function name in the inventory, so that inbound edge is uncharacterised.
- No GPU candidate contributed to any claim here.
