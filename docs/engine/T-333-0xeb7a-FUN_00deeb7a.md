# FUN_00deeb7a (0xeb7a)

- Ticket: T-333
- RVA: `0xeb7a` / VA: `0xdeeb7a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `9a9392b9f246afb59e42dd97a0772f00cacaeafd9db050877397765f5ff35583`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xeb7a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb7a.txt`

<!-- procedure-contracts: 0xeb7a -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1189594, 0xea37e5, 0xdeebb1, 0xdeeba4, 0x110c88b, 0xdeebb1, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb7a; no runtime behavior is claimed.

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
00deeb7a push ebp
00deeb7b mov ebp esp
00deeb7d push esi
00deeb7e mov esi ecx
00deeb80 mov dword ptr [esi] 0x1189594
00deeb86 call 0xea37e5
00deeb8b test byte ptr [ebp + 8] 1
00deeb8f je 0xdeebb1
00deeb91 test byte ptr [ebp + 8] 4
00deeb95 jne 0xdeeba4
00deeb97 push esi
00deeb98 mov ecx 0x14ad1b0
00deeb9d call 0x110c88b
00deeba2 jmp 0xdeebb1
00deeba4 push 0x174
00deeba9 push esi
00deebaa call 0xdeabb0
00deebaf pop ecx
00deebb0 pop ecx
00deebb1 mov eax esi
00deebb3 pop esi
00deebb4 pop ebp
00deebb5 ret 4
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
