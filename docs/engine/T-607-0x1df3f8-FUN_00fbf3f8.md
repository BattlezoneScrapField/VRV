# FUN_00fbf3f8 (0x1df3f8)

- Ticket: T-607
- RVA: `0x1df3f8` / VA: `0xfbf3f8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 57 instructions
- Body SHA256: `fbd91cac08e6b99073b09dfbffa37f171b5a62df712d87d1cc246119df9a234a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1df3f8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df3f8.txt`

<!-- procedure-contracts: 0x1df3f8 -->

## Observed static contract
- Direct callees observed: 0x1df39d (FUN_00fbf39d), 0x1e0187 (FUN_00fc0187), 0x32d6a8 (FUN_0110d6a8), 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (7 total): 0x1c56be (FUN_00fa5538), 0x1ddfc3 (FUN_00fbde1a), 0x1de304 (FUN_00fbe2cf), 0x1de680 (FUN_00fbe63c), 0x1debe9 (FUN_00fbea82), 0x1df342 (FUN_00fbf192), 0x1df769 (FUN_00fbf4dd)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:19, push:8, cmp:6, call:5, je:4, pop:4, jne:2, jmp:2, and:2, xor:1, add:1, jge:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123da00, 0x123d9fc, 0xfbf417, 0xfbf417, 0xfbf419, 0x123d9f4, 0xfbf39d, 0x123db2e

## Supported behavioral claims
A 57-instruction body over 229 retained bytes with 7 observed direct callers. Mnemonic profile: mov:19, push:8, cmp:6, call:5, je:4, pop:4, jne:2, jmp:2, and:2, xor:1, add:1, jge:1. Branch census: {"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1df39d (FUN_00fbf39d), 0x1e0187 (FUN_00fc0187), 0x32d6a8 (FUN_0110d6a8), 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1c56be (FUN_00fa5538), 0x1ddfc3 (FUN_00fbde1a), 0x1de304 (FUN_00fbe2cf), 0x1de680 (FUN_00fbe63c), 0x1debe9 (FUN_00fbea82), 0x1df342 (FUN_00fbf192). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df3f8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00fbf3f8 mov eax dword ptr [0x123da00]
00fbf3fd push ebx
00fbf3fe push esi
00fbf3ff mov byte ptr [0x129a9fc] 1
00fbf406 cmp dword ptr [0x123d9fc] eax
00fbf40c jne 0xfbf417
00fbf40e cmp eax -1
00fbf411 je 0xfbf417
00fbf413 mov bl 1
00fbf415 jmp 0xfbf419
00fbf417 xor bl bl
00fbf419 mov ecx dword ptr [0x123d9f4]
00fbf41f call 0xfbf39d
00fbf424 mov cl byte ptr [0x123db2e]
00fbf42a mov esi eax
00fbf42c mov dword ptr [0x123da00] esi
00fbf432 call 0xfc0187
00fbf437 push eax
00fbf438 push esi
00fbf439 push 0x11b29b4
00fbf43e push 0xb642054
00fbf443 mov dword ptr [0x123d9fc] eax
00fbf448 mov dword ptr [0xb642060] 0x1185e58
00fbf452 mov dword ptr [0xb642058] 0x11b27f4
00fbf45c mov dword ptr [0xb64205c] 0x4dd
00fbf466 mov dword ptr [0xb642064] 3
00fbf470 mov byte ptr [0xb642069] 1
00fbf477 call 0x110d6a8
00fbf47c add esp 0x10
00fbf47f cmp dword ptr [0x123d9fc] 0
00fbf486 jge 0xfbf4af
00fbf488 test bl bl
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
