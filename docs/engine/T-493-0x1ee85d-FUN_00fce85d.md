# FUN_00fce85d (0x1ee85d)

- Ticket: T-493
- RVA: `0x1ee85d` / VA: `0xfce85d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 283 bytes, decoded 283 bytes, 87 instructions
- Body SHA256: `6ba65403851f4732c0ffa534a6de4f227aca58fbf05062fe65cc5c5f57927201`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-493-0x1ee85d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee85d.txt`

<!-- procedure-contracts: 0x1ee85d -->

## Observed static contract
- Direct callees observed: 0x1ee85d (FUN_00fce85d), 0x1ee85d (FUN_00fce85d)
- Direct callers observed (8 total): 0x1ee03d (FUN_00fcdf7f), 0x1ee17f (FUN_00fce0b3), 0x1ee8d5 (FUN_00fce85d), 0x1ee953 (FUN_00fce85d), 0x1ef95f (FUN_00fcf93e), 0x1ef9da (FUN_00fcf9b8), 0x1f00bf (FUN_00fd005c), 0x1f01f5 (FUN_00fd013f)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:37, push:10, cmp:6, jae:6, inc:5, test:4, je:4, call:4, pop:4, lea:3, and:2, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfce8db, 0xfce8c4, 0xfce8c4, 0xfce8c4, 0xfce85d, 0xfce8ef, 0xfce95d, 0xfce946

## Supported behavioral claims
A 87-instruction body over 283 retained bytes with 8 observed direct callers. Mnemonic profile: mov:37, push:10, cmp:6, jae:6, inc:5, test:4, je:4, call:4, pop:4, lea:3, and:2, xor:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0x1ee85d (FUN_00fce85d), 0x1ee85d (FUN_00fce85d). Direct callers (sample): 0x1ee03d (FUN_00fcdf7f), 0x1ee17f (FUN_00fce0b3), 0x1ee8d5 (FUN_00fce85d), 0x1ee953 (FUN_00fce85d), 0x1ef95f (FUN_00fcf93e), 0x1ef9da (FUN_00fcf9b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ee85d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 87 instructions)
```asm
00fce85d push ebp
00fce85e mov ebp esp
00fce860 push ebx
00fce861 mov ebx ecx
00fce863 push esi
00fce864 mov esi dword ptr [ebp + 0xc]
00fce867 push edi
00fce868 mov ecx dword ptr [ebx + 0xf4]
00fce86e xor edi edi
00fce870 mov eax edi
00fce872 test ecx ecx
00fce874 je 0xfce8db
00fce876 mov eax dword ptr [ecx]
00fce878 call dword ptr [eax + 0x5c]
00fce87b test al al
00fce87d je 0xfce8c4
00fce87f mov ecx dword ptr [esi]
00fce881 mov edx dword ptr [ebx + 0xf4]
00fce887 cmp ecx 0x4000
00fce88d jae 0xfce8c4
00fce88f mov eax dword ptr [edx + 0x2e0]
00fce895 and eax 0xfffff
00fce89a mov dword ptr [ecx*4 + 0xb674bf8] eax
00fce8a1 inc ecx
00fce8a2 mov dword ptr [esi] ecx
00fce8a4 cmp ecx 0x4000
00fce8aa jae 0xfce8c4
00fce8ac mov eax dword ptr [edx + 0x3cc]
00fce8b2 mov eax dword ptr [eax + 0xac]
00fce8b8 mov dword ptr [ecx*4 + 0xb674bf8] eax
00fce8bf lea eax [ecx + 1]
00fce8c2 mov dword ptr [esi] eax
```

## Acceptance
The per-RVA result in [acceptance-t493.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t493.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-493` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
