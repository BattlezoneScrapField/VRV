# FUN_00dfc4cf (0x1c4cf)

- Ticket: T-332
- RVA: `0x1c4cf` / VA: `0xdfc4cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `e0d76eba1608958a037eab0755ec05a49d3547b5f567f1c96b7ce6fb487ab836`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1c4cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c4cf.txt`

<!-- procedure-contracts: 0x1c4cf -->

## Observed static contract
- Direct callees observed: 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x119b210, 0xf3259d, 0xdfc509, 0xdfc4fc, 0xfceb03, 0xdfc509, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c4cf; no runtime behavior is claimed.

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
00dfc4cf push ebp
00dfc4d0 mov ebp esp
00dfc4d2 push esi
00dfc4d3 mov esi ecx
00dfc4d5 mov dword ptr [esi] 0x119b210
00dfc4db call 0xf3259d
00dfc4e0 test byte ptr [ebp + 8] 1
00dfc4e4 je 0xdfc509
00dfc4e6 test byte ptr [ebp + 8] 4
00dfc4ea jne 0xdfc4fc
00dfc4ec and dword ptr [esi + 0x2e0] 0
00dfc4f3 mov ecx esi
00dfc4f5 call 0xfceb03
00dfc4fa jmp 0xdfc509
00dfc4fc push 0x810
00dfc501 push esi
00dfc502 call 0xdeabb0
00dfc507 pop ecx
00dfc508 pop ecx
00dfc509 mov eax esi
00dfc50b pop esi
00dfc50c pop ebp
00dfc50d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
