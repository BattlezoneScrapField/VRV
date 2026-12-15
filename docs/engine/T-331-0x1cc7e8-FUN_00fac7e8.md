# FUN_00fac7e8 (0x1cc7e8)

- Ticket: T-331
- RVA: `0x1cc7e8` / VA: `0xfac7e8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 46 instructions
- Body SHA256: `f2b0325109a7f1ba0a1fa837db1ed17c0e2d1549140140f86ec47cf851261686`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cc7e8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cc7e8.txt`

<!-- procedure-contracts: 0x1cc7e8 -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78)
- Direct callers observed (2 total): 0x1c8507 (FUN_00fa835c), 0x1cc2f5 (FUN_00fac29f)
- Branch census: `{"calls_direct": 2, "calls_indirect": 4, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:10, call:6, je:4, test:4, pop:3, jmp:2, cmp:1, shr:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11afc90, 0x1106e78, 0x11afcac, 0x1106e78, 0xfac82d, 0xfac862, 0xfac854, 0xfac84c

## Supported behavioral claims
This body a 46-instruction body over 126 retained bytes with 2 observed direct callers. Mnemonic profile: mov:13, push:10, call:6, je:4, test:4, pop:3, jmp:2, cmp:1. Branch census: {"calls_direct": 2, "calls_indirect": 4, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78). Direct callers (sample): 0x1c8507 (FUN_00fa835c), 0x1cc2f5 (FUN_00fac29f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cc7e8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00fac7e8 push ebx
00fac7e9 push esi
00fac7ea push edi
00fac7eb push 0
00fac7ed push 0x11afc90
00fac7f2 call 0x1106e78
00fac7f7 push 0
00fac7f9 push 0x11afcac
00fac7fe mov edi eax
00fac800 call 0x1106e78
00fac805 cmp byte ptr [0x129aa0d] 0
00fac80c mov esi eax
00fac80e mov ebx dword ptr [0x129b31c]
00fac814 je 0xfac82d
00fac816 mov ecx dword ptr [0x129a91c]
00fac81c push 1
00fac81e mov eax dword ptr [ecx]
00fac820 call dword ptr [eax + 0x34]
00fac823 test edi edi
00fac825 je 0xfac862
00fac827 mov eax dword ptr [edi]
00fac829 mov ecx edi
00fac82b jmp 0xfac854
00fac82d mov eax dword ptr [0x129a8e8]
00fac832 mov eax dword ptr [eax + 0x118]
00fac838 shr eax 4
00fac83b test al 1
00fac83d jne 0xfac84c
00fac83f mov ecx dword ptr [0x129a8f4]
00fac845 push 1
00fac847 mov eax dword ptr [ecx]
00fac849 call dword ptr [eax + 0x34]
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
