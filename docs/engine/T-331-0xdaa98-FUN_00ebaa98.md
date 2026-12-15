# FUN_00ebaa98 (0xdaa98)

- Ticket: T-331
- RVA: `0xdaa98` / VA: `0xebaa98`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 813 bytes, decoded 813 bytes, 196 instructions
- Body SHA256: `5e598200d462bb02be1c4227e6dde67bee23c69147fb8c1b112d9a4076dd357f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xdaa98.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdaa98.txt`

<!-- procedure-contracts: 0xdaa98 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x17e9e7 (FUN_00f5e9e7), 0xda93c (FUN_00eba93c), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x156c88 (FUN_00f36c88), 0xe88a1 (FUN_00ec88a1), 0xdadc5 (FUN_00ebadc5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 26, "jumps_direct": 17, "returns": 1}`
- Mnemonic profile: mov:52, call:19, jmp:17, je:14, movss:13, push:10, mulss:9, test:7, sub:7, comiss:7, subss:6, jbe:6
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 0
- Image immediates referenced: 0xebadbe, 0xf36c88, 0xebadb8, 0xf5e9e7, 0xebadb8, 0xebaafb, 0xeba93c, 0xebadbe

## Supported behavioral claims
This body a 196-instruction body over 813 retained bytes with 0 observed direct callers. Mnemonic profile: mov:52, call:19, jmp:17, je:14, movss:13, push:10, mulss:9, test:7. Branch census: {"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 26, "jumps_direct": 17, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x17e9e7 (FUN_00f5e9e7), 0xda93c (FUN_00eba93c), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xdaa98; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 196 instructions)
```asm
00ebaa98 push ebp
00ebaa99 mov ebp esp
00ebaa9b and esp 0xfffffff8
00ebaa9e push ecx
00ebaa9f push ebx
00ebaaa0 push esi
00ebaaa1 push edi
00ebaaa2 mov esi ecx
00ebaaa4 push 0x13
00ebaaa6 pop edi
00ebaaa7 cmp dword ptr [esi + 0x11c] edi
00ebaaad je 0xebadbe
00ebaab3 mov ecx dword ptr [esi + 0x124]
00ebaab9 call 0xf36c88
00ebaabe mov dword ptr [esi + 0xb4] eax
00ebaac4 test eax eax
00ebaac6 je 0xebadb8
00ebaacc mov ecx dword ptr [esi + 0x14]
00ebaacf push eax
00ebaad0 call 0xf5e9e7
00ebaad5 test al al
00ebaad7 je 0xebadb8
00ebaadd mov ecx dword ptr [esi + 0xb4]
00ebaae3 mov eax dword ptr [ecx]
00ebaae5 call dword ptr [eax + 0xd0]
00ebaaeb test al al
00ebaaed je 0xebaafb
00ebaaef mov ecx esi
00ebaaf1 call 0xeba93c
00ebaaf6 jmp 0xebadbe
00ebaafb mov ecx dword ptr [esi + 0xb4]
00ebab01 call 0xdeabb1
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
