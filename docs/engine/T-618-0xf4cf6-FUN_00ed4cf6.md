# FUN_00ed4cf6 (0xf4cf6)

- Ticket: T-618
- RVA: `0xf4cf6` / VA: `0xed4cf6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 26 instructions
- Body SHA256: `f8bfe4cf3df597c6a44efbf3fbafa0b54b5fd95b4c891f89e9f31c227a06a8b0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-618-0xf4cf6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf4cf6.txt`

<!-- procedure-contracts: 0xf4cf6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xef184 (FUN_00ecf0f9), 0xf5b1d (FUN_00ed5a61)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, cmp:3, pop:3, xor:1, jne:1, jmp:1, jbe:1, call:1, or:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed4d08, 0xed4d27, 0xed4d24, 0xed4d10

## Supported behavioral claims
A 26-instruction body over 52 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:4, cmp:3, pop:3, xor:1, jne:1, jmp:1, jbe:1, call:1, or:1, inc:1, jb:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xef184 (FUN_00ecf0f9), 0xf5b1d (FUN_00ed5a61). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf4cf6; no runtime behavior is claimed.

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
00ed4cf6 push esi
00ed4cf7 push edi
00ed4cf8 mov edi ecx
00ed4cfa xor esi esi
00ed4cfc cmp dword ptr [edi + 4] esi
00ed4cff jne 0xed4d08
00ed4d01 mov eax 0x800401f0
00ed4d06 jmp 0xed4d27
00ed4d08 push ebx
00ed4d09 mov ebx esi
00ed4d0b cmp dword ptr [edi + 0x10] esi
00ed4d0e jbe 0xed4d24
00ed4d10 mov eax dword ptr [edi + 4]
00ed4d13 mov ecx dword ptr [eax + ebx*4]
00ed4d16 push ecx
00ed4d17 mov edx dword ptr [ecx]
00ed4d19 call dword ptr [edx + 0x48]
00ed4d1c or esi eax
00ed4d1e inc ebx
00ed4d1f cmp ebx dword ptr [edi + 0x10]
00ed4d22 jb 0xed4d10
00ed4d24 mov eax esi
00ed4d26 pop ebx
00ed4d27 pop edi
00ed4d28 pop esi
00ed4d29 ret
```

## Acceptance
The per-RVA result in [acceptance-t618.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t618.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-618` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
