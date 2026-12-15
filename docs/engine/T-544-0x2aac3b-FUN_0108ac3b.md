# FUN_0108ac3b (0x2aac3b)

- Ticket: T-544
- RVA: `0x2aac3b` / VA: `0x108ac3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 38 instructions
- Body SHA256: `844828f3581421747e5c442e2e810e8c6bc010a7b5e4c08dcc25590cccfeecc2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-544-0x2aac3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aac3b.txt`

<!-- procedure-contracts: 0x2aac3b -->

## Observed static contract
- Direct callees observed: 0x2a3f60 (FUN_01083f60), 0x2a801f (FUN_0108801f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:13, mov:6, cmp:4, call:2, pop:2, je:1, jne:1, jae:1, cmovle:1, neg:1, sbb:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x108ac94, 0x108ac94, 0x108ac94, 0x1083f60, 0x108801f, 0x108ac97

## Supported behavioral claims
A 38-instruction body over 97 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:6, cmp:4, call:2, pop:2, je:1, jne:1, jae:1, cmovle:1, neg:1, sbb:1, and:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2a3f60 (FUN_01083f60), 0x2a801f (FUN_0108801f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aac3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
0108ac3b push ebp
0108ac3c mov ebp esp
0108ac3e cmp dword ptr [ebp + 8] 0
0108ac42 push esi
0108ac43 mov esi ecx
0108ac45 je 0x108ac94
0108ac47 cmp byte ptr [esi + 8] 0
0108ac4b jne 0x108ac94
0108ac4d mov eax dword ptr [ebp + 0x1c]
0108ac50 cmp eax dword ptr [esi + 0x428]
0108ac56 jae 0x108ac94
0108ac58 push eax
0108ac59 call 0x1083f60
0108ac5e push dword ptr [ebp + 0x28]
0108ac61 push dword ptr [ebp + 0x24]
0108ac64 push dword ptr [ebp + 0x20]
0108ac67 push ecx
0108ac68 mov ecx dword ptr [ebp + 0x10]
0108ac6b push eax
0108ac6c push dword ptr [ebp + 0x18]
0108ac6f mov eax 0xff
0108ac74 cmp dword ptr [ebp + 0x14] eax
0108ac77 cmovle eax dword ptr [ebp + 0x14]
0108ac7b neg ecx
0108ac7d sbb ecx ecx
0108ac7f and ecx eax
0108ac81 push ecx
0108ac82 push dword ptr [ebp + 0x10]
0108ac85 mov ecx esi
0108ac87 push dword ptr [ebp + 0xc]
0108ac8a push dword ptr [ebp + 8]
0108ac8d call 0x108801f
```

## Acceptance
The per-RVA result in [acceptance-t544.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t544.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-544` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
