# FUN_010beaf0 (0x2deaf0)

- Ticket: T-519
- RVA: `0x2deaf0` / VA: `0x10beaf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 22 instructions
- Body SHA256: `ed66a31b123f2d74a0a421d16799a99a6aecb32c037610b7cd6d7dfddeb90d9f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0x2deaf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2deaf0.txt`

<!-- procedure-contracts: 0x2deaf0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0x713b9 (FUN_00e511e1), 0x713cd (FUN_00e511e1), 0x71771 (FUN_00e511e1), 0x1026a0 (FUN_00ee268a), 0x102711 (FUN_00ee268a), 0x2d5c28 (FUN_010b5900), 0x2d5c3a (FUN_010b5900)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:6, pop:4, cmp:3, push:2, je:2, ret:2, add:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10beb0e, 0x10beb15, 0x10beb01

## Supported behavioral claims
A 22-instruction body over 44 retained bytes with 7 observed direct callers. Mnemonic profile: mov:6, pop:4, cmp:3, push:2, je:2, ret:2, add:1, jne:1, xor:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x713b9 (FUN_00e511e1), 0x713cd (FUN_00e511e1), 0x71771 (FUN_00e511e1), 0x1026a0 (FUN_00ee268a), 0x102711 (FUN_00ee268a), 0x2d5c28 (FUN_010b5900). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2deaf0; no runtime behavior is claimed.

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
010beaf0 push ebp
010beaf1 mov ebp esp
010beaf3 mov eax dword ptr [ecx + 0x18]
010beaf6 mov ecx dword ptr [ecx + 0x1c]
010beaf9 push esi
010beafa cmp eax ecx
010beafc je 0x10beb0e
010beafe mov esi dword ptr [ebp + 8]
010beb01 mov edx dword ptr [eax]
010beb03 cmp dword ptr [edx] esi
010beb05 je 0x10beb15
010beb07 add eax 4
010beb0a cmp eax ecx
010beb0c jne 0x10beb01
010beb0e xor eax eax
010beb10 pop esi
010beb11 pop ebp
010beb12 ret 4
010beb15 mov eax edx
010beb17 pop esi
010beb18 pop ebp
010beb19 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
