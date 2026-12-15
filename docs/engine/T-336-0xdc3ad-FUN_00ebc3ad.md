# FUN_00ebc3ad (0xdc3ad)

- Ticket: T-336
- RVA: `0xdc3ad` / VA: `0xebc3ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 55 instructions
- Body SHA256: `dd95e4b8a222045ba1f1a721d2c812ac9693d58a3c580e236cab99d0a5f88e82`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xdc3ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc3ad.txt`

<!-- procedure-contracts: 0xdc3ad -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xdbf65 (FUN_00ebbf65), 0xdbef8 (FUN_00ebbef8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:19, je:8, test:7, call:4, jmp:4, push:3, xor:3, cmp:2, pop:2, jne:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebc433, 0xebc3db, 0xdeb37d, 0xebc3e2, 0xebc3e2, 0xebc3e2, 0xebbf65, 0xebc3f6

## Supported behavioral claims
This body a 55-instruction body over 139 retained bytes with 0 observed direct callers. Mnemonic profile: mov:19, je:8, test:7, call:4, jmp:4, push:3, xor:3, cmp:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xdbf65 (FUN_00ebbf65), 0xdbef8 (FUN_00ebbef8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdc3ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00ebc3ad push esi
00ebc3ae mov esi ecx
00ebc3b0 push edi
00ebc3b1 cmp dword ptr [esi + 0x1c] 0
00ebc3b5 je 0xebc433
00ebc3b7 cmp dword ptr [esi + 0x28] 0
00ebc3bb je 0xebc3db
00ebc3bd mov ecx dword ptr [esi + 0x3c]
00ebc3c0 call 0xdeb37d
00ebc3c5 mov ecx dword ptr [esi + 0x38]
00ebc3c8 mov edi eax
00ebc3ca test ecx ecx
00ebc3cc je 0xebc3e2
00ebc3ce mov edx dword ptr [ecx]
00ebc3d0 call dword ptr [edx + 0x18]
00ebc3d3 test al al
00ebc3d5 je 0xebc3e2
00ebc3d7 xor edi edi
00ebc3d9 jmp 0xebc3e2
00ebc3db call 0xebbf65
00ebc3e0 mov edi eax
00ebc3e2 test edi edi
00ebc3e4 je 0xebc3f6
00ebc3e6 push edi
00ebc3e7 mov ecx esi
00ebc3e9 call 0xebbef8
00ebc3ee test al al
00ebc3f0 je 0xebc3f6
00ebc3f2 mov al 1
00ebc3f4 jmp 0xebc3f8
00ebc3f6 xor al al
00ebc3f8 mov ecx dword ptr [esi + 0x28]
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
