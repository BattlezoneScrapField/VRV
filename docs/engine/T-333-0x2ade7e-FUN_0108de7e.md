# FUN_0108de7e (0x2ade7e)

- Ticket: T-333
- RVA: `0x2ade7e` / VA: `0x108de7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 331 bytes, decoded 331 bytes, 126 instructions
- Body SHA256: `b4b29a06be97a5a28afd2b37d4296c13feb8d0e9ed4047a3a1ae14add35e22e8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2ade7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ade7e.txt`

<!-- procedure-contracts: 0x2ade7e -->

## Observed static contract
- Direct callees observed: 0x2939f5 (FUN_010739f5), 0x293647 (FUN_01073647), 0x293676 (FUN_01073676), 0x293468 (FUN_01073468), 0x4aa25 (FUN_00e2aa25), 0x4aa25 (FUN_00e2aa25), 0x4aa25 (FUN_00e2aa25), 0x2934d4 (FUN_010734d4)
- Direct callers observed (1 total): 0x2af59a (FUN_0108eb68)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:32, push:17, cmp:16, call:12, lea:11, je:9, jne:5, sub:4, add:4, pop:4, and:3, jmp:3
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x108dea5, 0x108deba, 0x108deaf, 0x108deba, 0x108deba, 0x10739f5, 0x108dedf, 0x1073647

## Supported behavioral claims
This body a 126-instruction body over 331 retained bytes with 1 observed direct callers. Mnemonic profile: mov:32, push:17, cmp:16, call:12, lea:11, je:9, jne:5, sub:4. Branch census: {"calls_direct": 12, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x2939f5 (FUN_010739f5), 0x293647 (FUN_01073647), 0x293676 (FUN_01073676), 0x293468 (FUN_01073468), 0x4aa25 (FUN_00e2aa25), 0x4aa25 (FUN_00e2aa25). Direct callers (sample): 0x2af59a (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ade7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 126 instructions)
```asm
0108de7e push ebx
0108de7f push ebp
0108de80 push esi
0108de81 mov esi dword ptr [esp + 0x10]
0108de85 push edi
0108de86 mov edi dword ptr [esp + 0x18]
0108de8a mov ebp dword ptr [esi]
0108de8c mov eax ebp
0108de8e lea ecx [ebp - 1]
0108de91 and ecx 7
0108de94 sub eax ecx
0108de96 add eax 7
0108de99 mov dword ptr [esi] eax
0108de9b cmp dword ptr [edi + 0x1c] 5
0108de9f jne 0x108dea5
0108dea1 xor al al
0108dea3 jmp 0x108deba
0108dea5 cmp dword ptr [edi + 0x1c] 6
0108dea9 jne 0x108deaf
0108deab mov al 2
0108dead jmp 0x108deba
0108deaf cmp dword ptr [edi + 0x1c] 7
0108deb3 mov al 3
0108deb5 je 0x108deba
0108deb7 mov al byte ptr [edi + 0x1c]
0108deba push 1
0108debc mov byte ptr [esp + 0x18] al
0108dec0 mov ecx esi
0108dec2 push 3
0108dec4 lea eax [esp + 0x1c]
0108dec8 push eax
0108dec9 call 0x10739f5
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
