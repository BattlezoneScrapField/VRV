# FUN_00ed66ed (0xf66ed)

- Ticket: T-337
- RVA: `0xf66ed` / VA: `0xed66ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 40 instructions
- Body SHA256: `b8eac85c3fe6455ee03c68ff232ae737f7b8244e43525018147ddb43fe6c8047`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xf66ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf66ed.txt`

<!-- procedure-contracts: 0xf66ed -->

## Observed static contract
- Direct callees observed: 0xf6651 (FUN_00ed6651), 0x2c7680 (FUN_010a7680)
- Direct callers observed (1 total): 0xf6982 (FUN_00ed6876)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:7, cmp:5, je:4, lea:3, pop:3, call:2, jae:1, jmp:1, jb:1, add:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed671a, 0xed6709, 0xed6756, 0xed671a, 0xed671a, 0xed6651, 0x10a7680, 0xed6754

## Supported behavioral claims
This body a 40-instruction body over 110 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:7, cmp:5, je:4, lea:3, pop:3, call:2, jae:1. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xf6651 (FUN_00ed6651), 0x2c7680 (FUN_010a7680). Direct callers (sample): 0xf6982 (FUN_00ed6876). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf66ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00ed66ed push esi
00ed66ee mov esi ecx
00ed66f0 push edi
00ed66f1 mov eax dword ptr [esi + 0x28]
00ed66f4 lea edi [esi + 0x1c]
00ed66f7 cmp dword ptr [edi] 0
00ed66fa lea ecx [eax + 2]
00ed66fd je 0xed671a
00ed66ff cmp ecx dword ptr [esi + 0x24]
00ed6702 jae 0xed6709
00ed6704 mov dword ptr [esi + 0x28] ecx
00ed6707 jmp 0xed6756
00ed6709 cmp dword ptr [edi] 0
00ed670c je 0xed671a
00ed670e cmp ecx dword ptr [esi + 0x24]
00ed6711 jb 0xed671a
00ed6713 mov ecx esi
00ed6715 call 0xed6651
00ed671a push 0
00ed671c push edi
00ed671d lea eax [esi + 0x30]
00ed6720 mov ecx 0x200
00ed6725 push eax
00ed6726 push 7
00ed6728 push 0x1c
00ed672a pop edx
00ed672b call 0x10a7680
00ed6730 add esp 0x10
00ed6733 mov dword ptr [esi + 0x20] eax
00ed6736 cmp dword ptr [edi] 0
00ed6739 je 0xed6754
00ed673b test eax eax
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
