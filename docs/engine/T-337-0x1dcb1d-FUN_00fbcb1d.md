# FUN_00fbcb1d (0x1dcb1d)

- Ticket: T-337
- RVA: `0x1dcb1d` / VA: `0xfbcb1d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 33 instructions
- Body SHA256: `58b0b7fef01a3b56ae760225c0889d3af93e779d5e94ce6a3647c39c6ef9ada5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dcb1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcb1d.txt`

<!-- procedure-contracts: 0x1dcb1d -->

## Observed static contract
- Direct callees observed: 0x1e0590 (FUN_00fc0590), 0x1e0ac0 (FUN_00fc0ac0)
- Direct callers observed (1 total): 0x1d08ba (FUN_00fb08ac)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, pop:4, xor:2, add:2, call:2, test:2, and:1, imul:1, lea:1, je:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfc0590, 0xfbcb58, 0xfc0ac0, 0xfbcb6d, 0xfbcb35, 0xfbcb66

## Supported behavioral claims
This body a 33-instruction body over 84 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, mov:5, pop:4, xor:2, add:2, call:2, test:2, and:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e0590 (FUN_00fc0590), 0x1e0ac0 (FUN_00fc0ac0). Direct callers (sample): 0x1d08ba (FUN_00fb08ac). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcb1d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00fbcb1d push ebp
00fbcb1e mov ebp esp
00fbcb20 mov eax dword ptr [ebp + 8]
00fbcb23 push ebx
00fbcb24 push esi
00fbcb25 and eax 0x1ff
00fbcb2a xor esi esi
00fbcb2c push edi
00fbcb2d mov ebx ecx
00fbcb2f imul edi eax 0x1f0
00fbcb35 mov eax dword ptr [ebx + 0x1f0]
00fbcb3b lea ecx [eax + 0x10]
00fbcb3e add ecx edi
00fbcb40 call 0xfc0590
00fbcb45 test al al
00fbcb47 je 0xfbcb58
00fbcb49 push dword ptr [ebp + 0x10]
00fbcb4c push dword ptr [ebp + 0xc]
00fbcb4f call 0xfc0ac0
00fbcb54 test al al
00fbcb56 jne 0xfbcb6d
00fbcb58 inc esi
00fbcb59 add edi 0x3e010
00fbcb5f cmp esi 0x10
00fbcb62 jl 0xfbcb35
00fbcb64 xor al al
00fbcb66 pop edi
00fbcb67 pop esi
00fbcb68 pop ebx
00fbcb69 pop ebp
00fbcb6a ret 0xc
00fbcb6d mov al 1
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
