# FUN_00eda78b (0xfa78b)

- Ticket: T-305
- RVA: `0xfa78b` / VA: `0xeda78b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 722 bytes, decoded 722 bytes, 184 instructions
- Body SHA256: `aad4a6e67a92b0e74236408e3423b77a9c7fc7e85f797d237f382c886034625c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfa78b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfa78b.txt`

<!-- procedure-contracts: 0xfa78b -->

## Observed static contract
- Direct callees observed: 0x2c7680 (FUN_010a7680), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x15687 (FUN_00df5687), 0x15687 (FUN_00df5687), 0x15687 (FUN_00df5687), 0x15687 (FUN_00df5687), 0x2c76c0 (FUN_010a76c0)
- Direct callers observed (1 total): 0xf9f43 (FUN_00ed9ea7)
- Branch census: `{"calls_direct": 15, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:42, push:38, mov:20, lea:20, call:15, movups:9, pop:8, mulss:6, movaps:5, xorps:5, je:4, add:2
- SSE/FPU mnemonics: movss, mulss, subss
- Stack memory operands: 64
- Image immediates referenced: 0xedaa54, 0x10a7680, 0xedaa54, 0xedaa54, 0x11fd1d4, 0x11fd100, 0x11172a0, 0x111727f

## Supported behavioral claims
This body a 184-instruction body over 722 retained bytes with 1 observed direct callers. Mnemonic profile: movss:42, push:38, mov:20, lea:20, call:15, movups:9, pop:8, mulss:6. Branch census: {"calls_direct": 15, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c7680 (FUN_010a7680), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x15687 (FUN_00df5687), 0x15687 (FUN_00df5687), 0x15687 (FUN_00df5687). Direct callers (sample): 0xf9f43 (FUN_00ed9ea7). SSE/FPU mnemonics: movss, mulss, subss. These are static observations from the retained linear decode of 0xfa78b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 184 instructions)
```asm
00eda78b push ebx
00eda78c mov ebx esp
00eda78e push ecx
00eda78f push ecx
00eda790 and esp 0xfffffff0
00eda793 add esp 4
00eda796 push ebp
00eda797 mov ebp dword ptr [ebx + 4]
00eda79a mov dword ptr [esp + 4] ebp
00eda79e mov ebp esp
00eda7a0 sub esp 0xd8
00eda7a6 cmp dword ptr [0x65ee49c] 0
00eda7ad push esi
00eda7ae push edi
00eda7af mov edi ecx
00eda7b1 je 0xedaa54
00eda7b7 push 0
00eda7b9 lea eax [ebp - 8]
00eda7bc push eax
00eda7bd lea eax [ebp - 0x14]
00eda7c0 push eax
00eda7c1 push 1
00eda7c3 push 0x24
00eda7c5 pop edx
00eda7c6 push 4
00eda7c8 pop ecx
00eda7c9 call 0x10a7680
00eda7ce add esp 0x10
00eda7d1 mov esi eax
00eda7d3 cmp dword ptr [ebp - 8] 0
00eda7d7 je 0xedaa54
00eda7dd test esi esi
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
