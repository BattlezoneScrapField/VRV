# FUN_00e51dde (0x71dde)

- Ticket: T-338
- RVA: `0x71dde` / VA: `0xe51dde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 23 instructions
- Body SHA256: `c1992c366879db4cd2d2adad25a6362f2c6c0d19ba7c8cca1f450c53512517f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x71dde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x71dde.txt`

<!-- procedure-contracts: 0x71dde -->

## Observed static contract
- Direct callees observed: 0x71f33 (FUN_00e51f33)
- Direct callers observed (2 total): 0x71e45 (FUN_00e51e24), 0x71eb8 (FUN_00e51eb2)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11192e0, 0x123c034, 0x11378d8, 0xe51f33, 0x1133388

## Supported behavioral claims
This body a 23-instruction body over 70 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x71f33 (FUN_00e51f33). Direct callers (sample): 0x71e45 (FUN_00e51e24), 0x71eb8 (FUN_00e51eb2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x71dde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e51dde push ebp
00e51ddf mov ebp esp
00e51de1 push -1
00e51de3 push 0x11192e0
00e51de8 mov eax dword ptr fs:[0]
00e51dee push eax
00e51def push esi
00e51df0 mov eax dword ptr [0x123c034]
00e51df5 xor eax ebp
00e51df7 push eax
00e51df8 lea eax [ebp - 0xc]
00e51dfb mov dword ptr fs:[0] eax
00e51e01 mov esi ecx
00e51e03 mov dword ptr [esi] 0x11378d8
00e51e09 call 0xe51f33
00e51e0e mov ecx esi
00e51e10 call dword ptr [0x1133388]
00e51e16 mov ecx dword ptr [ebp - 0xc]
00e51e19 mov dword ptr fs:[0] ecx
00e51e20 pop ecx
00e51e21 pop esi
00e51e22 leave
00e51e23 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
