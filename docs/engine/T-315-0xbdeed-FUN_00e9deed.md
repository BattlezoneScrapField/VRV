# FUN_00e9deed (0xbdeed)

- Ticket: T-315
- RVA: `0xbdeed` / VA: `0xe9deed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 417 bytes, decoded 417 bytes, 101 instructions
- Body SHA256: `77907767eb570ef1bfe8449f015be417ea03bb2d4b5304828094b8018fd99401`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0xbdeed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbdeed.txt`

<!-- procedure-contracts: 0xbdeed -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x27f2a0 (FUN_0105f2a0), 0xe6ff (FUN_00dee6ff), 0x1eeb23 (FUN_00fceb23), 0x7458d (memset), 0x1f10e7 (FUN_00fd10e7)
- Direct callers observed (1 total): 0xbe120 (FUN_00e9e107)
- Branch census: `{"calls_direct": 11, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:35, push:19, call:13, je:6, movss:5, test:4, xor:4, jmp:3, and:2, add:2, or:2, cmp:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 8
- Image immediates referenced: 0x111d9a4, 0xe539f5, 0x110c613, 0xe9df56, 0xe5458d, 0x105f2a0, 0xe9df58, 0xe9e088

## Supported behavioral claims
This body a 101-instruction body over 417 retained bytes with 1 observed direct callers. Mnemonic profile: mov:35, push:19, call:13, je:6, movss:5, test:4, xor:4, jmp:3. Branch census: {"calls_direct": 11, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x27f2a0 (FUN_0105f2a0), 0xe6ff (FUN_00dee6ff), 0x1eeb23 (FUN_00fceb23). Direct callers (sample): 0xbe120 (FUN_00e9e107). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xbdeed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 101 instructions)
```asm
00e9deed push 4
00e9deef mov eax 0x111d9a4
00e9def4 call 0xe539f5
00e9def9 mov esi ecx
00e9defb mov edi dword ptr [esi + 0x478]
00e9df01 mov ecx 0x65ee448
00e9df06 push 0x750
00e9df0b mov byte ptr [esi + 0x930] 1
00e9df12 call 0x110c613
00e9df17 mov ebx eax
00e9df19 mov dword ptr [ebp - 0x10] ebx
00e9df1c and dword ptr [ebp - 4] 0
00e9df20 test ebx ebx
00e9df22 je 0xe9df56
00e9df24 push 0x750
00e9df29 push 0
00e9df2b push ebx
00e9df2c call 0xe5458d
00e9df31 mov eax dword ptr [esi + 0x93c]
00e9df37 add esp 0xc
00e9df3a xorps xmm2 xmm2
00e9df3d mov ecx ebx
00e9df3f push dword ptr [eax + 0x19c]
00e9df45 movss xmm3 dword ptr [eax + 0xc8]
00e9df4d call 0x105f2a0
00e9df52 mov ecx eax
00e9df54 jmp 0xe9df58
00e9df56 xor ecx ecx
00e9df58 or dword ptr [ebp - 4] 0xffffffff
00e9df5c mov dword ptr [esi + 0x934] ecx
00e9df62 test ecx ecx
00e9df64 je 0xe9e088
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
