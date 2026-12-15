# FUN_00f7ef7b (0x19ef7b)

- Ticket: T-335
- RVA: `0x19ef7b` / VA: `0xf7ef7b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 289 bytes, decoded 289 bytes, 72 instructions
- Body SHA256: `0cea3823adab917e80f006b3b13bcd95597cdb191186426776c3f265f5d1a823`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x19ef7b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19ef7b.txt`

<!-- procedure-contracts: 0x19ef7b -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x19fd16 (FUN_00f7fd01), 0x19fe8e (FUN_00f7fe7b)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:28, pop:14, push:11, cmp:4, jne:4, call:4, xor:2, inc:1, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a9dd0, 0x119e2a8, 0xf7efcb, 0x11aa094, 0x110d6a8, 0xf7f009, 0x11aa0bc, 0x110d6a8

## Supported behavioral claims
This body a 72-instruction body over 289 retained bytes with 2 observed direct callers. Mnemonic profile: mov:28, pop:14, push:11, cmp:4, jne:4, call:4, xor:2, inc:1. Branch census: {"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x19fd16 (FUN_00f7fd01), 0x19fe8e (FUN_00f7fe7b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19ef7b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00f7ef7b push ebx
00f7ef7c xor ebx ebx
00f7ef7e xor al al
00f7ef80 push esi
00f7ef81 inc ebx
00f7ef82 mov esi 0x11a9dd0
00f7ef87 cmp dword ptr [0x127027c] 0
00f7ef8e push edi
00f7ef8f mov edi 0x119e2a8
00f7ef94 jne 0xf7efcb
00f7ef96 push 0x11aa094
00f7ef9b push 0xb642054
00f7efa0 mov dword ptr [0xb642060] edi
00f7efa6 mov dword ptr [0xb642058] esi
00f7efac mov dword ptr [0xb64205c] 0x31c
00f7efb6 mov dword ptr [0xb642064] ebx
00f7efbc mov byte ptr [0xb642069] bl
00f7efc2 call 0x110d6a8
00f7efc7 pop ecx
00f7efc8 pop ecx
00f7efc9 mov al bl
00f7efcb cmp dword ptr [0x127024c] 0
00f7efd2 jne 0xf7f009
00f7efd4 push 0x11aa0bc
00f7efd9 push 0xb642054
00f7efde mov dword ptr [0xb642060] edi
00f7efe4 mov dword ptr [0xb642058] esi
00f7efea mov dword ptr [0xb64205c] 0x324
00f7eff4 mov dword ptr [0xb642064] ebx
00f7effa mov byte ptr [0xb642069] bl
00f7f000 call 0x110d6a8
00f7f005 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
