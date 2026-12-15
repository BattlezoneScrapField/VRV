# FUN_0108baf7 (0x2abaf7)

- Ticket: T-287
- RVA: `0x2abaf7` / VA: `0x108baf7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 37 instructions
- Body SHA256: `17e69e6aac70c1f5dbe9b40d502fd377af1c1ad1bed6338cd1aaca2b54287a7c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-287-0x2abaf7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abaf7.txt`

<!-- procedure-contracts: 0x2abaf7 -->

## Observed static contract
- Direct callees observed: 0x48465 (FUN_00e28465), 0x292501 (FUN_01072501), 0x292597 (FUN_01072597)
- Direct callers observed (4 total): 0x2a38dc (unnamed), 0x2a3afc (unnamed), 0x2a3ca6 (unnamed), 0x2a3e36 (unnamed)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:7, call:5, lea:3, pop:3, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1133140, 0x11cb9e0, 0xe28465, 0x1133144, 0x1072501, 0x1072597, 0x12575e0, 0x12575e4

## Supported behavioral claims
This body a 37-instruction body over 124 retained bytes with 4 observed direct callers. Mnemonic profile: mov:17, push:7, call:5, lea:3, pop:3, shl:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x48465 (FUN_00e28465), 0x292501 (FUN_01072501), 0x292597 (FUN_01072597). Direct callers (sample): 0x2a38dc (unnamed), 0x2a3afc (unnamed), 0x2a3ca6 (unnamed), 0x2a3e36 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abaf7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
0108baf7 push ebx
0108baf8 push esi
0108baf9 mov esi ecx
0108bafb push edi
0108bafc lea edi [esi + 0x570]
0108bb02 push edi
0108bb03 call dword ptr [0x1133140]
0108bb09 push dword ptr [esp + 0x1c]
0108bb0d lea ecx [esi + 0x588]
0108bb13 push 0x11cb9e0
0108bb18 call 0xe28465
0108bb1d push edi
0108bb1e mov ebx eax
0108bb20 call dword ptr [0x1133144]
0108bb26 mov ecx ebx
0108bb28 call 0x1072501
0108bb2d lea ecx [ebx + 0x18]
0108bb30 call 0x1072597
0108bb35 mov eax dword ptr [esp + 0x10]
0108bb39 mov ecx dword ptr [esp + 0x14]
0108bb3d mov dword ptr [ebx + 0x28] eax
0108bb40 mov dword ptr [ebx + 0x30] ecx
0108bb43 shl eax 3
0108bb46 mov dword ptr [ebx + 0x2c] eax
0108bb49 mov byte ptr [ebx + 0x34] 1
0108bb4d mov eax dword ptr [0x12575e0]
0108bb52 mov dword ptr [ebx + 0x18] eax
0108bb55 mov eax dword ptr [0x12575e4]
0108bb5a mov dword ptr [ebx + 0x1c] eax
0108bb5d mov ax word ptr [0x12575e8]
0108bb63 pop edi
0108bb64 mov word ptr [ebx + 0x20] ax
```

## Acceptance
The per-RVA result in [acceptance-t287.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t287.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-287` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
