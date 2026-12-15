# FUN_00fcefe3 (0x1eefe3)

- Ticket: T-335
- RVA: `0x1eefe3` / VA: `0xfcefe3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 451 bytes, decoded 451 bytes, 149 instructions
- Body SHA256: `c3cdf615c84801bc72392852d566ca415d50135db53df3f6c961da9fdf5489dc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eefe3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eefe3.txt`

<!-- procedure-contracts: 0x1eefe3 -->

## Observed static contract
- Direct callees observed: 0x155ef (FUN_00df55ef)
- Direct callers observed (1 total): 0x1ee9ed (FUN_00fce978)
- Branch census: `{"calls_direct": 1, "calls_indirect": 13, "jumps_conditional": 12, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:49, push:39, call:14, je:9, lea:9, test:7, cmp:5, and:3, pop:3, jne:2, sub:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0xfcf014, 0xfcf17e, 0xfcf17e, 0xfcf0a8, 0x11b6734, 0x11b673c, 0x11b6744, 0x11b6750

## Supported behavioral claims
This body a 149-instruction body over 451 retained bytes with 1 observed direct callers. Mnemonic profile: mov:49, push:39, call:14, je:9, lea:9, test:7, cmp:5, and:3. Branch census: {"calls_direct": 1, "calls_indirect": 13, "jumps_conditional": 12, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x155ef (FUN_00df55ef). Direct callers (sample): 0x1ee9ed (FUN_00fce978). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eefe3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 149 instructions)
```asm
00fcefe3 push ebp
00fcefe4 mov ebp esp
00fcefe6 and esp 0xfffffff8
00fcefe9 sub esp 0x18
00fcefec push esi
00fcefed mov esi dword ptr [ebp + 8]
00fceff0 push edi
00fceff1 mov edi ecx
00fceff3 mov dword ptr [esp + 0xc] edi
00fceff7 cmp dword ptr [edi + 0xf0] 0
00fceffe je 0xfcf014
00fcf000 cmp dword ptr [esi + 8] 2
00fcf004 je 0xfcf17e
00fcf00a cmp dword ptr [esi + 8] 1
00fcf00e je 0xfcf17e
00fcf014 cmp dword ptr [esi + 8] 3
00fcf018 lea edx [edi + 0x13c]
00fcf01e lea ecx [edi + 0x130]
00fcf024 mov dword ptr [esp + 0x14] edx
00fcf028 mov dword ptr [esp + 0x10] ecx
00fcf02c jne 0xfcf0a8
00fcf02e mov eax dword ptr [esi]
00fcf030 push 0x11b6734
00fcf035 push 0xc
00fcf037 push ecx
00fcf038 mov ecx esi
00fcf03a call dword ptr [eax + 0x24]
00fcf03d mov eax dword ptr [esi]
00fcf03f lea ecx [edi + 0x13c]
00fcf045 push 0x11b673c
00fcf04a push 0xc
00fcf04c push ecx
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
