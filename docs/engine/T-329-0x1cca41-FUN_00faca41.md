# FUN_00faca41 (0x1cca41)

- Ticket: T-329
- RVA: `0x1cca41` / VA: `0xfaca41`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 178 bytes, decoded 178 bytes, 57 instructions
- Body SHA256: `30d940eb71c8d75b5b8121602b1419aa1c52f519887db6853cec5c258a90b89c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1cca41.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cca41.txt`

<!-- procedure-contracts: 0x1cca41 -->

## Observed static contract
- Direct callees observed: 0x21da99 (FUN_00ffda99), 0x32083c (FUN_0110083c)
- Direct callers observed (4 total): 0x1c70e0 (FUN_00fa7005), 0x1c7861 (unnamed), 0x1c9e57 (FUN_00fa9df9), 0x1cbe3c (FUN_00fabde1)
- Branch census: `{"calls_direct": 2, "calls_indirect": 5, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:9, je:9, call:7, cmp:6, test:5, jne:2, pop:2, xor:1, inc:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfacaf1, 0xfacaf1, 0x125703d, 0xfacab0, 0xfaca77, 0xfacaa0, 0xfacaa0, 0xfacaa0

## Supported behavioral claims
This body a 57-instruction body over 178 retained bytes with 4 observed direct callers. Mnemonic profile: mov:13, push:9, je:9, call:7, cmp:6, test:5, jne:2, pop:2. Branch census: {"calls_direct": 2, "calls_indirect": 5, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21da99 (FUN_00ffda99), 0x32083c (FUN_0110083c). Direct callers (sample): 0x1c70e0 (FUN_00fa7005), 0x1c7861 (unnamed), 0x1c9e57 (FUN_00fa9df9), 0x1cbe3c (FUN_00fabde1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cca41; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00faca41 cmp byte ptr [0x129a615] 0
00faca48 push esi
00faca49 jne 0xfacaf1
00faca4f xor esi esi
00faca51 inc esi
00faca52 cmp dword ptr [0x12a219c] esi
00faca58 je 0xfacaf1
00faca5e cmp byte ptr [0x125703d] 0
00faca65 mov ecx dword ptr [0x129a8ec]
00faca6b je 0xfacab0
00faca6d test ecx ecx
00faca6f je 0xfaca77
00faca71 mov eax dword ptr [ecx]
00faca73 push esi
00faca74 call dword ptr [eax + 0x38]
00faca77 mov ecx dword ptr [0x129a8e0]
00faca7d test ecx ecx
00faca7f je 0xfacaa0
00faca81 mov eax dword ptr [ecx]
00faca83 push esi
00faca84 call dword ptr [eax + 0x34]
00faca87 cmp byte ptr [0xb673b0b] 0
00faca8e jne 0xfacaa0
00faca90 mov ecx dword ptr [0x129a990]
00faca96 test ecx ecx
00faca98 je 0xfacaa0
00faca9a mov eax dword ptr [ecx]
00faca9c push esi
00faca9d call dword ptr [eax + 0x38]
00facaa0 cmp dword ptr [0x129a8e4] 0
00facaa7 je 0xfacaf1
00facaa9 mov edx 0x11afc7c
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
