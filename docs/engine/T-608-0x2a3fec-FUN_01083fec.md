# FUN_01083fec (0x2a3fec)

- Ticket: T-608
- RVA: `0x2a3fec` / VA: `0x1083fec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 173 bytes, decoded 173 bytes, 68 instructions
- Body SHA256: `faaa5413c372a58e8f89ddcd1f0c223cab65a6e2237070e723afb3dc6d0049b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2a3fec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a3fec.txt`

<!-- procedure-contracts: 0x2a3fec -->

## Observed static contract
- Direct callees observed: 0x2a4099 (FUN_01084099), 0x2a7d6e (FUN_01087d6e), 0x2af8f5 (FUN_0108f8f5)
- Direct callers observed (2 total): 0x2a2d4e (unnamed), 0x2a2d8c (unnamed)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:23, mov:16, pop:6, lea:5, sub:3, call:3, rep movsd:2, add:2, test:2, jne:2, and:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 21
- Image immediates referenced: 0x1084099, 0x1084092, 0x1087d6e, 0x1084092, 0x1084092, 0x108f8f5

## Supported behavioral claims
A 68-instruction body over 173 retained bytes with 2 observed direct callers. Mnemonic profile: push:23, mov:16, pop:6, lea:5, sub:3, call:3, rep movsd:2, add:2, test:2, jne:2, and:1, je:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2a4099 (FUN_01084099), 0x2a7d6e (FUN_01087d6e), 0x2af8f5 (FUN_0108f8f5). Direct callers (sample): 0x2a2d4e (unnamed), 0x2a2d8c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a3fec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
01083fec push ebp
01083fed mov ebp esp
01083fef and esp 0xfffffff8
01083ff2 sub esp 0x14
01083ff5 push ebx
01083ff6 mov ebx dword ptr [ebp + 0x1c]
01083ff9 mov eax edx
01083ffb mov edx dword ptr [ebp + 0x2c]
01083ffe push esi
01083fff push edi
01084000 push dword ptr [ebp + 0x28]
01084003 mov dword ptr [esp + 0x18] edx
01084007 lea esi [ebp + 8]
0108400a push dword ptr [ebp + 0x24]
0108400d mov dword ptr [esp + 0x18] ecx
01084011 lea edx [esp + 0x17]
01084015 mov ecx dword ptr [ebp + 0x20]
01084018 push edx
01084019 push ecx
0108401a push ebx
0108401b sub esp 0x14
0108401e mov dword ptr [esp + 0x40] ecx
01084022 mov edx eax
01084024 mov dword ptr [esp + 0x44] eax
01084028 push 5
0108402a pop ecx
0108402b mov edi esp
0108402d rep movsd dword ptr es:[edi] dword ptr [esi]
0108402f mov ecx dword ptr [esp + 0x38]
01084033 call 0x1084099
01084038 add esp 0x28
0108403b test al al
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
