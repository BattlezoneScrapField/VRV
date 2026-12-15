# FUN_00ed60de (0xf60de)

- Ticket: T-337
- RVA: `0xf60de` / VA: `0xed60de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 35 instructions
- Body SHA256: `2ac66b5f333bf497145db3df936b2e01778d655e69b094240b9a035b33f662b2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xf60de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf60de.txt`

<!-- procedure-contracts: 0xf60de -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xf437e (FUN_00ed437e), 0xf62ab (FUN_00ed62ab), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xf5241 (FUN_00ed4f84)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:6, call:4, xor:1, lea:1, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x111f861, 0xe539f5, 0xed437e, 0x1192078, 0xed613e, 0xed62ab, 0xe539be

## Supported behavioral claims
This body a 35-instruction body over 106 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:6, call:4, xor:1, lea:1, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xf437e (FUN_00ed437e), 0xf62ab (FUN_00ed62ab), 0x739be (__EH_epilog3). Direct callers (sample): 0xf5241 (FUN_00ed4f84). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf60de; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00ed60de push 0xc
00ed60e0 mov eax 0x111f861
00ed60e5 call 0xe539f5
00ed60ea mov esi ecx
00ed60ec mov dword ptr [ebp - 0x10] esi
00ed60ef xor edi edi
00ed60f1 mov dword ptr [ebp - 0x14] esi
00ed60f4 push edi
00ed60f5 push 1
00ed60f7 push dword ptr [ebp + 0xc]
00ed60fa lea eax [ebp + 8]
00ed60fd push eax
00ed60fe call 0xed437e
00ed6103 mov eax dword ptr [ebp + 0x14]
00ed6106 mov dword ptr [ebp - 4] edi
00ed6109 mov ecx dword ptr [esi + 4]
00ed610c mov dword ptr [esi + 0x1c] eax
00ed610f mov eax dword ptr [ebp + 0x10]
00ed6112 mov dword ptr [esi] 0x1192078
00ed6118 mov dword ptr [esi + 0x14] edi
00ed611b mov dword ptr [esi + 0x18] edi
00ed611e mov dword ptr [esi + 0x20] edi
00ed6121 mov dword ptr [esi + 0x24] edi
00ed6124 mov dword ptr [esi + 0x30] edi
00ed6127 mov dword ptr [esi + 0x34] edi
00ed612a mov dword ptr [esi + 0x2c] eax
00ed612d mov byte ptr [esi + 0x28] 1
00ed6131 cmp dword ptr [ecx] edi
00ed6133 je 0xed613e
00ed6135 push dword ptr [ecx]
00ed6137 mov ecx esi
00ed6139 call 0xed62ab
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
