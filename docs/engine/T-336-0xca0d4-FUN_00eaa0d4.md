# FUN_00eaa0d4 (0xca0d4)

- Ticket: T-336
- RVA: `0xca0d4` / VA: `0xeaa0d4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `f2db4201cb15eb96b1b7dde26f54baadf94c68024341cfda55c85483e85d4dc4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xca0d4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca0d4.txt`

<!-- procedure-contracts: 0xca0d4 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc)
- Direct callers observed (1 total): 0xf7e8 (FUN_00def7e2)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e2d7, 0x123c034, 0x118adc4, 0xec0cbe, 0xeaa5dc

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc). Direct callers (sample): 0xf7e8 (FUN_00def7e2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca0d4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eaa0d4 push ebp
00eaa0d5 mov ebp esp
00eaa0d7 push -1
00eaa0d9 push 0x111e2d7
00eaa0de mov eax dword ptr fs:[0]
00eaa0e4 push eax
00eaa0e5 push esi
00eaa0e6 mov eax dword ptr [0x123c034]
00eaa0eb xor eax ebp
00eaa0ed push eax
00eaa0ee lea eax [ebp - 0xc]
00eaa0f1 mov dword ptr fs:[0] eax
00eaa0f7 mov esi ecx
00eaa0f9 mov dword ptr [esi] 0x118adc4
00eaa0ff call 0xec0cbe
00eaa104 and dword ptr [esi + 0x20] 0
00eaa108 mov ecx esi
00eaa10a call 0xeaa5dc
00eaa10f mov ecx dword ptr [ebp - 0xc]
00eaa112 mov dword ptr fs:[0] ecx
00eaa119 pop ecx
00eaa11a pop esi
00eaa11b leave
00eaa11c ret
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
