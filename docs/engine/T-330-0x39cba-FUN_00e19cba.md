# FUN_00e19cba (0x39cba)

- Ticket: T-330
- RVA: `0x39cba` / VA: `0xe19cba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 18 instructions
- Body SHA256: `fce75364de16a9f9c9f595fae839c39d1b75fafc157c827dc988afa8deff5ecd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x39cba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x39cba.txt`

<!-- procedure-contracts: 0x39cba -->

## Observed static contract
- Direct callees observed: 0x73a60 (__EH_prolog3_catch), 0x39d45 (FUN_00e19d45), 0x1204d (FUN_00df204d), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x39a1f (FUN_00e19a00)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:9, call:4, push:2, xor:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111aca8, 0xe53a60, 0xe19d45, 0xdf204d, 0xe539be

## Supported behavioral claims
This body a 18-instruction body over 63 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, call:4, push:2, xor:1, lea:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a60 (__EH_prolog3_catch), 0x39d45 (FUN_00e19d45), 0x1204d (FUN_00df204d), 0x739be (__EH_epilog3). Direct callers (sample): 0x39a1f (FUN_00e19a00). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x39cba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e19cba push 8
00e19cbc mov eax 0x111aca8
00e19cc1 call 0xe53a60
00e19cc6 mov ecx 0x16bb6c8
00e19ccb call 0xe19d45
00e19cd0 push dword ptr [ebp + 8]
00e19cd3 mov esi eax
00e19cd5 xor edx edx
00e19cd7 mov dword ptr [ebp - 4] edx
00e19cda mov dword ptr [ebp - 0x14] esi
00e19cdd mov word ptr [esi + 0xc] dx
00e19ce1 lea ecx [esi + 0x10]
00e19ce4 mov dword ptr [esi + 0x20] edx
00e19ce7 mov dword ptr [esi + 0x24] edx
00e19cea call 0xdf204d
00e19cef mov eax esi
00e19cf1 call 0xe539be
00e19cf6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
