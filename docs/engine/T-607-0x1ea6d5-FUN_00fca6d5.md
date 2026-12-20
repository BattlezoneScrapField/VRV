# FUN_00fca6d5 (0x1ea6d5)

- Ticket: T-607
- RVA: `0x1ea6d5` / VA: `0xfca6d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 425 bytes, decoded 425 bytes, 120 instructions
- Body SHA256: `fbb197ad2de3fd6d6c4dc02100aece696a777d1460eaa029232900b23030cbee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ea6d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea6d5.txt`

<!-- procedure-contracts: 0x1ea6d5 -->

## Observed static contract
- Direct callees observed: 0x1e9494 (FUN_00fc9494), 0x32d6a8 (FUN_0110d6a8), 0x1ea3f3 (FUN_00fca3f3), 0x24170 (FUN_00e04170), 0x1ea357 (FUN_00fca357), 0x1e9717 (FUN_00fc9717), 0x1c1cf5 (FUN_00fa1cf5), 0x1d7e42 (FUN_00fb7e42)
- Direct callers observed (3 total): 0x1cd576 (FUN_00face1e), 0x1d2653 (FUN_00fb262a), 0x1d5af5 (FUN_00fb58b6)
- Branch census: `{"calls_direct": 19, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:39, call:23, push:21, test:6, je:6, cmp:6, pop:5, jne:3, add:2, lea:1, inc:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfc9494, 0x11b5960, 0x11b5940, 0x11b5910, 0x110d6a8, 0xfca742, 0xfca734, 0xfca748

## Supported behavioral claims
A 120-instruction body over 425 retained bytes with 3 observed direct callers. Mnemonic profile: mov:39, call:23, push:21, test:6, je:6, cmp:6, pop:5, jne:3, add:2, lea:1, inc:1, sub:1. Branch census: {"calls_direct": 19, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e9494 (FUN_00fc9494), 0x32d6a8 (FUN_0110d6a8), 0x1ea3f3 (FUN_00fca3f3), 0x24170 (FUN_00e04170), 0x1ea357 (FUN_00fca357), 0x1e9717 (FUN_00fc9717). Direct callers (sample): 0x1cd576 (FUN_00face1e), 0x1d2653 (FUN_00fb262a), 0x1d5af5 (FUN_00fb58b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea6d5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 120 instructions)
```asm
00fca6d5 push ebp
00fca6d6 mov ebp esp
00fca6d8 push ebx
00fca6d9 push esi
00fca6da push edi
00fca6db mov edi edx
00fca6dd mov ebx ecx
00fca6df call 0xfc9494
00fca6e4 mov esi dword ptr [ebp + 8]
00fca6e7 push esi
00fca6e8 push edi
00fca6e9 push ebx
00fca6ea push 0x11b5960
00fca6ef push 0xb642054
00fca6f4 mov dword ptr [0xb642060] 0x11b5940
00fca6fe mov dword ptr [0xb642058] 0x11b5910
00fca708 mov dword ptr [0xb64205c] 0x23f
00fca712 mov dword ptr [0xb642064] 3
00fca71c mov byte ptr [0xb642069] 1
00fca723 call 0x110d6a8
00fca728 add esp 0x14
00fca72b test esi esi
00fca72d je 0xfca742
00fca72f mov ecx esi
00fca731 lea edx [ecx + 1]
00fca734 mov al byte ptr [ecx]
00fca736 inc ecx
00fca737 test al al
00fca739 jne 0xfca734
00fca73b sub ecx edx
00fca73d cmp ecx 1
00fca740 jae 0xfca748
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
