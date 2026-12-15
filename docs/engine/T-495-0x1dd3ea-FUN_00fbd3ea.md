# FUN_00fbd3ea (0x1dd3ea)

- Ticket: T-495
- RVA: `0x1dd3ea` / VA: `0xfbd3ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 12 instructions
- Body SHA256: `e12195497bd69c49f8d3be1c68cd2aa4051f0653e2815f4124dff536fd370046`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-495-0x1dd3ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd3ea.txt`

<!-- procedure-contracts: 0x1dd3ea -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (16 total): 0x1be767 (FUN_00f9e5cd), 0x1d0eec (FUN_00fb0ed6), 0x1d33f5 (FUN_00fb33a7), 0x1d95c2 (FUN_00fb93d7), 0x1d9c34 (FUN_00fb9c0d), 0x1d9d6d (FUN_00fb9cb5), 0x1da587 (FUN_00fba4f9), 0x1da5d6 (FUN_00fba5a7)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfbd407, 0xfbd40c

## Supported behavioral claims
A 12-instruction body over 38 retained bytes with 16 observed direct callers. Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, jmp:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1be767 (FUN_00f9e5cd), 0x1d0eec (FUN_00fb0ed6), 0x1d33f5 (FUN_00fb33a7), 0x1d95c2 (FUN_00fb93d7), 0x1d9c34 (FUN_00fb9c0d), 0x1d9d6d (FUN_00fb9cb5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd3ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00fbd3ea push ebp
00fbd3eb mov ebp esp
00fbd3ed mov eax dword ptr [ebp + 8]
00fbd3f0 cmp eax 0xf
00fbd3f3 ja 0xfbd407
00fbd3f5 imul edx eax 0x3e010
00fbd3fb mov eax dword ptr [ecx + 0x1f0]
00fbd401 mov eax dword ptr [edx + eax + 4]
00fbd405 jmp 0xfbd40c
00fbd407 mov eax 0xfffffc22
00fbd40c pop ebp
00fbd40d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t495.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t495.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-495` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
