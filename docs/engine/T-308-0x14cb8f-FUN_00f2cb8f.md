# FUN_00f2cb8f (0x14cb8f)

- Ticket: T-308
- RVA: `0x14cb8f` / VA: `0xf2cb8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 212 bytes, decoded 212 bytes, 84 instructions
- Body SHA256: `79fa7844560db1c30fda85b6cebd94b3fb25498f2ccfca592b2de5e2f1ef9208`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14cb8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14cb8f.txt`

<!-- procedure-contracts: 0x14cb8f -->

## Observed static contract
- Direct callees observed: 0x14b77e (FUN_00f2b77e), 0x14cc63 (FUN_00f2cc63), 0x14b77e (FUN_00f2b77e), 0x14cc63 (FUN_00f2cc63), 0x1aacb8 (FUN_00f8acb8), 0x14b77e (FUN_00f2b77e), 0x14cc63 (FUN_00f2cc63), 0x1aacb8 (FUN_00f8acb8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, push:21, call:8, cmp:7, xor:3, inc:3, jl:3, pop:3, add:2, je:2, jmp:2, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xf2cc31, 0xf2cbfc, 0xf2b77e, 0xf2cc63, 0xf2cbf4, 0xf2cbcd, 0xf2cc16, 0xf2b77e

## Supported behavioral claims
This body a 84-instruction body over 212 retained bytes with 0 observed direct callers. Mnemonic profile: mov:24, push:21, call:8, cmp:7, xor:3, inc:3, jl:3, pop:3. Branch census: {"calls_direct": 8, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x14b77e (FUN_00f2b77e), 0x14cc63 (FUN_00f2cc63), 0x14b77e (FUN_00f2b77e), 0x14cc63 (FUN_00f2cc63), 0x1aacb8 (FUN_00f8acb8), 0x14b77e (FUN_00f2b77e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14cb8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00f2cb8f push ebp
00f2cb90 mov ebp esp
00f2cb92 push ecx
00f2cb93 push ecx
00f2cb94 push ebx
00f2cb95 mov ebx dword ptr [ebp + 8]
00f2cb98 push esi
00f2cb99 push edi
00f2cb9a mov edi ecx
00f2cb9c mov eax dword ptr [edi + 0x478]
00f2cba2 mov dword ptr [ebx] 4
00f2cba8 mov dword ptr [ebx + 0x2c] 2
00f2cbaf cmp dword ptr [edi + 0x868] -1
00f2cbb6 jne 0xf2cc31
00f2cbb8 xor esi esi
00f2cbba add eax 0x2b98
00f2cbbf mov dword ptr [ebp - 8] eax
00f2cbc2 cmp byte ptr [eax] 0
00f2cbc5 je 0xf2cbfc
00f2cbc7 and dword ptr [ebp - 4] 0
00f2cbcb xor ebx ebx
00f2cbcd push ebx
00f2cbce push esi
00f2cbcf mov ecx edi
00f2cbd1 call 0xf2b77e
00f2cbd6 push eax
00f2cbd7 mov ecx edi
00f2cbd9 call 0xf2cc63
00f2cbde mov ecx dword ptr [ebp - 4]
00f2cbe1 cmp ecx eax
00f2cbe3 cmovl ecx eax
00f2cbe6 mov dword ptr [ebp - 4] ecx
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
