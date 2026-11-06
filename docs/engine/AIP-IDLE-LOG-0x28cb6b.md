# AIP idle-command logger at `0x28cb6b`

29 instructions in a 94-byte body (`FUN_0106cb6b`, RVA `0x28cb6b`, VA `0x0106cb6b`).
`__thiscall`: `ecx` is the AIP object. The census records 29 call sites, in the planner
range (`0x28fcc6` in `FUN_0106fcb9`, `0x28db8a` in `FUN_0106d836`) and in the
mission-side range (`0x43a7f`, `0x43a8a` and `0x43e68` in `FUN_00e23a02`, `0x4403b`/
`0x44054` in `FUN_00e2401d`). Two callees: the move-state copier `0xf353de` and the channel
logger `0x28d54a`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28cb6b.txt` (29
lines); census `evidence/deep/coverage/scout-t110-0x28cb6b.json`.

<!-- procedure-contracts: 0x28cb6b -->

## Contract

**Null guard.** `mov esi, ecx` at `0x106cb75`; `test esi, esi` / `je 0x106cbc4` skips the
whole body, so the routine is callable on an absent AIP.

**Move-state snapshot.** `0x106cb7b`–`0x106cb96` builds a 24-byte stack record: dword 0
cleared (`and dword ptr [esp + 8], 0`), dword 1 set to 2
(`mov dword ptr [esp + 0xc], 2`), and two `movlpd` stores of a zeroed `xmm0` clearing
`[esp+0x14]` and `[esp+0x1c]`. `call 0xf353de` at `0x106cb9c` hands that record to
`FUN_00f353de`, whose body releases `[edi+0x460]` through `0xe810e6`, clears it, and
`rep movsd` copies 6 dwords to `[edi+0x454]` (`ret 4`). The call therefore publishes the
object's move state before any text is emitted.

**Log line.** `0x106cba1`–`0x106cbbc` pushes the low 20 bits of `[esi+0x2e0]`
(`and eax, 0xfffff`, the handle), the low 4 bits of `[esi+0x2e8]` (`and eax, 0xf`, the
team slot), the format `0x11c8370` = `IDLE Command, me(h=%d)` and the object, then calls
`0x28d54a`. Whether bytes reach disk is decided by the hub (per-team file
`Logs\AIPLog_team_%d_*.txt`, gated by the global `0x13bb0b5`).

**Result.** No return value is computed; `eax` on exit is whatever the hub left. The body
ends with a plain `ret`, so it consumes `ecx` only.

## Acceptance

`python tools/research_batch.py --rva 0x28cb6b --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
29 instructions with 0 undecoded bytes. Both call edges carry their sites in the census
`calls` list; the 29 inbound sites are the census `callers` list.

## What remains unknown

- What the 24-byte record means to `0xf353de` beyond the 6-dword copy is not established;
  naming its fields needs the consumer side of `[obj+0x454]`.
- Whether the 2 in `[esp+0xc]` and the cleared dword at `[esp+8]` are a mode selector or an
  identity tag is not decided by these bytes.
- The mission-side callers pass a different `ecx` type; this page does not establish that
  they all pass an AIP object.
- The team slot and handle are masks of `[obj+0x2e8]`/`[obj+0x2e0]`, matching the idiom
  the rest of this family uses; the page keeps that as an observation.
- No GPU candidate contributed to any claim here; every statement is read from the
  retained disassembly.
