# FUN_00fdc6e0 (0x1fc6e0)

- Ticket: T-333
- RVA: `0x1fc6e0` / VA: `0xfdc6e0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `24b434cccbe21e38d131a575a27d49fe98f8d717c2f33974469a7d9ddfb74fc8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1fc6e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fc6e0.txt`

<!-- procedure-contracts: 0x1fc6e0 -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b8884, 0x11a40c0, 0xfe43c8

## Supported behavioral claims
This body a 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fc6e0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fdc6e0 push ebp
00fdc6e1 mov ebp esp
00fdc6e3 push esi
00fdc6e4 mov esi dword ptr [ebp + 8]
00fdc6e7 push edi
00fdc6e8 mov edi ecx
00fdc6ea mov ecx esi
00fdc6ec push 0x11b8884
00fdc6f1 mov edx dword ptr [esi]
00fdc6f3 push 4
00fdc6f5 lea eax [edi + 0x498]
00fdc6fb push eax
00fdc6fc call dword ptr [edx + 0x30]
00fdc6ff mov edx dword ptr [esi]
00fdc701 lea eax [edi + 0x4b0]
00fdc707 push 0x11a40c0
00fdc70c push 1
00fdc70e push eax
00fdc70f mov ecx esi
00fdc711 call dword ptr [edx + 0x4c]
00fdc714 push esi
00fdc715 mov ecx edi
00fdc717 call 0xfe43c8
00fdc71c pop edi
00fdc71d pop esi
00fdc71e pop ebp
00fdc71f ret 4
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
