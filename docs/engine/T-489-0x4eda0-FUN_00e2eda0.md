# FUN_00e2eda0 (0x4eda0)

- Ticket: T-489
- RVA: `0x4eda0` / VA: `0xe2eda0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 103 bytes, decoded 103 bytes, 34 instructions
- Body SHA256: `529b1a3e7c92811d9909bf919f81fb4fd2f7f2b7cf9f2b1bb341aa0e9e74aa70`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-489-0x4eda0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4eda0.txt`

<!-- procedure-contracts: 0x4eda0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (18 total): 0x2b1ab5 (FUN_01091a50), 0x2b1abf (FUN_01091a50), 0x2b1ac9 (FUN_01091a50), 0x2b1ad3 (FUN_01091a50), 0x2b37a3 (FUN_01093720), 0x2b37ad (FUN_01093720), 0x2b37b7 (FUN_01093720), 0x2b37c1 (FUN_01093720)
- Branch census: `{"jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:17, cmp:4, je:3, test:2, push:1, jle:1, nop:1, jne:1, lea:1, jg:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe2ee05, 0xe2edff, 0xe2edff, 0xe2edff, 0xe2edff, 0xe2edb0

## Supported behavioral claims
A 34-instruction body over 103 retained bytes with 18 observed direct callers. Mnemonic profile: mov:17, cmp:4, je:3, test:2, push:1, jle:1, nop:1, jne:1, lea:1, jg:1, pop:1, ret:1. Branch census: {"jumps_conditional": 6, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2b1ab5 (FUN_01091a50), 0x2b1abf (FUN_01091a50), 0x2b1ac9 (FUN_01091a50), 0x2b1ad3 (FUN_01091a50), 0x2b37a3 (FUN_01093720), 0x2b37ad (FUN_01093720). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4eda0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00e2eda0 push esi
00e2eda1 mov esi ecx
00e2eda3 mov edx dword ptr [esi + 0x10]
00e2eda6 test edx edx
00e2eda8 jle 0xe2ee05
00e2edaa nop word ptr [eax + eax]
00e2edb0 mov eax dword ptr [esi + 4]
00e2edb3 mov ecx edx
00e2edb5 cmp dword ptr [eax] esi
00e2edb7 jne 0xe2edff
00e2edb9 cmp dword ptr [eax + 8] 0
00e2edbd je 0xe2edff
00e2edbf cmp dword ptr [eax + 4] 0
00e2edc3 je 0xe2edff
00e2edc5 cmp eax esi
00e2edc7 je 0xe2edff
00e2edc9 lea ecx [edx - 1]
00e2edcc mov dword ptr [esi + 0x10] ecx
00e2edcf mov edx dword ptr [eax + 4]
00e2edd2 mov ecx dword ptr [eax + 8]
00e2edd5 mov dword ptr [eax] 0
00e2eddb mov dword ptr [eax + 0xc] 0
00e2ede2 mov dword ptr [edx + 8] ecx
00e2ede5 mov edx dword ptr [eax + 8]
00e2ede8 mov ecx dword ptr [eax + 4]
00e2edeb mov dword ptr [edx + 4] ecx
00e2edee mov dword ptr [eax + 8] 0
00e2edf5 mov dword ptr [eax + 4] 0
00e2edfc mov ecx dword ptr [esi + 0x10]
00e2edff mov edx ecx
00e2ee01 test ecx ecx
00e2ee03 jg 0xe2edb0
```

## Acceptance
The per-RVA result in [acceptance-t489.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t489.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-489` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
