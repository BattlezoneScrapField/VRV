# FUN_00e1fad7 (0x3fad7)

- Ticket: T-496
- RVA: `0x3fad7` / VA: `0xe1fad7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 195 bytes, decoded 195 bytes, 68 instructions
- Body SHA256: `f1c3cd1e4b50f05c7c514a0c53470a754f359d0291624515778521a7d1b1ac3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-496-0x3fad7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fad7.txt`

<!-- procedure-contracts: 0x3fad7 -->

## Observed static contract
- Direct callees observed: 0x276223 (FUN_01056223)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:20, push:6, sub:6, jne:4, add:4, pop:4, lea:3, test:2, cmp:2, jge:2, dec:2, shr:2
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123d730, 0xe1fb98, 0xe1fb98, 0xe1fb87, 0xe1fb67, 0x1056223, 0xe1fb58, 0xe1fb41

## Supported behavioral claims
A 68-instruction body over 195 retained bytes with 0 observed direct callers. Mnemonic profile: mov:20, push:6, sub:6, jne:4, add:4, pop:4, lea:3, test:2, cmp:2, jge:2, dec:2, shr:2. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x276223 (FUN_01056223). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3fad7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00e1fad7 push ebp
00e1fad8 mov ebp esp
00e1fada mov eax dword ptr [0x123d730]
00e1fadf sub esp 0xc
00e1fae2 mov dword ptr [ecx + 4] eax
00e1fae5 test eax eax
00e1fae7 jne 0xe1fb98
00e1faed mov eax dword ptr [0x12facc8]
00e1faf2 mov edx dword ptr [0x12facd0]
00e1faf8 cmp eax edx
00e1fafa jge 0xe1fb98
00e1fb00 sub edx eax
00e1fb02 dec edx
00e1fb03 push ebx
00e1fb04 shr edx 4
00e1fb07 lea ebx [eax + 0x800]
00e1fb0d mov eax dword ptr [0x12facc4]
00e1fb12 inc edx
00e1fb13 push esi
00e1fb14 push edi
00e1fb15 mov dword ptr [ebp - 8] ebx
00e1fb18 mov dword ptr [ebp - 0xc] edx
00e1fb1b mov edi ebx
00e1fb1d sar edi 7
00e1fb20 and edi 0x1f
00e1fb23 cmp eax dword ptr [0x12faccc]
00e1fb29 jge 0xe1fb87
00e1fb2b mov esi dword ptr [0x12faccc]
00e1fb31 lea ebx [eax + 0x800]
00e1fb37 sub esi eax
00e1fb39 shl edi 5
00e1fb3c dec esi
```

## Acceptance
The per-RVA result in [acceptance-t496.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t496.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-496` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
