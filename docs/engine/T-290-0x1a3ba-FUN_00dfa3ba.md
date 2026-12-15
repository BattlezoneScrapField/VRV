# FUN_00dfa3ba (0x1a3ba)

- Ticket: T-290
- RVA: `0x1a3ba` / VA: `0xdfa3ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `2e5fac1c80fff805784576a3af7269bdca6adba42e09244f4da8c5e52a17d86d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-290-0x1a3ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1a3ba.txt`

<!-- procedure-contracts: 0x1a3ba -->

## Observed static contract
- Direct callees observed: 0x1a4a1 (FUN_00dfa4a1), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdfa4a1, 0xdfa3eb, 0xdfa3de, 0x110c88b, 0xdfa3eb, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1a4a1 (FUN_00dfa4a1), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1a3ba; no runtime behavior is claimed.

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
00dfa3ba push ebp
00dfa3bb mov ebp esp
00dfa3bd push esi
00dfa3be mov esi ecx
00dfa3c0 call 0xdfa4a1
00dfa3c5 test byte ptr [ebp + 8] 1
00dfa3c9 je 0xdfa3eb
00dfa3cb test byte ptr [ebp + 8] 4
00dfa3cf jne 0xdfa3de
00dfa3d1 push esi
00dfa3d2 mov ecx 0x16bb638
00dfa3d7 call 0x110c88b
00dfa3dc jmp 0xdfa3eb
00dfa3de push 0x2c0
00dfa3e3 push esi
00dfa3e4 call 0xdeabb0
00dfa3e9 pop ecx
00dfa3ea pop ecx
00dfa3eb mov eax esi
00dfa3ed pop esi
00dfa3ee pop ebp
00dfa3ef ret 4
```

## Acceptance
The per-RVA result in [acceptance-t290.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t290.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-290` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
