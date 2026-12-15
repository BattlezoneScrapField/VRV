# FUN_010ffef0 (0x31fef0)

- Ticket: T-491
- RVA: `0x31fef0` / VA: `0x10ffef0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 18 instructions
- Body SHA256: `c631dfb174adc3a8617675f95dce038f96b0fce30ecc1732a5818f8b6fb2a72e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-491-0x31fef0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31fef0.txt`

<!-- procedure-contracts: 0x31fef0 -->

## Observed static contract
- Direct callees observed: 0x69539 (FUN_00e49539)
- Direct callers observed (6 total): 0x31615c (FUN_010f612e), 0x3161bd (FUN_010f6166), 0x317d9e (FUN_010f7d6e), 0x31f202 (FUN_010fea33), 0x323afa (FUN_01103acb), 0x32a3ee (FUN_0110a37d)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, call:3, pop:2, jmp:1, test:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10ffefe, 0xe49539, 0x10ffef8

## Supported behavioral claims
A 18-instruction body over 38 retained bytes with 6 observed direct callers. Mnemonic profile: mov:6, push:3, call:3, pop:2, jmp:1, test:1, jne:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x69539 (FUN_00e49539). Direct callers (sample): 0x31615c (FUN_010f612e), 0x3161bd (FUN_010f6166), 0x317d9e (FUN_010f7d6e), 0x31f202 (FUN_010fea33), 0x323afa (FUN_01103acb), 0x32a3ee (FUN_0110a37d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31fef0; no runtime behavior is claimed.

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
010ffef0 push ebp
010ffef1 mov ebp esp
010ffef3 push esi
010ffef4 mov esi ecx
010ffef6 jmp 0x10ffefe
010ffef8 mov edx dword ptr [esi]
010ffefa push eax
010ffefb call dword ptr [edx + 0x24]
010ffefe mov ecx dword ptr [ebp + 8]
010fff01 call 0xe49539
010fff06 mov ecx esi
010fff08 test eax eax
010fff0a jne 0x10ffef8
010fff0c mov eax dword ptr [esi]
010fff0e call dword ptr [eax + 0x28]
010fff11 pop esi
010fff12 pop ebp
010fff13 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t491.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t491.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-491` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
