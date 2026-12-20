# FUN_00fcad2a (0x1ead2a)

- Ticket: T-607
- RVA: `0x1ead2a` / VA: `0xfcad2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 31 instructions
- Body SHA256: `a3b101f9c7bdff3eada5aaf96f1291cb4ac3482d45275f6e66873e8530254232`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ead2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ead2a.txt`

<!-- procedure-contracts: 0x1ead2a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (13 total): 0x11a339 (unnamed), 0x11ae46 (FUN_00efaddb), 0x11ae84 (FUN_00efaddb), 0x1c3a79 (FUN_00fa3a3b), 0x1d4e7b (FUN_00fb4e6c), 0x1d4ec5 (unnamed), 0x1db5d8 (FUN_00fbb579), 0x1dbae5 (FUN_00fbba67)
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, cmp:6, add:3, jl:2, cmovg:2, jne:2, push:1, test:1, jle:1, sub:1, jmp:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcad58, 0xfcad4e, 0xfcad44, 0xfcad72, 0xfcad6f, 0xfcad65

## Supported behavioral claims
A 31-instruction body over 90 retained bytes with 13 observed direct callers. Mnemonic profile: mov:8, cmp:6, add:3, jl:2, cmovg:2, jne:2, push:1, test:1, jle:1, sub:1, jmp:1, pop:1. Branch census: {"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x11a339 (unnamed), 0x11ae46 (FUN_00efaddb), 0x11ae84 (FUN_00efaddb), 0x1c3a79 (FUN_00fa3a3b), 0x1d4e7b (FUN_00fb4e6c), 0x1d4ec5 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ead2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fcad2a mov ecx dword ptr [0x129aa58]
00fcad30 push esi
00fcad31 mov esi 0x7fffffff
00fcad36 mov edx esi
00fcad38 test ecx ecx
00fcad3a jle 0xfcad58
00fcad3c mov eax dword ptr [0x129aa54]
00fcad41 add eax 8
00fcad44 cmp dword ptr [eax] 0
00fcad47 jl 0xfcad4e
00fcad49 cmp edx dword ptr [eax]
00fcad4b cmovg edx dword ptr [eax]
00fcad4e add eax 0xf70
00fcad53 sub ecx 1
00fcad56 jne 0xfcad44
00fcad58 mov ecx dword ptr [0x16adcf8]
00fcad5e mov eax dword ptr [0x16adcfc]
00fcad63 jmp 0xfcad72
00fcad65 cmp dword ptr [ecx] 0
00fcad68 jl 0xfcad6f
00fcad6a cmp edx dword ptr [ecx]
00fcad6c cmovg edx dword ptr [ecx]
00fcad6f add ecx 4
00fcad72 cmp ecx eax
00fcad74 jne 0xfcad65
00fcad76 cmp edx esi
00fcad78 mov eax 0xfffffc22
00fcad7d pop esi
00fcad7e cmove edx eax
00fcad81 mov eax edx
00fcad83 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
