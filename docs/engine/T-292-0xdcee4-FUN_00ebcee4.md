# FUN_00ebcee4 (0xdcee4)

- Ticket: T-292
- RVA: `0xdcee4` / VA: `0xebcee4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `f76d3172f97ab815118e9695570fa0489c0fda5fa458d15583478bcfc5119cab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xdcee4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdcee4.txt`

<!-- procedure-contracts: 0xdcee4 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc)
- Direct callers observed (1 total): 0x10c79 (FUN_00df0c73)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ed5f, 0x123c034, 0x118dec0, 0xec0cbe, 0xeaa5dc

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc). Direct callers (sample): 0x10c79 (FUN_00df0c73). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdcee4; no runtime behavior is claimed.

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
00ebcee4 push ebp
00ebcee5 mov ebp esp
00ebcee7 push -1
00ebcee9 push 0x111ed5f
00ebceee mov eax dword ptr fs:[0]
00ebcef4 push eax
00ebcef5 push esi
00ebcef6 mov eax dword ptr [0x123c034]
00ebcefb xor eax ebp
00ebcefd push eax
00ebcefe lea eax [ebp - 0xc]
00ebcf01 mov dword ptr fs:[0] eax
00ebcf07 mov esi ecx
00ebcf09 mov dword ptr [esi] 0x118dec0
00ebcf0f call 0xec0cbe
00ebcf14 and dword ptr [esi + 0x20] 0
00ebcf18 mov ecx esi
00ebcf1a call 0xeaa5dc
00ebcf1f mov ecx dword ptr [ebp - 0xc]
00ebcf22 mov dword ptr fs:[0] ecx
00ebcf29 pop ecx
00ebcf2a pop esi
00ebcf2b leave
00ebcf2c ret
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
