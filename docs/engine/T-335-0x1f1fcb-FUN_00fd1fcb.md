# FUN_00fd1fcb (0x1f1fcb)

- Ticket: T-335
- RVA: `0x1f1fcb` / VA: `0xfd1fcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 10 instructions
- Body SHA256: `584262eac2e62fd8771201b9cfbdcb6db2c891fd85e2eb124b8f5ff0c1c80ad5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1f1fcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f1fcb.txt`

<!-- procedure-contracts: 0x1f1fcb -->

## Observed static contract
- Direct callees observed: 0x33250b (FUN_0111250b)
- Direct callers observed (21 total): 0xfa19 (FUN_00defa0d), 0x2f8e3 (FUN_00e0f8dd), 0x2fd32 (FUN_00e0fd26), 0x2fd9e (FUN_00e0fd92), 0x2fe0a (FUN_00e0fdfe), 0x2fed6 (FUN_00e0feca), 0x2ff42 (FUN_00e0ff36), 0x2ffa8 (FUN_00e0ff9c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, test:1, je:1, call:1, lea:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b6f94, 0xfd1fe3, 0x111250b, 0xed6a8d

## Supported behavioral claims
This body a 10-instruction body over 33 retained bytes with 21 observed direct callers. Mnemonic profile: mov:3, push:1, test:1, je:1, call:1, lea:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x33250b (FUN_0111250b). Direct callers (sample): 0xfa19 (FUN_00defa0d), 0x2f8e3 (FUN_00e0f8dd), 0x2fd32 (FUN_00e0fd26), 0x2fd9e (FUN_00e0fd92), 0x2fe0a (FUN_00e0fdfe), 0x2fed6 (FUN_00e0feca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f1fcb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00fd1fcb push esi
00fd1fcc mov esi ecx
00fd1fce mov ecx dword ptr [esi + 0x198]
00fd1fd4 mov dword ptr [esi] 0x11b6f94
00fd1fda test ecx ecx
00fd1fdc je 0xfd1fe3
00fd1fde call 0x111250b
00fd1fe3 lea ecx [esi + 0x10]
00fd1fe6 pop esi
00fd1fe7 jmp 0xed6a8d
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
