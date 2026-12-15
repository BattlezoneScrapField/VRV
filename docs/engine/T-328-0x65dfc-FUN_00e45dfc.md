# FUN_00e45dfc (0x65dfc)

- Ticket: T-328
- RVA: `0x65dfc` / VA: `0xe45dfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 25 instructions
- Body SHA256: `85d71b629f307e0a99b7c63969c23904a14efcaf0f8d27515efb4cc86d75a087`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x65dfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x65dfc.txt`

<!-- procedure-contracts: 0x65dfc -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x65a52 (FUN_00e45a52), 0x680b1 (FUN_00e480b1), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x66239 (FUN_00e461df)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:15, call:4, push:3, lea:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111b999, 0xe539f5, 0xe45a52, 0xe480b1, 0xe539be

## Supported behavioral claims
This body a 25-instruction body over 81 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, call:4, push:3, lea:1, xor:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x65a52 (FUN_00e45a52), 0x680b1 (FUN_00e480b1), 0x739be (__EH_epilog3). Direct callers (sample): 0x66239 (FUN_00e461df). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x65dfc; no runtime behavior is claimed.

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
00e45dfc push 4
00e45dfe mov eax 0x111b999
00e45e03 call 0xe539f5
00e45e08 mov esi ecx
00e45e0a mov dword ptr [ebp - 0x10] esi
00e45e0d mov eax dword ptr [ebp + 8]
00e45e10 lea ecx [esi + 4]
00e45e13 push dword ptr [ebp + 0xc]
00e45e16 mov dword ptr [ebp + 8] ecx
00e45e19 mov eax dword ptr [eax]
00e45e1b mov dword ptr [esi] eax
00e45e1d call 0xe45a52
00e45e22 xor eax eax
00e45e24 mov dword ptr [ebp - 4] eax
00e45e27 mov dword ptr [esi + 0xc] eax
00e45e2a mov dword ptr [esi + 0x10] eax
00e45e2d mov dword ptr [esi + 0x14] eax
00e45e30 push 8
00e45e32 mov ecx esi
00e45e34 mov byte ptr [ebp - 4] 1
00e45e38 mov dword ptr [esi] 0x3f800000
00e45e3e call 0xe480b1
00e45e43 mov eax esi
00e45e45 call 0xe539be
00e45e4a ret 8
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
