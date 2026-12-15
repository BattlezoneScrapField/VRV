# FUN_00e49fac (0x69fac)

- Ticket: T-333
- RVA: `0x69fac` / VA: `0xe49fac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 26 instructions
- Body SHA256: `1e156bf704fbb9104ab431e3f0e3b1f7f74c56c05b553a057c5cdade54cba9dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x69fac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x69fac.txt`

<!-- procedure-contracts: 0x69fac -->

## Observed static contract
- Direct callees observed: 0x6a4bf (FUN_00e4a4bf), 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x65698 (FUN_00e45698)
- Direct callers observed (1 total): 0x6a3d7 (FUN_00e4a3d1)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:9, push:6, lea:3, call:3, pop:2, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111bd8b, 0x123c034, 0x1135b70, 0xe4a4bf, 0xdeb2b8, 0xe45698

## Supported behavioral claims
This body a 26-instruction body over 80 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, lea:3, call:3, pop:2, xor:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x6a4bf (FUN_00e4a4bf), 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x65698 (FUN_00e45698). Direct callers (sample): 0x6a3d7 (FUN_00e4a3d1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x69fac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e49fac push ebp
00e49fad mov ebp esp
00e49faf push -1
00e49fb1 push 0x111bd8b
00e49fb6 mov eax dword ptr fs:[0]
00e49fbc push eax
00e49fbd push esi
00e49fbe mov eax dword ptr [0x123c034]
00e49fc3 xor eax ebp
00e49fc5 push eax
00e49fc6 lea eax [ebp - 0xc]
00e49fc9 mov dword ptr fs:[0] eax
00e49fcf mov esi ecx
00e49fd1 lea ecx [esi + 0x3c]
00e49fd4 mov dword ptr [esi] 0x1135b70
00e49fda call 0xe4a4bf
00e49fdf lea ecx [esi + 0x20]
00e49fe2 call 0xdeb2b8
00e49fe7 mov ecx esi
00e49fe9 call 0xe45698
00e49fee mov ecx dword ptr [ebp - 0xc]
00e49ff1 mov dword ptr fs:[0] ecx
00e49ff8 pop ecx
00e49ff9 pop esi
00e49ffa leave
00e49ffb ret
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
