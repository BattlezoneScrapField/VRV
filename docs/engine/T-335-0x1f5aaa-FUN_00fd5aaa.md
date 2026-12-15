# FUN_00fd5aaa (0x1f5aaa)

- Ticket: T-335
- RVA: `0x1f5aaa` / VA: `0xfd5aaa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 192 bytes, decoded 192 bytes, 43 instructions
- Body SHA256: `53b82ea841509ec7828996535de82278e55119c5c2a2b635e504d146c508ca3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1f5aaa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f5aaa.txt`

<!-- procedure-contracts: 0x1f5aaa -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1f5c08 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x11253d6, 0xe539f5, 0xfe3e5e, 0x11b736c, 0xfd5b34, 0x11b7314, 0x1185e58, 0x11b70f0

## Supported behavioral claims
This body a 43-instruction body over 192 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f5c08 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f5aaa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00fd5aaa push 4
00fd5aac mov eax 0x11253d6
00fd5ab1 call 0xe539f5
00fd5ab6 mov esi ecx
00fd5ab8 mov dword ptr [ebp - 0x10] esi
00fd5abb mov edi dword ptr [ebp + 8]
00fd5abe push edi
00fd5abf call 0xfe3e5e
00fd5ac4 and dword ptr [ebp - 4] 0
00fd5ac8 mov ecx 0x4f0
00fd5acd mov eax dword ptr [0x12a23b0]
00fd5ad2 mov dword ptr [esi] 0x11b736c
00fd5ad8 cmp eax ecx
00fd5ada jae 0xfd5b34
00fd5adc push eax
00fd5add mov ebx 0x11b7314
00fd5ae2 mov dword ptr [0xb642060] 0x1185e58
00fd5aec mov dword ptr [0xb642058] ebx
00fd5af2 mov dword ptr [0xb64205c] 0x1d
00fd5afc mov dword ptr [0xb642064] 1
00fd5b06 mov byte ptr [0xb642069] 1
00fd5b0d mov eax dword ptr [esi + 0x4a0]
00fd5b13 push ecx
00fd5b14 add eax 0x28
00fd5b17 push eax
00fd5b18 push 0x11b70f0
00fd5b1d push 0xb642054
00fd5b22 call 0x110d6a8
00fd5b27 add esp 0x14
00fd5b2a mov ecx ebx
00fd5b2c push 0x1e
00fd5b2e pop edx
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
