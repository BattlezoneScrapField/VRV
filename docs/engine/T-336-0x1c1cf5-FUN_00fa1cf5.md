# FUN_00fa1cf5 (0x1c1cf5)

- Ticket: T-336
- RVA: `0x1c1cf5` / VA: `0xfa1cf5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 26 instructions
- Body SHA256: `1bd4ab674f46f1f0c6085870ae3c9e3f374c94ec2378402a2a29446bc0b3b623`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1c1cf5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1cf5.txt`

<!-- procedure-contracts: 0x1c1cf5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (9 total): 0x1c1d31 (FUN_00fa1d2c), 0x1c214d (FUN_00fa214a), 0x1c2497 (FUN_00fa2466), 0x1c261f (FUN_00fa261c), 0x1ce04c (FUN_00fadf3a), 0x1cf9ca (FUN_00faf8e3), 0x1e9c3e (FUN_00fc9a00), 0x1ea45d (FUN_00fca3f3)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:5, je:4, test:2, cmp:2, call:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa1d0d, 0xfa1d0d, 0xfa1d26, 0xfa1d26

## Supported behavioral claims
This body a 26-instruction body over 55 retained bytes with 9 observed direct callers. Mnemonic profile: push:5, mov:5, pop:5, je:4, test:2, cmp:2, call:2, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c1d31 (FUN_00fa1d2c), 0x1c214d (FUN_00fa214a), 0x1c2497 (FUN_00fa2466), 0x1c261f (FUN_00fa261c), 0x1ce04c (FUN_00fadf3a), 0x1cf9ca (FUN_00faf8e3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c1cf5; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00fa1cf5 push esi
00fa1cf6 mov esi ecx
00fa1cf8 mov eax dword ptr [esi + 0x18]
00fa1cfb test eax eax
00fa1cfd je 0xfa1d0d
00fa1cff cmp byte ptr [esi + 0x29] 0
00fa1d03 je 0xfa1d0d
00fa1d05 push 1
00fa1d07 push eax
00fa1d08 call dword ptr [eax + 0x20]
00fa1d0b pop ecx
00fa1d0c pop ecx
00fa1d0d mov eax dword ptr [esi + 0x1c]
00fa1d10 mov byte ptr [esi + 0x29] 0
00fa1d14 test eax eax
00fa1d16 je 0xfa1d26
00fa1d18 cmp byte ptr [esi + 0x2a] 0
00fa1d1c je 0xfa1d26
00fa1d1e push 2
00fa1d20 push eax
00fa1d21 call dword ptr [eax + 0x20]
00fa1d24 pop ecx
00fa1d25 pop ecx
00fa1d26 mov byte ptr [esi + 0x2a] 0
00fa1d2a pop esi
00fa1d2b ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
