# CameraPathDir (0xd6398)

- Ticket: T-338
- RVA: `0xd6398` / VA: `0xeb6398`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 31 instructions
- Body SHA256: `9d703e5aaf8ec890e05d242d5e026b3ad5ee066e4b381e1d10652ecea1bdf091`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd6398.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6398.txt`

<!-- procedure-contracts: 0xd6398 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0x11406e (FUN_00ef406e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:5, push:4, cmp:2, jne:2, call:2, movd:2, cvtdq2ps:2, mulss:2, movss:2, pop:2, ret:2, inc:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 5
- Image immediates referenced: 0x123d730, 0xeb6403, 0xeb6403, 0xe80d22, 0xeb63f5, 0x11fd0ec, 0x11fd0ec, 0xef406e

## Supported behavioral claims
This body a 31-instruction body over 111 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, cmp:2, jne:2, call:2, movd:2, cvtdq2ps:2, mulss:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0x11406e (FUN_00ef406e). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd6398; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00eb6398 push ebp
00eb6399 mov ebp esp
00eb639b cmp dword ptr [0x123d730] 0
00eb63a2 jne 0xeb6403
00eb63a4 cmp byte ptr [0x188fe1d] 0
00eb63ab jne 0xeb6403
00eb63ad mov ecx dword ptr [ebp + 8]
00eb63b0 inc dword ptr [0x188fe6c]
00eb63b6 call 0xe80d22
00eb63bb test eax eax
00eb63bd je 0xeb63f5
00eb63bf movd xmm0 dword ptr [ebp + 0xc]
00eb63c4 cvtdq2ps xmm0 xmm0
00eb63c7 push ecx
00eb63c8 push ecx
00eb63c9 mulss xmm0 dword ptr [0x11fd0ec]
00eb63d1 movss dword ptr [esp + 4] xmm0
00eb63d7 movd xmm0 dword ptr [ebp + 0x10]
00eb63dc cvtdq2ps xmm0 xmm0
00eb63df mulss xmm0 dword ptr [0x11fd0ec]
00eb63e7 movss dword ptr [esp] xmm0
00eb63ec push eax
00eb63ed call 0xef406e
00eb63f2 add esp 0xc
00eb63f5 mov al byte ptr [0xb64032e]
00eb63fa mov byte ptr [0xb64032e] 0
00eb6401 pop ebp
00eb6402 ret
00eb6403 mov al 1
00eb6405 pop ebp
00eb6406 ret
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
