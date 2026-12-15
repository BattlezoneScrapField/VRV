# FUN_00e7cc0f (0x9cc0f)

- Ticket: T-459
- RVA: `0x9cc0f` / VA: `0xe7cc0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 22 instructions
- Body SHA256: `9a3dd439e5571c0c439078139aad3dfe44a55ba3bc72bbe9f5602b94c917fcc4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-459-0x9cc0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9cc0f.txt`

<!-- procedure-contracts: 0x9cc0f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x745c3 (strlen), 0x121d8 (FUN_00df21d8), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x9c54a (FUN_00e7c536)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:11, push:4, call:4, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111b945, 0xe539f5, 0x1185e00, 0xe545c3, 0xdf21d8, 0xe539be

## Supported behavioral claims
This body a 22-instruction body over 66 retained bytes with 1 observed direct callers. Mnemonic profile: mov:11, push:4, call:4, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x745c3 (strlen), 0x121d8 (FUN_00df21d8), 0x739be (__EH_epilog3). Direct callers (sample): 0x9c54a (FUN_00e7c536). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9cc0f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e7cc0f push 4
00e7cc11 mov eax 0x111b945
00e7cc16 call 0xe539f5
00e7cc1b mov esi ecx
00e7cc1d mov dword ptr [ebp - 0x10] esi
00e7cc20 xor ebx ebx
00e7cc22 mov dword ptr [esi + 0x14] 0xf
00e7cc29 mov dword ptr [esi + 0x10] ebx
00e7cc2c mov byte ptr [esi] bl
00e7cc2e mov edi 0x1185e00
00e7cc33 mov dword ptr [ebp - 4] ebx
00e7cc36 push edi
00e7cc37 call 0xe545c3
00e7cc3c pop ecx
00e7cc3d push eax
00e7cc3e push edi
00e7cc3f mov ecx esi
00e7cc41 call 0xdf21d8
00e7cc46 mov dword ptr [esi + 0x18] ebx
00e7cc49 mov eax esi
00e7cc4b call 0xe539be
00e7cc50 ret
```

## Acceptance
The per-RVA result in [acceptance-t459.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t459.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-459` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
