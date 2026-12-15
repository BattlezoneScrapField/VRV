# FUN_00ff5dcc (0x215dcc)

- Ticket: T-331
- RVA: `0x215dcc` / VA: `0xff5dcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 24 instructions
- Body SHA256: `4c319f1b8aa60ec5f75d1d95e6ad99f997eee3fc699defa3fd763099c0d63f95`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x215dcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x215dcc.txt`

<!-- procedure-contracts: 0x215dcc -->

## Observed static contract
- Direct callees observed: 0x74575 (memcpy)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:3, add:2, lea:1, cmp:1, jbe:1, xor:1, jmp:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xff5de9, 0xff5dfb, 0xe54575

## Supported behavioral claims
This body a 24-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, pop:3, add:2, lea:1, cmp:1, jbe:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74575 (memcpy). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x215dcc; no runtime behavior is claimed.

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
00ff5dcc push ebp
00ff5dcd mov ebp esp
00ff5dcf push esi
00ff5dd0 mov esi ecx
00ff5dd2 push edi
00ff5dd3 mov edi dword ptr [ebp + 0xc]
00ff5dd6 mov ecx dword ptr [esi + 0x20]
00ff5dd9 lea eax [ecx + edi]
00ff5ddc cmp eax dword ptr [esi + 0x28]
00ff5ddf jbe 0xff5de9
00ff5de1 mov byte ptr [esi + 0x56] 0
00ff5de5 xor al al
00ff5de7 jmp 0xff5dfb
00ff5de9 push edi
00ff5dea push ecx
00ff5deb push dword ptr [ebp + 8]
00ff5dee call 0xe54575
00ff5df3 add esp 0xc
00ff5df6 mov al 1
00ff5df8 add dword ptr [esi + 0x20] edi
00ff5dfb pop edi
00ff5dfc pop esi
00ff5dfd pop ebp
00ff5dfe ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
