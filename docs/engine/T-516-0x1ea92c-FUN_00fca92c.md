# FUN_00fca92c (0x1ea92c)

- Ticket: T-516
- RVA: `0x1ea92c` / VA: `0xfca92c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 25 instructions
- Body SHA256: `3f113b214544a5c3b88f647a8befd6578338b0abf50a99ce98eaa12a3ec396e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x1ea92c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea92c.txt`

<!-- procedure-contracts: 0x1ea92c -->

## Observed static contract
- Direct callees observed: 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (4 total): 0x1c3785 (FUN_00fa377b), 0x1c55ec (FUN_00fa5538), 0x1ca92f (FUN_00faa792), 0x1ca966 (FUN_00faa792)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, cmp:2, call:2, jge:1, je:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfca973, 0xfca973, 0xf9c406, 0xfb8c57

## Supported behavioral claims
A 25-instruction body over 74 retained bytes with 4 observed direct callers. Mnemonic profile: mov:10, push:6, cmp:2, call:2, jge:1, je:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0x1c3785 (FUN_00fa377b), 0x1c55ec (FUN_00fa5538), 0x1ca92f (FUN_00faa792), 0x1ca966 (FUN_00faa792). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea92c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fca92c push ebp
00fca92d mov ebp esp
00fca92f push ecx
00fca930 push ebx
00fca931 mov ebx ecx
00fca933 mov al dl
00fca935 mov byte ptr [ebp - 1] al
00fca938 cmp ebx 2
00fca93b jge 0xfca973
00fca93d cmp byte ptr [0x129aa0d] 0
00fca944 mov byte ptr [ebx + 0xb6746ac] al
00fca94a mov byte ptr [ebx + 0xb674484] 1
00fca951 je 0xfca973
00fca953 mov ecx 0x8d
00fca958 call 0xf9c406
00fca95d mov cl byte ptr [ebp - 1]
00fca960 push 0xedededed
00fca965 push 6
00fca967 push eax
00fca968 mov byte ptr [eax + 4] bl
00fca96b mov byte ptr [eax + 5] cl
00fca96e call 0xfb8c57
00fca973 pop ebx
00fca974 leave
00fca975 ret
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
