# FUN_00fcf1a6 (0x1ef1a6)

- Ticket: T-309
- RVA: `0x1ef1a6` / VA: `0xfcf1a6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1100 bytes, decoded 1100 bytes, 327 instructions
- Body SHA256: `4be164657a07decce3db4a9f372dcc20defc6fb65517209cb8932dc70595d9e6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1ef1a6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef1a6.txt`

<!-- procedure-contracts: 0x1ef1a6 -->

## Observed static contract
- Direct callees observed: 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b7760 (FUN_01097760), 0x2b76d0 (FUN_010976d0), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0)
- Direct callers observed (1 total): 0x1ee726 (FUN_00fce6f1)
- Branch census: `{"calls_direct": 12, "calls_indirect": 14, "jumps_conditional": 29, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:73, push:57, lea:26, call:26, je:19, movss:18, test:17, xor:14, and:12, cmp:12, or:8, shr:6
- SSE/FPU mnemonics: movss
- Stack memory operands: 44
- Image immediates referenced: 0x123c034, 0xfcf1f5, 0xfcf1e4, 0x1096bc0, 0xfcf1f5, 0x1096bc0, 0xfcf212, 0xfcf5bf

## Supported behavioral claims
This body a 327-instruction body over 1100 retained bytes with 1 observed direct callers. Mnemonic profile: mov:73, push:57, lea:26, call:26, je:19, movss:18, test:17, xor:14. Branch census: {"calls_direct": 12, "calls_indirect": 14, "jumps_conditional": 29, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b7760 (FUN_01097760), 0x2b76d0 (FUN_010976d0), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0). Direct callers (sample): 0x1ee726 (FUN_00fce6f1). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x1ef1a6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 327 instructions)
```asm
00fcf1a6 push ebp
00fcf1a7 mov ebp esp
00fcf1a9 and esp 0xfffffff0
00fcf1ac sub esp 0x58
00fcf1af mov eax dword ptr [0x123c034]
00fcf1b4 xor eax esp
00fcf1b6 mov dword ptr [esp + 0x54] eax
00fcf1ba push esi
00fcf1bb mov esi dword ptr [ebp + 8]
00fcf1be push edi
00fcf1bf mov edi ecx
00fcf1c1 mov dword ptr [esp + 0x10] esi
00fcf1c5 lea edx [edi + 0xfc]
00fcf1cb test dword ptr [edx] 0x100
00fcf1d1 je 0xfcf1f5
00fcf1d3 mov ecx dword ptr [edi + 0xf4]
00fcf1d9 test ecx ecx
00fcf1db je 0xfcf1e4
00fcf1dd push 1
00fcf1df call 0x1096bc0
00fcf1e4 mov ecx dword ptr [edi + 0xf8]
00fcf1ea test ecx ecx
00fcf1ec je 0xfcf1f5
00fcf1ee push 1
00fcf1f0 call 0x1096bc0
00fcf1f5 cmp dword ptr [edi + 0xf0] 0
00fcf1fc je 0xfcf212
00fcf1fe cmp dword ptr [esi + 8] 2
00fcf202 je 0xfcf5bf
00fcf208 cmp dword ptr [esi + 8] 1
00fcf20c je 0xfcf5bf
00fcf212 cmp dword ptr [esi + 8] 3
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
