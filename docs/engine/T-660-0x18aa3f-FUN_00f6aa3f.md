# FUN_00f6aa3f (0x18aa3f)

- Ticket: T-660
- RVA: `0x18aa3f` / VA: `0xf6aa3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 24 instructions
- Body SHA256: `45711fa59d132638e016fbc0417ab52f5eb950e1b68447a0d0e791e8946bfbee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-660-0x18aa3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18aa3f.txt`

<!-- procedure-contracts: 0x18aa3f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x20e09 (FUN_00e00e03)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}`
- Mnemonic profile: mov:5, push:4, pop:3, cmp:2, xor:1, jle:1, lea:1, test:1, je:1, call:1, inc:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a6b24, 0xf6aa73, 0xf6aa66, 0xf6aa5a, 0xf1e098

## Supported behavioral claims
A 24-instruction body over 61 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, push:4, pop:3, cmp:2, xor:1, jle:1, lea:1, test:1, je:1, call:1, inc:1, add:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0x20e09 (FUN_00e00e03). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18aa3f; no runtime behavior is claimed.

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
00f6aa3f push esi
00f6aa40 mov esi ecx
00f6aa42 push edi
00f6aa43 xor edi edi
00f6aa45 mov dword ptr [esi] 0x11a6b24
00f6aa4b cmp dword ptr [esi + 0x524] edi
00f6aa51 jle 0xf6aa73
00f6aa53 push ebx
00f6aa54 lea ebx [esi + 0x924]
00f6aa5a mov ecx dword ptr [ebx]
00f6aa5c test ecx ecx
00f6aa5e je 0xf6aa66
00f6aa60 mov eax dword ptr [ecx]
00f6aa62 push 1
00f6aa64 call dword ptr [eax]
00f6aa66 inc edi
00f6aa67 add ebx 4
00f6aa6a cmp edi dword ptr [esi + 0x524]
00f6aa70 jl 0xf6aa5a
00f6aa72 pop ebx
00f6aa73 pop edi
00f6aa74 mov ecx esi
00f6aa76 pop esi
00f6aa77 jmp 0xf1e098
```

## Acceptance
The per-RVA result in [acceptance-t660.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t660.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-660` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
