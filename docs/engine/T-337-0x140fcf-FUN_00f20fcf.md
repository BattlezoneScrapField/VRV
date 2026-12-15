# FUN_00f20fcf (0x140fcf)

- Ticket: T-337
- RVA: `0x140fcf` / VA: `0xf20fcf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 259 bytes, decoded 259 bytes, 80 instructions
- Body SHA256: `6296c2f90575b549baa72d45aace338d1ca88c9486e5a3c7d15556b62e197afe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x140fcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x140fcf.txt`

<!-- procedure-contracts: 0x140fcf -->

## Observed static contract
- Direct callees observed: 0x134818 (FUN_00f14818)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:21, push:7, movss:7, test:5, je:5, pop:5, fld:4, cmp:3, jmp:3, jne:2, xor:2, inc:2
- SSE/FPU mnemonics: comiss, cvtps2pd, divss, movsd, movss
- Stack memory operands: 19
- Image immediates referenced: 0xf20ff5, 0xf210cf, 0xf21015, 0xf210ce, 0xf210a8, 0xf14818, 0xf210a8, 0x11337dc

## Supported behavioral claims
This body a 80-instruction body over 259 retained bytes with 0 observed direct callers. Mnemonic profile: mov:21, push:7, movss:7, test:5, je:5, pop:5, fld:4, cmp:3. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x134818 (FUN_00f14818). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, cvtps2pd, divss, movsd, movss. These are static observations from the retained linear decode of 0x140fcf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00f20fcf push ebp
00f20fd0 mov ebp esp
00f20fd2 sub esp 0x18
00f20fd5 push esi
00f20fd6 mov esi ecx
00f20fd8 mov dword ptr [ebp - 0x18] esi
00f20fdb mov eax dword ptr [esi + 0x478]
00f20fe1 cmp byte ptr [eax + 0x33bd] 0
00f20fe8 jne 0xf20ff5
00f20fea fld dword ptr [esi + 0x810]
00f20ff0 jmp 0xf210cf
00f20ff5 movss xmm0 dword ptr [esi + 0x810]
00f20ffd push ebx
00f20ffe mov ebx dword ptr [esi + 0x4b8]
00f21004 movss dword ptr [ebp - 0xc] xmm0
00f21009 test ebx ebx
00f2100b jne 0xf21015
00f2100d fld dword ptr [ebp - 0xc]
00f21010 jmp 0xf210ce
00f21015 mov eax dword ptr [ebx + 0x9c]
00f2101b xor edx edx
00f2101d push edi
00f2101e mov byte ptr [ebp - 1] 1
00f21022 mov edi edx
00f21024 mov dword ptr [ebp - 8] edx
00f21027 mov esi eax
00f21029 movss dword ptr [ebp - 0xc] xmm0
00f2102e xor eax eax
00f21030 mov ecx edi
00f21032 inc eax
00f21033 shl eax cl
00f21035 test esi eax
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
