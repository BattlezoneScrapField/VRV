# FUN_010dbcd0 (0x2fbcd0)

- Ticket: T-332
- RVA: `0x2fbcd0` / VA: `0x10dbcd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 236 bytes, decoded 236 bytes, 89 instructions
- Body SHA256: `4759531920fefb047b2be054b62d44eff557a285859f08e83bef2dc636bd6337`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2fbcd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fbcd0.txt`

<!-- procedure-contracts: 0x2fbcd0 -->

## Observed static contract
- Direct callees observed: 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 10, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:26, push:24, call:10, lea:8, movzx:5, pop:4, xor:2, cmp:2, add:2, sub:1, jae:1, nop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0x10dbdb6, 0xe7ca7f

## Supported behavioral claims
This body a 89-instruction body over 236 retained bytes with 0 observed direct callers. Mnemonic profile: mov:26, push:24, call:10, lea:8, movzx:5, pop:4, xor:2, cmp:2. Branch census: {"calls_direct": 10, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fbcd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
010dbcd0 push ebp
010dbcd1 mov ebp esp
010dbcd3 sub esp 0xc
010dbcd6 push esi
010dbcd7 push edi
010dbcd8 mov esi ecx
010dbcda mov edi edx
010dbcdc push 4
010dbcde push edi
010dbcdf mov dword ptr [ebp - 0xc] edi
010dbce2 mov ecx dword ptr [esi + 0xc]
010dbce5 call 0xe7ca7f
010dbcea mov ecx dword ptr [esi + 0xc]
010dbced lea eax [edi + 4]
010dbcf0 push 4
010dbcf2 push eax
010dbcf3 call 0xe7ca7f
010dbcf8 movzx eax word ptr [edi + 8]
010dbcfc mov ecx dword ptr [esi + 0xc]
010dbcff mov dword ptr [ebp - 4] eax
010dbd02 lea eax [ebp - 4]
010dbd05 push 4
010dbd07 push eax
010dbd08 call 0xe7ca7f
010dbd0d movzx eax word ptr [edi + 0xa]
010dbd11 mov ecx dword ptr [esi + 0xc]
010dbd14 mov dword ptr [ebp - 4] eax
010dbd17 lea eax [ebp - 4]
010dbd1a push 4
010dbd1c push eax
010dbd1d call 0xe7ca7f
010dbd22 movzx eax word ptr [edi + 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
