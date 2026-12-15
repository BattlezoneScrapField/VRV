# FUN_00e4af1e (0x6af1e)

- Ticket: T-328
- RVA: `0x6af1e` / VA: `0xe4af1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 21 instructions
- Body SHA256: `df9f03650668c5610a98448593ca31e9fcf72c4f3bdd7657fbf1ef11e748cfbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x6af1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6af1e.txt`

<!-- procedure-contracts: 0x6af1e -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x65669 (FUN_00e45669), 0x6b165 (FUN_00e4b165), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x64919 (FUN_00e44828)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:12, call:4, push:2, xor:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x111bf70, 0xe539f5, 0xe45669, 0x1135e20, 0xe4b165, 0xe539be

## Supported behavioral claims
This body a 21-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, call:4, push:2, xor:1, lea:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x65669 (FUN_00e45669), 0x6b165 (FUN_00e4b165), 0x739be (__EH_epilog3). Direct callers (sample): 0x64919 (FUN_00e44828). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6af1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e4af1e push 4
00e4af20 mov eax 0x111bf70
00e4af25 call 0xe539f5
00e4af2a mov esi ecx
00e4af2c mov dword ptr [ebp - 0x10] esi
00e4af2f call 0xe45669
00e4af34 push dword ptr [ebp + 0xc]
00e4af37 xor edi edi
00e4af39 mov dword ptr [esi] 0x1135e20
00e4af3f lea ecx [esi + 0x20]
00e4af42 mov dword ptr [ebp - 4] edi
00e4af45 call 0xe4b165
00e4af4a mov eax dword ptr [ebp + 8]
00e4af4d mov dword ptr [esi + 0x3c] edi
00e4af50 mov dword ptr [esi + 0x40] edi
00e4af53 mov dword ptr [esi + 0x44] edi
00e4af56 mov dword ptr [esi + 0x1c] eax
00e4af59 mov eax esi
00e4af5b mov byte ptr [esi + 4] 1
00e4af5f call 0xe539be
00e4af64 ret 8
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
