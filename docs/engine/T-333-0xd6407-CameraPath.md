# CameraPath (0xd6407)

- Ticket: T-333
- RVA: `0xd6407` / VA: `0xeb6407`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 223 bytes, decoded 223 bytes, 55 instructions
- Body SHA256: `875517e3d4e6c269c2691124091329bb360238cf82b5cb1fc885655a2d9ec430`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd6407.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6407.txt`

<!-- procedure-contracts: 0xd6407 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0xb37d (FUN_00deb37d), 0x113e6b (FUN_00ef3e6b), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:10, je:4, call:4, cmp:3, test:3, pop:3, jne:2, movd:2, cvtdq2ps:2, mulss:2, movss:2
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x123d730, 0xeb64e0, 0xeb64e0, 0xeb64e0, 0xeb64e0, 0xe80d22, 0xeb649e, 0xdeb37d

## Supported behavioral claims
This body a 55-instruction body over 223 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, push:10, je:4, call:4, cmp:3, test:3, pop:3, jne:2. Branch census: {"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0xb37d (FUN_00deb37d), 0x113e6b (FUN_00ef3e6b), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd6407; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00eb6407 push ebp
00eb6408 mov ebp esp
00eb640a cmp dword ptr [0x123d730] 0
00eb6411 push esi
00eb6412 push edi
00eb6413 jne 0xeb64e0
00eb6419 cmp byte ptr [0x188fe1d] 0
00eb6420 jne 0xeb64e0
00eb6426 mov esi dword ptr [ebp + 8]
00eb6429 test esi esi
00eb642b je 0xeb64e0
00eb6431 cmp byte ptr [esi] 0
00eb6434 je 0xeb64e0
00eb643a inc dword ptr [0x188fe6c]
00eb6440 mov ecx esi
00eb6442 call 0xe80d22
00eb6447 mov edi eax
00eb6449 test edi edi
00eb644b je 0xeb649e
00eb644d mov ecx dword ptr [ebp + 0x14]
00eb6450 call 0xdeb37d
00eb6455 test eax eax
00eb6457 je 0xeb6490
00eb6459 movd xmm0 dword ptr [ebp + 0xc]
00eb645e cvtdq2ps xmm0 xmm0
00eb6461 push eax
00eb6462 push ecx
00eb6463 push ecx
00eb6464 mulss xmm0 dword ptr [0x11fd0ec]
00eb646c movss dword ptr [esp + 4] xmm0
00eb6472 movd xmm0 dword ptr [ebp + 0x10]
00eb6477 cvtdq2ps xmm0 xmm0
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
