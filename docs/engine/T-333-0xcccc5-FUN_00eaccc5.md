# FUN_00eaccc5 (0xcccc5)

- Ticket: T-333
- RVA: `0xcccc5` / VA: `0xeaccc5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 21 instructions
- Body SHA256: `fb6c6e0f01773637bf99cce823648036f26bb7075a9e342a2eac6af90954fe3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xcccc5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcccc5.txt`

<!-- procedure-contracts: 0xcccc5 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 2}`
- Mnemonic profile: mov:8, pop:3, call:2, test:2, ret:2, push:1, jne:1, je:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xeaccdd, 0xeaccf2

## Supported behavioral claims
This body a 21-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, pop:3, call:2, test:2, ret:2, push:1, jne:1, je:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcccc5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eaccc5 push esi
00eaccc6 mov esi ecx
00eaccc8 mov ecx dword ptr [esi + 0x2c]
00eacccb call 0xdeb37d
00eaccd0 test eax eax
00eaccd2 jne 0xeaccdd
00eaccd4 mov dword ptr [esi + 0x34] 3
00eaccdb pop esi
00eaccdc ret
00eaccdd mov ecx dword ptr [esi + 0x18]
00eacce0 mov eax dword ptr [ecx]
00eacce2 call dword ptr [eax + 0x18]
00eacce5 test al al
00eacce7 je 0xeaccf2
00eacce9 mov dword ptr [esi + 0x34] 4
00eaccf0 pop esi
00eaccf1 ret
00eaccf2 mov ecx dword ptr [esi + 0x18]
00eaccf5 pop esi
00eaccf6 mov eax dword ptr [ecx]
00eaccf8 jmp dword ptr [eax + 0x1c]
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
