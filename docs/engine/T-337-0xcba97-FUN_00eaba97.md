# FUN_00eaba97 (0xcba97)

- Ticket: T-337
- RVA: `0xcba97` / VA: `0xeaba97`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 14 instructions
- Body SHA256: `a4d4c0cfe254e0a3db76dc247e3681e1c6d2ffe37b188124766511d798457870`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcba97.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcba97.txt`

<!-- procedure-contracts: 0xcba97 -->

## Observed static contract
- Direct callees observed: 0xcbac6 (FUN_00eabac6), 0xcbc1d (FUN_00eabc1d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:5, call:2, push:1, cmp:1, jne:1, test:1, je:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeabac6, 0xeababe, 0xeabc1d, 0xeababe, 0xec2826

## Supported behavioral claims
This body a 14-instruction body over 47 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, call:2, push:1, cmp:1, jne:1, test:1, je:1, pop:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1}. Resolved callees (sample): 0xcbac6 (FUN_00eabac6), 0xcbc1d (FUN_00eabc1d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcba97; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eaba97 push esi
00eaba98 mov esi ecx
00eaba9a call 0xeabac6
00eaba9f cmp byte ptr [esi + 0x7c] 0
00eabaa3 jne 0xeababe
00eabaa5 mov ecx dword ptr [esi + 0x34]
00eabaa8 call 0xeabc1d
00eabaad mov dword ptr [esi + 0x80] eax
00eabab3 test eax eax
00eabab5 je 0xeababe
00eabab7 mov dword ptr [esi + 0x24] 0x12
00eababe mov ecx esi
00eabac0 pop esi
00eabac1 jmp 0xec2826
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
