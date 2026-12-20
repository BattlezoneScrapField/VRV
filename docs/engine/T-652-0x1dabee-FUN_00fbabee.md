# FUN_00fbabee (0x1dabee)

- Ticket: T-652
- RVA: `0x1dabee` / VA: `0xfbabee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 25 instructions
- Body SHA256: `4dfabbfc2fe7d961fc189722ac2a905eced6b8c70d4ff361290db28630849ed5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-652-0x1dabee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dabee.txt`

<!-- procedure-contracts: 0x1dabee -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1dc1c4 (FUN_00fbbfa1)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:3, imul:3, pop:3, cmp:1, jge:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfbac40

## Supported behavioral claims
A 25-instruction body over 87 retained bytes with 1 observed direct caller. Mnemonic profile: mov:12, push:3, imul:3, pop:3, cmp:1, jge:1, inc:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1dc1c4 (FUN_00fbbfa1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dabee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fbabee push ebp
00fbabef mov ebp esp
00fbabf1 push edi
00fbabf2 mov edi ecx
00fbabf4 mov eax dword ptr [edi + 0x1fc]
00fbabfa cmp eax 0x400
00fbabff jge 0xfbac40
00fbac01 mov edx dword ptr [edi + 0x1f8]
00fbac07 push esi
00fbac08 imul esi eax 0xc
00fbac0b mov eax dword ptr [ebp + 8]
00fbac0e mov dword ptr [esi + edx] eax
00fbac11 imul edx dword ptr [edi + 0x1fc] 0xc
00fbac18 mov ecx dword ptr [edi + 0x1f8]
00fbac1e mov eax dword ptr [ebp + 0xc]
00fbac21 pop esi
00fbac22 mov dword ptr [edx + ecx + 4] eax
00fbac26 imul edx dword ptr [edi + 0x1fc] 0xc
00fbac2d mov ecx dword ptr [edi + 0x1f8]
00fbac33 mov eax dword ptr [ebp + 0x10]
00fbac36 mov dword ptr [edx + ecx + 8] eax
00fbac3a inc dword ptr [edi + 0x1fc]
00fbac40 pop edi
00fbac41 pop ebp
00fbac42 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t652.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t652.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-652` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
