# FUN_00defa88 (0xfa88)

- Ticket: T-333
- RVA: `0xfa88` / VA: `0xdefa88`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `2cb78925b02da2c50736c82cc72fdc4e6f9c68bdf0e12073c364e3070ec22e57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfa88.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfa88.txt`

<!-- procedure-contracts: 0xfa88 -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea37e5, 0xdefab9, 0xdefaac, 0x110c88b, 0xdefab9, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfa88; no runtime behavior is claimed.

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
00defa88 push ebp
00defa89 mov ebp esp
00defa8b push esi
00defa8c mov esi ecx
00defa8e call 0xea37e5
00defa93 test byte ptr [ebp + 8] 1
00defa97 je 0xdefab9
00defa99 test byte ptr [ebp + 8] 4
00defa9d jne 0xdefaac
00defa9f push esi
00defaa0 mov ecx 0x14ae8b0
00defaa5 call 0x110c88b
00defaaa jmp 0xdefab9
00defaac push 0x180
00defab1 push esi
00defab2 call 0xdeabb0
00defab7 pop ecx
00defab8 pop ecx
00defab9 mov eax esi
00defabb pop esi
00defabc pop ebp
00defabd ret 4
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
