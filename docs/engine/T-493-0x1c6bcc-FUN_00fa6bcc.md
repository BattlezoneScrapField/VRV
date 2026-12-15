# FUN_00fa6bcc (0x1c6bcc)

- Ticket: T-493
- RVA: `0x1c6bcc` / VA: `0xfa6bcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 15 instructions
- Body SHA256: `1ae7abe15fa6ae5243b4707118d9eb7761657a40eb021cdf55329c00a4c4d903`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-493-0x1c6bcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6bcc.txt`

<!-- procedure-contracts: 0x1c6bcc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (17 total): 0x1bf980 (FUN_00f9f74c), 0x1bf9c1 (FUN_00f9f74c), 0x1bfe9b (FUN_00f9fe6b), 0x1ca3e3 (FUN_00faa27e), 0x1ca69f (FUN_00faa612), 0x1ca755 (FUN_00faa6fe), 0x1cb685 (FUN_00fab59f), 0x1cb6b8 (FUN_00fab59f)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, cmp:2, add:2, push:1, jae:1, imul:1, jb:1, jmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfa6be9, 0xfa6beb, 0xfa6beb

## Supported behavioral claims
A 15-instruction body over 35 retained bytes with 17 observed direct callers. Mnemonic profile: mov:3, cmp:2, add:2, push:1, jae:1, imul:1, jb:1, jmp:1, xor:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1bf980 (FUN_00f9f74c), 0x1bf9c1 (FUN_00f9f74c), 0x1bfe9b (FUN_00f9fe6b), 0x1ca3e3 (FUN_00faa27e), 0x1ca69f (FUN_00faa612), 0x1ca755 (FUN_00faa6fe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6bcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fa6bcc push ebp
00fa6bcd mov ebp esp
00fa6bcf mov eax dword ptr [ebp + 8]
00fa6bd2 cmp eax dword ptr [ecx + 4]
00fa6bd5 jae 0xfa6be9
00fa6bd7 imul eax eax 0x48
00fa6bda add eax 0x20
00fa6bdd add eax ecx
00fa6bdf cmp dword ptr [eax + 0x14] 0x10
00fa6be3 jb 0xfa6beb
00fa6be5 mov eax dword ptr [eax]
00fa6be7 jmp 0xfa6beb
00fa6be9 xor eax eax
00fa6beb pop ebp
00fa6bec ret 4
```

## Acceptance
The per-RVA result in [acceptance-t493.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t493.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-493` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
