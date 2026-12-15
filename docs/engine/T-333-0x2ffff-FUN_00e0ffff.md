# FUN_00e0ffff (0x2ffff)

- Ticket: T-333
- RVA: `0x2ffff` / VA: `0xe0ffff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `0b0d057d027b8ba8e4c958997a2265c813dff202b16f6e1ecc4ad15ecb1aee65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2ffff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ffff.txt`

<!-- procedure-contracts: 0x2ffff -->

## Observed static contract
- Direct callees observed: 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11b84e8, 0xfe41c2, 0xe10039, 0xe1002c, 0xfceb03, 0xe10039, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ffff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e0ffff push ebp
00e10000 mov ebp esp
00e10002 push esi
00e10003 mov esi ecx
00e10005 mov dword ptr [esi] 0x11b84e8
00e1000b call 0xfe41c2
00e10010 test byte ptr [ebp + 8] 1
00e10014 je 0xe10039
00e10016 test byte ptr [ebp + 8] 4
00e1001a jne 0xe1002c
00e1001c and dword ptr [esi + 0x2e0] 0
00e10023 mov ecx esi
00e10025 call 0xfceb03
00e1002a jmp 0xe10039
00e1002c push 0x4e0
00e10031 push esi
00e10032 call 0xdeabb0
00e10037 pop ecx
00e10038 pop ecx
00e10039 mov eax esi
00e1003b pop esi
00e1003c pop ebp
00e1003d ret 4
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
