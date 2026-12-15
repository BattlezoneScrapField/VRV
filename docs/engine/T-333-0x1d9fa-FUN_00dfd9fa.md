# FUN_00dfd9fa (0x1d9fa)

- Ticket: T-333
- RVA: `0x1d9fa` / VA: `0xdfd9fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `3e0faa4a40b75b64ebe1ef44a6604d5c4105c5d86ebc99451589d769b24631b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1d9fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9fa.txt`

<!-- procedure-contracts: 0x1d9fa -->

## Observed static contract
- Direct callees observed: 0x163d10 (FUN_00f43d10), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf43d10, 0xdfda2e, 0xdfda21, 0xfceb03, 0xdfda2e, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x163d10 (FUN_00f43d10), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d9fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00dfd9fa push ebp
00dfd9fb mov ebp esp
00dfd9fd push esi
00dfd9fe mov esi ecx
00dfda00 call 0xf43d10
00dfda05 test byte ptr [ebp + 8] 1
00dfda09 je 0xdfda2e
00dfda0b test byte ptr [ebp + 8] 4
00dfda0f jne 0xdfda21
00dfda11 and dword ptr [esi + 0x2e0] 0
00dfda18 mov ecx esi
00dfda1a call 0xfceb03
00dfda1f jmp 0xdfda2e
00dfda21 push 0x8f0
00dfda26 push esi
00dfda27 call 0xdeabb0
00dfda2c pop ecx
00dfda2d pop ecx
00dfda2e mov eax esi
00dfda30 pop esi
00dfda31 pop ebp
00dfda32 ret 4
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
