# FUN_00f5cdc3 (0x17cdc3)

- Ticket: T-337
- RVA: `0x17cdc3` / VA: `0xf5cdc3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 39 instructions
- Body SHA256: `176a65dfd44d8a8025425249b4333104dd3980338b83abbf1aadee40fab3dece`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x17cdc3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17cdc3.txt`

<!-- procedure-contracts: 0x17cdc3 -->

## Observed static contract
- Direct callees observed: 0x22f302 (FUN_0100f302), 0x185a3c (FUN_00f65a3c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:14, mov:11, call:5, pop:4, lea:3, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11bf814, 0x100f302, 0x11a4d84, 0x119b1f8, 0xf65a3c

## Supported behavioral claims
This body a 39-instruction body over 99 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:11, call:5, pop:4, lea:3, and:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x22f302 (FUN_0100f302), 0x185a3c (FUN_00f65a3c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17cdc3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00f5cdc3 push ebp
00f5cdc4 mov ebp esp
00f5cdc6 push ebx
00f5cdc7 push esi
00f5cdc8 push edi
00f5cdc9 mov edi dword ptr [ebp + 8]
00f5cdcc mov ebx ecx
00f5cdce push 0x11bf814
00f5cdd3 push 4
00f5cdd5 mov ecx edi
00f5cdd7 mov eax dword ptr [edi]
00f5cdd9 lea esi [ebx + 0x9f4]
00f5cddf push esi
00f5cde0 call dword ptr [eax + 0x34]
00f5cde3 mov ecx esi
00f5cde5 call 0x100f302
00f5cdea mov edx dword ptr [edi]
00f5cdec lea eax [ebx + 0xa00]
00f5cdf2 push 0x11a4d84
00f5cdf7 push 0x40
00f5cdf9 push eax
00f5cdfa mov ecx edi
00f5cdfc call dword ptr [edx + 0x1c]
00f5cdff mov eax dword ptr [edi]
00f5ce01 lea esi [ebx + 0xa40]
00f5ce07 push 0x119b1f8
00f5ce0c push 4
00f5ce0e push esi
00f5ce0f mov ecx edi
00f5ce11 call dword ptr [eax + 0x34]
00f5ce14 and dword ptr [esi] 0
00f5ce17 mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
