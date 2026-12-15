# FUN_00ffab1b (0x21ab1b)

- Ticket: T-321
- RVA: `0x21ab1b` / VA: `0xffab1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 120 bytes, decoded 120 bytes, 33 instructions
- Body SHA256: `f126a3e6efb9572b18cba39ff411f032daeb8c58efe8918a1222764d338ec8e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0x21ab1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21ab1b.txt`

<!-- procedure-contracts: 0x21ab1b -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (4 total): 0x192862 (FUN_00f727c4), 0x214025 (FUN_00ff4018), 0x21ba8f (FUN_00ffb9ad), 0x21c7a5 (FUN_00ffc6de)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:5, pop:5, call:2, cmp:1, je:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xffab75, 0x11bdacc, 0x11bd9e8, 0x1185e58, 0x110d6a8, 0x110d53a

## Supported behavioral claims
This body a 33-instruction body over 120 retained bytes with 4 observed direct callers. Mnemonic profile: mov:17, push:5, pop:5, call:2, cmp:1, je:1, add:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0x192862 (FUN_00f727c4), 0x214025 (FUN_00ff4018), 0x21ba8f (FUN_00ffb9ad), 0x21c7a5 (FUN_00ffc6de). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21ab1b; no runtime behavior is claimed.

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
00ffab1b push ebp
00ffab1c mov ebp esp
00ffab1e push esi
00ffab1f mov esi ecx
00ffab21 push edi
00ffab22 cmp dword ptr [esi + 0x1c] 0
00ffab26 je 0xffab75
00ffab28 push 0x11bdacc
00ffab2d mov edi 0x11bd9e8
00ffab32 mov dword ptr [0xb642060] 0x1185e58
00ffab3c push 0xb642054
00ffab41 mov dword ptr [0xb642058] edi
00ffab47 mov dword ptr [0xb64205c] 0xc0
00ffab51 mov dword ptr [0xb642064] 1
00ffab5b mov byte ptr [0xb642069] 1
00ffab62 call 0x110d6a8
00ffab67 pop ecx
00ffab68 pop ecx
00ffab69 mov edx 0xc1
00ffab6e mov ecx edi
00ffab70 call 0x110d53a
00ffab75 mov eax dword ptr [ebp + 0xc]
00ffab78 mov ecx dword ptr [ebp + 8]
00ffab7b mov dword ptr [esi + 0x24] eax
00ffab7e add eax ecx
00ffab80 pop edi
00ffab81 mov dword ptr [esi + 0x1c] ecx
00ffab84 mov dword ptr [esi + 0x28] eax
00ffab87 mov dword ptr [esi + 0x20] ecx
00ffab8a mov byte ptr [esi + 0xd] 1
00ffab8e pop esi
00ffab8f pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
