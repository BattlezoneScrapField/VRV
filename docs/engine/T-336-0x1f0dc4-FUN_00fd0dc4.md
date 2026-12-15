# FUN_00fd0dc4 (0x1f0dc4)

- Ticket: T-336
- RVA: `0x1f0dc4` / VA: `0xfd0dc4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 237 bytes, decoded 237 bytes, 75 instructions
- Body SHA256: `1cde5e2f113b80cb9303dd09049fb6d731bba58432a202322fa4fae27b45bb2e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f0dc4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0dc4.txt`

<!-- procedure-contracts: 0x1f0dc4 -->

## Observed static contract
- Direct callees observed: 0x1f17da (FUN_00fd17da), 0x1f17da (FUN_00fd17da), 0x1f17da (FUN_00fd17da), 0xae50 (FUN_00deae50)
- Direct callers observed (6 total): 0xd4c2c (MakeInert), 0x12c68a (FUN_00f0c5e4), 0x14f60c (FUN_00f2f53f), 0x152146 (FUN_00f31e54), 0x23ff42 (FUN_0101fe98), 0x245714 (FUN_01025656)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:32, push:6, cmp:6, call:4, lea:4, jmp:4, je:3, jne:3, pop:3, test:2, inc:2, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfd0e90, 0xfd0eae, 0xfd17da, 0xfd0e0b, 0xfd0e68, 0xfd17da, 0xfd0e3c, 0xfd0e82

## Supported behavioral claims
This body a 75-instruction body over 237 retained bytes with 6 observed direct callers. Mnemonic profile: mov:32, push:6, cmp:6, call:4, lea:4, jmp:4, je:3, jne:3. Branch census: {"calls_direct": 4, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x1f17da (FUN_00fd17da), 0x1f17da (FUN_00fd17da), 0x1f17da (FUN_00fd17da), 0xae50 (FUN_00deae50). Direct callers (sample): 0xd4c2c (MakeInert), 0x12c68a (FUN_00f0c5e4), 0x14f60c (FUN_00f2f53f), 0x152146 (FUN_00f31e54), 0x23ff42 (FUN_0101fe98), 0x245714 (FUN_01025656). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0dc4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 75 instructions)
```asm
00fd0dc4 push ebp
00fd0dc5 mov ebp esp
00fd0dc7 push ecx
00fd0dc8 push edi
00fd0dc9 mov edi ecx
00fd0dcb test byte ptr [edi + 0x2eb] 1
00fd0dd2 mov eax dword ptr [edi + 0x3f0]
00fd0dd8 je 0xfd0e90
00fd0dde cmp eax 1
00fd0de1 je 0xfd0eae
00fd0de7 push ebx
00fd0de8 push esi
00fd0de9 call 0xfd17da
00fd0dee mov esi dword ptr [0x12a239c]
00fd0df4 xor ebx ebx
00fd0df6 mov edx eax
00fd0df8 mov dword ptr [ebp - 4] edx
00fd0dfb cmp dword ptr [esi + 0x10] ebx
00fd0dfe jne 0xfd0e0b
00fd0e00 lea edx [edi + 0x3e0]
00fd0e06 mov ecx dword ptr [esi + 4]
00fd0e09 jmp 0xfd0e68
00fd0e0b mov ecx dword ptr [esi + 8]
00fd0e0e mov ecx dword ptr [ecx + 0xc]
00fd0e11 call 0xfd17da
00fd0e16 cmp edx eax
00fd0e18 jle 0xfd0e3c
00fd0e1a inc dword ptr [esi + 0x10]
00fd0e1d lea ecx [edi + 0x3e0]
00fd0e23 mov dword ptr [ecx + 0xc] edi
00fd0e26 mov dword ptr [ecx] esi
00fd0e28 mov dword ptr [ecx + 4] esi
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
