# FUN_00ed0d9e (0xf0d9e)

- Ticket: T-605
- RVA: `0xf0d9e` / VA: `0xed0d9e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 433 bytes, decoded 433 bytes, 131 instructions
- Body SHA256: `89da37cb8d8acabf3199ce7ff15414876fc54f465b08bc04fb298d52d84aa9c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf0d9e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf0d9e.txt`

<!-- procedure-contracts: 0xf0d9e -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xf0c9e (FUN_00ed0b43)
- Branch census: `{"calls_direct": 2, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:51, push:28, call:6, test:5, lea:5, xor:4, jmp:4, pop:4, add:3, cmp:3, je:3, and:2
- SSE/FPU mnemonics: none
- Stack memory operands: 25
- Image immediates referenced: 0x123c034, 0xed0de1, 0xed0dcd, 0xed0f3c, 0xed0f3c, 0xed0e0d, 0x124699e, 0xed0e5b

## Supported behavioral claims
A 131-instruction body over 433 retained bytes with 1 observed direct caller. Mnemonic profile: mov:51, push:28, call:6, test:5, lea:5, xor:4, jmp:4, pop:4, add:3, cmp:3, je:3, and:2. Branch census: {"calls_direct": 2, "calls_indirect": 4, "jumps_conditional": 7, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xf0c9e (FUN_00ed0b43). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf0d9e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 131 instructions)
```asm
00ed0d9e push ebx
00ed0d9f mov ebx esp
00ed0da1 push ecx
00ed0da2 push ecx
00ed0da3 and esp 0xfffffff8
00ed0da6 add esp 4
00ed0da9 push ebp
00ed0daa mov ebp dword ptr [ebx + 4]
00ed0dad mov dword ptr [esp + 4] ebp
00ed0db1 mov ebp esp
00ed0db3 sub esp 0x48
00ed0db6 mov eax dword ptr [0x123c034]
00ed0dbb xor eax ebp
00ed0dbd mov dword ptr [ebp - 4] eax
00ed0dc0 push esi
00ed0dc1 or eax 0xffffffff
00ed0dc4 mov byte ptr [ebp - 0x41] dl
00ed0dc7 push edi
00ed0dc8 mov dword ptr [ebp - 0x48] ecx
00ed0dcb xor esi esi
00ed0dcd cmp byte ptr [esi + 0x14b446c] 0
00ed0dd4 je 0xed0de1
00ed0dd6 inc esi
00ed0dd7 cmp esi 0x3c
00ed0dda jl 0xed0dcd
00ed0ddc jmp 0xed0f3c
00ed0de1 mov eax esi
00ed0de3 test esi esi
00ed0de5 js 0xed0f3c
00ed0deb lea edi [esi*4 + 0x14b4520]
00ed0df2 mov ecx dword ptr [edi]
00ed0df4 test ecx ecx
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
