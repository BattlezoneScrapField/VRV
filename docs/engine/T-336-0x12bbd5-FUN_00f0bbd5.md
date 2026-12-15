# FUN_00f0bbd5 (0x12bbd5)

- Ticket: T-336
- RVA: `0x12bbd5` / VA: `0xf0bbd5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 102 bytes, decoded 102 bytes, 46 instructions
- Body SHA256: `8e0bbfe975f243c0720efa67aa87775bed251fead40b9078c0f18752ce8105aa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x12bbd5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12bbd5.txt`

<!-- procedure-contracts: 0x12bbd5 -->

## Observed static contract
- Direct callees observed: 0x12c29a (FUN_00f0c29a), 0x32dd5e (FUN_0110dd5e), 0x1740c9 (FUN_00f540c9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:12, mov:11, call:4, pop:4, cmp:3, je:2, xor:2, inc:2, jl:2, test:1, lea:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xf0bc18, 0xf0c29a, 0xf0bc07, 0xf0bbee, 0xf0bbec, 0x110dd5e, 0xf540c9

## Supported behavioral claims
This body a 46-instruction body over 102 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:11, call:4, pop:4, cmp:3, je:2, xor:2, inc:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x12c29a (FUN_00f0c29a), 0x32dd5e (FUN_0110dd5e), 0x1740c9 (FUN_00f540c9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12bbd5; no runtime behavior is claimed.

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
00f0bbd5 push ebp
00f0bbd6 mov ebp esp
00f0bbd8 push ecx
00f0bbd9 cmp byte ptr [ebp + 0xc] 0
00f0bbdd mov eax ecx
00f0bbdf push ebx
00f0bbe0 mov ebx dword ptr [ebp + 8]
00f0bbe3 mov dword ptr [ebp - 4] eax
00f0bbe6 je 0xf0bc18
00f0bbe8 push esi
00f0bbe9 push edi
00f0bbea xor esi esi
00f0bbec xor edi edi
00f0bbee push edi
00f0bbef push esi
00f0bbf0 mov ecx eax
00f0bbf2 call 0xf0c29a
00f0bbf7 mov ecx eax
00f0bbf9 test ecx ecx
00f0bbfb je 0xf0bc07
00f0bbfd mov eax dword ptr [ecx]
00f0bbff push 0
00f0bc01 push ebx
00f0bc02 call dword ptr [eax + 0x24]
00f0bc05 mov ebx eax
00f0bc07 mov eax dword ptr [ebp - 4]
00f0bc0a inc edi
00f0bc0b cmp edi 0xa
00f0bc0e jl 0xf0bbee
00f0bc10 inc esi
00f0bc11 cmp esi 0xa
00f0bc14 jl 0xf0bbec
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
