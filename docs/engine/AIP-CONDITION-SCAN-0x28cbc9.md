# AIP condition-group scan at `0x28cbc9`

83 instructions in a 194-byte body (`FUN_0106cbc9`, RVA `0x28cbc9`, VA `0x0106cbc9`).
`__thiscall`: `ecx` is the AIP object, `[edi+0xc]` the team number and `[edi+0x14]` the
head of a 16-slot array of condition objects. The census records 13 call sites, among them
`FUN_00e2307a`, `FUN_00e23a02`, `FUN_00e24e6b`, `FUN_00e25a76`, `FUN_00e25cfc`,
`FUN_01065433`, `FUN_01065854` and `FUN_01065daa`. Callee: the channel logger `0x28d54a`,
called once per short-circuit diagnostic.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28cbc9.txt` (83
lines); census `evidence/deep/coverage/scout-t110-0x28cbc9.json`.

<!-- procedure-contracts: 0x28cbc9 -->

## Contract

**Accumulators.** `xor eax, eax` / `mov dword ptr [esp + 0x14], eax` at `0x106cbd7` owns a
one-dword "a slot's test returned true" accumulator; `mov bh, al` at `0x106cbdd` owns an
"at least one slot was evaluated" flag. `esi` is the slot index, `edi` the object.

**Per-slot virtual test.** `0x106cbe8` walks `[ecx]` with `ecx = edi + 0x14 + 4*esi`,
skipping null slots (`je 0x106cc38`). For a live slot it reads the vtable
(`mov eax, dword ptr [edx]`), pushes `[edi+0xc]` as the only stack argument, reads the
slot's mode byte `bl = [edx + 0x14]`, sets the evaluated flag (`mov bh, 1`) and calls
`[eax + 4]` (`0x106cbfa`). The boolean result is OR-ed into the accumulator
(`or al, cl` at `0x106cc03`).

**Two short-circuits, both logged.** When the mode byte is non-zero *and* the test returned
true, `0x106cc19`–`0x106cc25` scans the remaining slots for another live entry; if one
exists it logs `0x11c82c4` = ` .. AND condition failed, skipping rest of checks.` with the
team through `0x28d54a` (`0x106cc59`) and returns 0. When the mode byte is zero *and* the
test returned false, the mirror scan `0x106cc62`–`0x106cc76` finds a further live slot and
logs `0x11c828c` = ` .. OR condition succeeded, skipping rest of checks.` (`0x106cc82`)
before returning 1.

**Fall-through result.** `test bh, bh` / `je 0x106cc27` returns 0 when no slot was ever
evaluated; `test al, al` / `jne 0x106cc27` returns 0 when any slot's test came back true;
otherwise `mov al, 1` at `0x106cc4d` returns 1.

## Acceptance

`python tools/research_batch.py --rva 0x28cbc9 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
83 instructions with 0 undecoded bytes. Both logged sites and both hub calls carry their
sites in the census `calls` list; the 13 inbound sites are the census `callers` list.

## What remains unknown

- The polarity of the two short-circuits does not follow from the strings: the AND path
  returns 0 and the OR path returns 1, so `[slot+0x14]` is a group-mode selector whose
  exact fold (AND-list versus OR-list, and what "a remaining slot" means) is **not**
  decided by this body. Only the control flow and the two emitted strings are established.
- The `[vtable+4]` test is a slot-class property; no class in this batch resolves it.
- Whether the 16 entries of `[edi+0x14]` can be written while this scan runs is not
  observable statically.
- No GPU candidate contributed to any claim here.
