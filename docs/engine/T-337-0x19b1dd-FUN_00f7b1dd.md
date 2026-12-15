# FUN_00f7b1dd (0x19b1dd)

- Ticket: T-337
- RVA: `0x19b1dd` / VA: `0xf7b1dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 759 bytes, decoded 759 bytes, 205 instructions
- Body SHA256: `c8024543604e28a2841784b3bb81070a031cd6d068b9df298400f63db792d24e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x19b1dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19b1dd.txt`

<!-- procedure-contracts: 0x19b1dd -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:40, push:24, movss:17, movd:11, cvtdq2ps:11, addss:10, add:10, cdq:7, call:7, pop:6, mulss:6, lea:6
- SSE/FPU mnemonics: addss, cvtdq2ps, cvttss2si, movsd, movss, mulss
- Stack memory operands: 36
- Image immediates referenced: 0xf7b235, 0xf7b235, 0xf7b235, 0xf7b235, 0xf7b25b, 0xf7b263, 0x124a48c, 0x124a49c

## Supported behavioral claims
This body a 205-instruction body over 759 retained bytes with 0 observed direct callers. Mnemonic profile: mov:40, push:24, movss:17, movd:11, cvtdq2ps:11, addss:10, add:10, cdq:7. Branch census: {"calls_direct": 7, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f), 0x28182f (FUN_0106182f). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtdq2ps, cvttss2si, movsd, movss, mulss. These are static observations from the retained linear decode of 0x19b1dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 205 instructions)
```asm
00f7b1dd push ebp
00f7b1de mov ebp esp
00f7b1e0 and esp 0xfffffff8
00f7b1e3 sub esp 0x1c
00f7b1e6 mov ecx dword ptr [0x126ed64]
00f7b1ec xor eax eax
00f7b1ee mov dword ptr [esp + 4] eax
00f7b1f2 mov dword ptr [esp + 8] eax
00f7b1f6 mov dword ptr [esp + 0x10] eax
00f7b1fa mov dword ptr [esp + 0x14] eax
00f7b1fe push ebx
00f7b1ff push esi
00f7b200 push edi
00f7b201 test ecx ecx
00f7b203 jle 0xf7b235
00f7b205 mov eax ecx
00f7b207 push 0xa
00f7b209 cdq
00f7b20a pop edi
00f7b20b idiv edi
00f7b20d mov dword ptr [esp + 0x20] edx
00f7b211 test eax eax
00f7b213 jle 0xf7b235
00f7b215 push 6
00f7b217 cdq
00f7b218 pop esi
00f7b219 idiv esi
00f7b21b mov dword ptr [esp + 0x1c] edx
00f7b21f test eax eax
00f7b221 jle 0xf7b235
00f7b223 cdq
00f7b224 idiv edi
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
