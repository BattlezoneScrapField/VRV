# FUN_00fcba95 (0x1eba95)

- Ticket: T-607
- RVA: `0x1eba95` / VA: `0xfcba95`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1338 bytes, decoded 1338 bytes, 355 instructions
- Body SHA256: `e77a155d3df88672a11feeb478d15bc0e0758aa813d07773a5418c79f22797c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1eba95.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eba95.txt`

<!-- procedure-contracts: 0x1eba95 -->

## Observed static contract
- Direct callees observed: 0x32e538 (FUN_0110e538), 0x32e538 (FUN_0110e538), 0x32e451 (FUN_0110e451), 0x1dcdb9 (FUN_00fbcdb9), 0x32dd2c (FUN_0110dd2c), 0x32dd5e (FUN_0110dd5e), 0x32dc9a (FUN_0110dc9a), 0x32e4da (FUN_0110e4da)
- Direct callers observed (1 total): 0x1ed3df (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 34, "calls_indirect": 2, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:145, push:56, call:36, lea:22, add:19, cmp:16, pop:15, je:8, xor:7, jne:5, movsd:4, test:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 34
- Image immediates referenced: 0x123c034, 0x11b60e0, 0x110e538, 0x110e538, 0x110e451, 0xfbcdb9, 0x110dd2c, 0x110dd5e

## Supported behavioral claims
A 355-instruction body over 1338 retained bytes with 1 observed direct caller. Mnemonic profile: mov:145, push:56, call:36, lea:22, add:19, cmp:16, pop:15, je:8, xor:7, jne:5, movsd:4, test:3. Branch census: {"calls_direct": 34, "calls_indirect": 2, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32e538 (FUN_0110e538), 0x32e538 (FUN_0110e538), 0x32e451 (FUN_0110e451), 0x1dcdb9 (FUN_00fbcdb9), 0x32dd2c (FUN_0110dd2c), 0x32dd5e (FUN_0110dd5e). Direct callers (sample): 0x1ed3df (FUN_00fcd2f9). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1eba95; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 355 instructions)
```asm
00fcba95 push ebp
00fcba96 mov ebp esp
00fcba98 and esp 0xfffffff8
00fcba9b sub esp 0x124
00fcbaa1 mov eax dword ptr [0x123c034]
00fcbaa6 xor eax esp
00fcbaa8 mov dword ptr [esp + 0x120] eax
00fcbaaf push ebx
00fcbab0 push esi
00fcbab1 push edi
00fcbab2 push 0x3bd
00fcbab7 mov esi edx
00fcbab9 mov edi ecx
00fcbabb mov ebx 0x11b60e0
00fcbac0 mov dword ptr [esp + 0x18] esi
00fcbac4 push ebx
00fcbac5 mov ecx 0x16add04
00fcbaca call 0x110e538
00fcbacf push 0x3be
00fcbad4 push ebx
00fcbad5 mov ecx 0x16ae4d0
00fcbada call 0x110e538
00fcbadf mov ecx 0x16add04
00fcbae4 call 0x110e451
00fcbae9 mov ecx dword ptr [0x12a1a50]
00fcbaef push 0x3c1
00fcbaf4 push ebx
00fcbaf5 call 0xfbcdb9
00fcbafa xor ebx ebx
00fcbafc mov edx esi
00fcbafe push ebx
00fcbaff mov ecx edi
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
