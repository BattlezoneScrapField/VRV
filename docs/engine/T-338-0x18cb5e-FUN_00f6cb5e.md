# FUN_00f6cb5e (0x18cb5e)

- Ticket: T-338
- RVA: `0x18cb5e` / VA: `0xf6cb5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 723 bytes, decoded 723 bytes, 173 instructions
- Body SHA256: `f80b59895ead41093a1c224bf6e0b6bc58615b98048ed136925bf2bfdf3923f2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x18cb5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18cb5e.txt`

<!-- procedure-contracts: 0x18cb5e -->

## Observed static contract
- Direct callees observed: 0x2248ef (FUN_010048ef), 0x2248ef (FUN_010048ef), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:38, movss:30, cmp:13, call:7, jmp:6, inc:6, xorps:6, push:5, jle:5, movaps:5, pop:5, je:4
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss
- Stack memory operands: 31
- Image immediates referenced: 0xf6cce9, 0xf6ce29, 0xf6cc8e, 0xf6cc7e, 0xf6cc5e, 0x11fd85c, 0x11fd824, 0xf6cbf6

## Supported behavioral claims
This body a 173-instruction body over 723 retained bytes with 0 observed direct callers. Mnemonic profile: mov:38, movss:30, cmp:13, call:7, jmp:6, inc:6, xorps:6, push:5. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x2248ef (FUN_010048ef), 0x2248ef (FUN_010048ef), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x18cb5e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 173 instructions)
```asm
00f6cb5e push ebp
00f6cb5f mov ebp esp
00f6cb61 and esp 0xfffffff8
00f6cb64 sub esp 0x18
00f6cb67 mov eax dword ptr [ebp + 8]
00f6cb6a push esi
00f6cb6b mov esi ecx
00f6cb6d push edi
00f6cb6e movss xmm0 dword ptr [eax]
00f6cb72 movss dword ptr [esp + 0x10] xmm0
00f6cb78 mov eax dword ptr [esi + 0x478]
00f6cb7e cmp byte ptr [eax + 0x33ab] 0
00f6cb85 je 0xf6cce9
00f6cb8b cmp dword ptr [esi + 0x590] 2
00f6cb92 jne 0xf6ce29
00f6cb98 mov ecx dword ptr [esi + 0x524]
00f6cb9e xor eax eax
00f6cba0 mov dword ptr [esp + 0x18] eax
00f6cba4 cmp dword ptr [esi + 0x920] eax
00f6cbaa je 0xf6cc8e
00f6cbb0 mov edx eax
00f6cbb2 mov dword ptr [esp + 0x18] edx
00f6cbb6 test ecx ecx
00f6cbb8 jle 0xf6cc7e
00f6cbbe lea eax [esi + 0x94c]
00f6cbc4 xor edi edi
00f6cbc6 mov dword ptr [esp + 0xc] eax
00f6cbca mov ecx dword ptr [eax]
00f6cbcc test ecx ecx
00f6cbce je 0xf6cc5e
00f6cbd4 movss xmm0 dword ptr [ecx + 0x80]
00f6cbdc mulss xmm0 dword ptr [0x11fd85c]
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
