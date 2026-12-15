# FUN_00fce9fa (0x1ee9fa)

- Ticket: T-335
- RVA: `0x1ee9fa` / VA: `0xfce9fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 183 bytes, decoded 183 bytes, 56 instructions
- Body SHA256: `6202f6b2d6beca6f9fb9e287d52f54881cf46a7eb341e1b3e302f8cd5ee711bd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1ee9fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee9fa.txt`

<!-- procedure-contracts: 0x1ee9fa -->

## Observed static contract
- Direct callees observed: 0x1f0ab1 (FUN_00fd0ab1), 0x72ea4 (free), 0x1eeb8e (FUN_00fceb8e)
- Direct callers observed (6 total): 0x118b0f (FUN_00ef8a0c), 0x11afd4 (FUN_00efaf33), 0x11b302 (FUN_00efb1e5), 0x1928ec (FUN_00f728e1), 0x1eed26 (unnamed), 0x1f0aaa (unnamed)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:6, cmp:6, je:5, call:4, pop:4, xor:3, test:2, inc:1, jmp:1, cmovne:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfcea21, 0xfcea23, 0xfcea39, 0xfcea98, 0xfcea75, 0xfcea63, 0xfcea52, 0xfcea45

## Supported behavioral claims
This body a 56-instruction body over 183 retained bytes with 6 observed direct callers. Mnemonic profile: mov:17, push:6, cmp:6, je:5, call:4, pop:4, xor:3, test:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f0ab1 (FUN_00fd0ab1), 0x72ea4 (free), 0x1eeb8e (FUN_00fceb8e). Direct callers (sample): 0x118b0f (FUN_00ef8a0c), 0x11afd4 (FUN_00efaf33), 0x11b302 (FUN_00efb1e5), 0x1928ec (FUN_00f728e1), 0x1eed26 (unnamed), 0x1f0aaa (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ee9fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00fce9fa push ebp
00fce9fb mov ebp esp
00fce9fd push ecx
00fce9fe mov ecx dword ptr [0x1263584]
00fcea04 xor edx edx
00fcea06 mov eax dword ptr [0x1263dc4]
00fcea0b inc edx
00fcea0c mov byte ptr [0x12a23b8] dl
00fcea12 mov dword ptr [ebp - 4] eax
00fcea15 push ebx
00fcea16 push esi
00fcea17 push edi
00fcea18 test ecx ecx
00fcea1a je 0xfcea21
00fcea1c mov ecx dword ptr [ecx + 0x18]
00fcea1f jmp 0xfcea23
00fcea21 xor ecx ecx
00fcea23 cmp ecx 0xa293faeb
00fcea29 je 0xfcea39
00fcea2b cmp ecx 0xabaa7b48
00fcea31 cmovne eax edx
00fcea34 mov dword ptr [0x1263dc4] eax
00fcea39 mov ebx dword ptr [0x12a23cc]
00fcea3f test ebx ebx
00fcea41 je 0xfcea98
00fcea43 xor edi edi
00fcea45 mov esi dword ptr [edi + ebx + 4]
00fcea49 mov ecx dword ptr [esi + 0xc]
00fcea4c cmp ecx dword ptr [edi + ebx + 0xc]
00fcea50 je 0xfcea75
00fcea52 cmp dword ptr [ecx + 0x2e0] 0
00fcea59 je 0xfcea63
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
