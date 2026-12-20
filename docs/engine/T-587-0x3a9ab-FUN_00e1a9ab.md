# FUN_00e1a9ab (0x3a9ab)

- Ticket: T-587
- RVA: `0x3a9ab` / VA: `0xe1a9ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `70795359b4c4775d8fe12bd9c03d75a581868827bfb1931c4a4a2957d29638c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0x3a9ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3a9ab.txt`

<!-- procedure-contracts: 0x3a9ab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x3a75e (FUN_00e1a712), 0x3a778 (FUN_00e1a712), 0x3aea5 (FUN_00e1ae54)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, cmp:2, jne:2, push:1, xor:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe1a9ca, 0xe1a9ca, 0xe1a9cc

## Supported behavioral claims
A 15-instruction body over 37 retained bytes with 3 observed direct callers. Mnemonic profile: mov:6, cmp:2, jne:2, push:1, xor:1, jmp:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x3a75e (FUN_00e1a712), 0x3a778 (FUN_00e1a712), 0x3aea5 (FUN_00e1ae54). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3a9ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00e1a9ab push ebp
00e1a9ac mov ebp esp
00e1a9ae mov ecx dword ptr [ebp + 8]
00e1a9b1 mov edx dword ptr [ebp + 0xc]
00e1a9b4 mov ax word ptr [ecx]
00e1a9b7 cmp ax word ptr [edx]
00e1a9ba jne 0xe1a9ca
00e1a9bc mov ax word ptr [ecx + 2]
00e1a9c0 cmp ax word ptr [edx + 2]
00e1a9c4 jne 0xe1a9ca
00e1a9c6 xor al al
00e1a9c8 jmp 0xe1a9cc
00e1a9ca mov al 1
00e1a9cc pop ebp
00e1a9cd ret 8
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
