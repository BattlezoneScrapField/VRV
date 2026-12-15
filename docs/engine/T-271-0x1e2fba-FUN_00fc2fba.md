# FUN_00fc2fba (0x1e2fba)

- Ticket: T-271
- RVA: `0x1e2fba` / VA: `0xfc2fba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 287 bytes, decoded 287 bytes, 97 instructions
- Body SHA256: `91a526f8b4b07a0cf49857ab7741ef159f5c50266c4625e594b9417ab3569ba7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-271-0x1e2fba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e2fba.txt`

<!-- procedure-contracts: 0x1e2fba -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1e2f48 (FUN_00fc2f1f)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:25, push:22, xor:6, cmp:6, call:5, pop:4, jne:3, lea:3, inc:3, sub:2, and:2, test:2
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0x1133678, 0xfc2ff0, 0xfc30cb, 0x1133674, 0xfc30c4, 0xfc30bc, 0xfc30c3

## Supported behavioral claims
This body a 97-instruction body over 287 retained bytes with 1 observed direct callers. Mnemonic profile: mov:25, push:22, xor:6, cmp:6, call:5, pop:4, jne:3, lea:3. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1e2f48 (FUN_00fc2f1f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e2fba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 97 instructions)
```asm
00fc2fba push ebp
00fc2fbb mov ebp esp
00fc2fbd sub esp 0x60c
00fc2fc3 mov eax dword ptr [0x123c034]
00fc2fc8 xor eax ebp
00fc2fca mov dword ptr [ebp - 4] eax
00fc2fcd push ebx
00fc2fce push edi
00fc2fcf xor eax eax
00fc2fd1 mov ebx ecx
00fc2fd3 push eax
00fc2fd4 push eax
00fc2fd5 push eax
00fc2fd6 push eax
00fc2fd7 push 2
00fc2fd9 push 2
00fc2fdb call dword ptr [0x1133678]
00fc2fe1 mov edi eax
00fc2fe3 cmp edi -1
00fc2fe6 jne 0xfc2ff0
00fc2fe8 mov byte ptr [ebx] 0
00fc2feb jmp 0xfc30cb
00fc2ff0 xor ecx ecx
00fc2ff2 lea eax [ebp - 0x5f8]
00fc2ff8 push ecx
00fc2ff9 push ecx
00fc2ffa push eax
00fc2ffb push 0x5f0
00fc3000 lea eax [ebp - 0x5f4]
00fc3006 push eax
00fc3007 push ecx
00fc3008 push ecx
```

## Acceptance
The per-RVA result in [acceptance-t271.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t271.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-271` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
