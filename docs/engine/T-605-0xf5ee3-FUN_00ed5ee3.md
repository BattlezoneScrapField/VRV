# FUN_00ed5ee3 (0xf5ee3)

- Ticket: T-605
- RVA: `0xf5ee3` / VA: `0xed5ee3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 507 bytes, decoded 507 bytes, 162 instructions
- Body SHA256: `a455ba9514e47b28195b531c60d16d10231dfead9e8381d2d60859a0ab0df788`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf5ee3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf5ee3.txt`

<!-- procedure-contracts: 0xf5ee3 -->

## Observed static contract
- Direct callees observed: 0xf4ece (FUN_00ed4ece), 0xf62ab (FUN_00ed62ab), 0x32d6a8 (FUN_0110d6a8), 0xf5df1 (FUN_00ed5df1), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xf53d6 (FUN_00ed526a)
- Branch census: `{"calls_direct": 6, "calls_indirect": 4, "jumps_conditional": 13, "jumps_direct": 9, "returns": 1}`
- Mnemonic profile: mov:53, push:36, call:10, jmp:9, test:7, cmp:7, lea:6, xor:5, add:5, jne:4, jns:4, sub:3
- SSE/FPU mnemonics: none
- Stack memory operands: 20
- Image immediates referenced: 0x123c034, 0xed5f10, 0xed60ce, 0xed5f1e, 0xed5f2d, 0xed4ece, 0xed5f42, 0x1192010

## Supported behavioral claims
A 162-instruction body over 507 retained bytes with 1 observed direct caller. Mnemonic profile: mov:53, push:36, call:10, jmp:9, test:7, cmp:7, lea:6, xor:5, add:5, jne:4, jns:4, sub:3. Branch census: {"calls_direct": 6, "calls_indirect": 4, "jumps_conditional": 13, "jumps_direct": 9, "returns": 1}. Resolved callees (sample): 0xf4ece (FUN_00ed4ece), 0xf62ab (FUN_00ed62ab), 0x32d6a8 (FUN_0110d6a8), 0xf5df1 (FUN_00ed5df1), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xf53d6 (FUN_00ed526a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf5ee3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 162 instructions)
```asm
00ed5ee3 push ebp
00ed5ee4 mov ebp esp
00ed5ee6 sub esp 0x1c
00ed5ee9 mov eax dword ptr [0x123c034]
00ed5eee xor eax ebp
00ed5ef0 mov dword ptr [ebp - 4] eax
00ed5ef3 push ebx
00ed5ef4 push esi
00ed5ef5 mov esi ecx
00ed5ef7 xor ebx ebx
00ed5ef9 mov dword ptr [ebp - 0x14] ebx
00ed5efc mov dword ptr [ebp - 0x18] ebx
00ed5eff mov eax dword ptr [esi + 4]
00ed5f02 test eax eax
00ed5f04 jne 0xed5f10
00ed5f06 mov eax 0x800401f0
00ed5f0b jmp 0xed60ce
00ed5f10 mov ecx dword ptr [eax]
00ed5f12 push edi
00ed5f13 test ecx ecx
00ed5f15 jne 0xed5f1e
00ed5f17 mov edi 0x800401f0
00ed5f1c jmp 0xed5f2d
00ed5f1e lea eax [ebp - 0x19]
00ed5f21 push eax
00ed5f22 call 0xed4ece
00ed5f27 mov edi eax
00ed5f29 test edi edi
00ed5f2b jns 0xed5f42
00ed5f2d push edi
00ed5f2e mov dword ptr [0xb64205c] 0x95
00ed5f38 push 0x1192010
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
