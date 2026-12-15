# FUN_00fdda92 (0x1fda92)

- Ticket: T-338
- RVA: `0x1fda92` / VA: `0xfdda92`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 32 instructions
- Body SHA256: `b8a2f71152e3ab39b813f3903c65f932fe25fbb5189d12bcd772be3e880bf3c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fda92.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fda92.txt`

<!-- procedure-contracts: 0x1fda92 -->

## Observed static contract
- Direct callees observed: 0x1fb995 (FUN_00fdb995), 0x219b9d (FUN_00ff9b9d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:5, pop:4, call:2, lea:2, and:1, test:1, jle:1, sub:1, inc:1, cmp:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfdb995, 0xfddae8, 0xff9b9d, 0xfddacb

## Supported behavioral claims
This body a 32-instruction body over 92 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:5, pop:4, call:2, lea:2, and:1, test:1, jle:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1fb995 (FUN_00fdb995), 0x219b9d (FUN_00ff9b9d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fda92; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00fdda92 push ebp
00fdda93 mov ebp esp
00fdda95 push esi
00fdda96 push edi
00fdda97 mov edi dword ptr [ebp + 8]
00fdda9a mov esi ecx
00fdda9c push edi
00fdda9d call 0xfdb995
00fddaa2 mov edx dword ptr [edi + 0x4e4]
00fddaa8 and dword ptr [ebp + 8] 0
00fddaac mov dword ptr [esi + 0x4e4] edx
00fddab2 mov al byte ptr [edi + 0x568]
00fddab8 mov byte ptr [esi + 0x568] al
00fddabe test edx edx
00fddac0 jle 0xfddae8
00fddac2 push ebx
00fddac3 lea ebx [esi + 0x4e8]
00fddac9 sub edi esi
00fddacb mov ecx dword ptr [edi + ebx]
00fddace call 0xff9b9d
00fddad3 mov dword ptr [ebx] eax
00fddad5 lea ebx [ebx + 4]
00fddad8 mov eax dword ptr [ebp + 8]
00fddadb inc eax
00fddadc mov dword ptr [ebp + 8] eax
00fddadf cmp eax dword ptr [esi + 0x4e4]
00fddae5 jl 0xfddacb
00fddae7 pop ebx
00fddae8 pop edi
00fddae9 pop esi
00fddaea pop ebp
00fddaeb ret 4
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
