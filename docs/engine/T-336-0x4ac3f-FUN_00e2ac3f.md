# FUN_00e2ac3f (0x4ac3f)

- Ticket: T-336
- RVA: `0x4ac3f` / VA: `0xe2ac3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 186 bytes, decoded 186 bytes, 71 instructions
- Body SHA256: `079e31e431c07604a057aa6eb640aa9e23a861a42ad266c1fc883926f2ca8971`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x4ac3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ac3f.txt`

<!-- procedure-contracts: 0x4ac3f -->

## Observed static contract
- Direct callees observed: 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4bf73 (FUN_00e2bf73), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e)
- Direct callers observed (1 total): 0x2af9f5 (FUN_0108f8f5)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:19, push:13, lea:11, call:9, pop:4, cmp:3, je:3, and:2, sub:2, add:2, jmp:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe2770e, 0xe2770e, 0xe2aca3, 0xe2770e, 0xe2acf2, 0xe2bf73, 0xe2acf2, 0xe2770e

## Supported behavioral claims
This body a 71-instruction body over 186 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:13, lea:11, call:9, pop:4, cmp:3, je:3, and:2. Branch census: {"calls_direct": 9, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e), 0x4bf73 (FUN_00e2bf73), 0x4770e (FUN_00e2770e), 0x4770e (FUN_00e2770e). Direct callers (sample): 0x2af9f5 (FUN_0108f8f5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ac3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00e2ac3f push ebx
00e2ac40 push ebp
00e2ac41 mov ebx ecx
00e2ac43 push esi
00e2ac44 push edi
00e2ac45 mov edi dword ptr [esp + 0x14]
00e2ac49 mov ecx edi
00e2ac4b lea eax [ebx + 0xe]
00e2ac4e push eax
00e2ac4f call 0xe2770e
00e2ac54 lea esi [ebx + 8]
00e2ac57 mov ecx edi
00e2ac59 push esi
00e2ac5a call 0xe2770e
00e2ac5f cmp byte ptr [esi] 0
00e2ac62 lea eax [ebx + 0xa]
00e2ac65 lea ebp [ebx + 9]
00e2ac68 mov dword ptr [esp + 0x14] eax
00e2ac6c mov ecx edi
00e2ac6e je 0xe2aca3
00e2ac70 lea esi [ebx + 0xb]
00e2ac73 mov byte ptr [ebp] 0
00e2ac77 push esi
00e2ac78 mov byte ptr [eax] 0
00e2ac7b call 0xe2770e
00e2ac80 mov edx dword ptr [edi + 8]
00e2ac83 lea eax [edx - 1]
00e2ac86 and eax 7
00e2ac89 sub edx eax
00e2ac8b add edx 7
00e2ac8e mov dword ptr [edi + 8] edx
00e2ac91 cmp byte ptr [esi] 0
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
