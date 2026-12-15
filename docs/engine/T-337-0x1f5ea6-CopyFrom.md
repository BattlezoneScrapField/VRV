# CopyFrom (0x1f5ea6)

- Ticket: T-337
- RVA: `0x1f5ea6` / VA: `0xfd5ea6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 24 instructions
- Body SHA256: `bf0cfb7bbdd5db21bf32b595dd4a965d633dddbacf16e165e3c902080bae68e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1f5ea6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f5ea6.txt`

<!-- procedure-contracts: 0x1f5ea6 -->

## Observed static contract
- Direct callees observed: 0x2046b8 (FUN_00fe46b8)
- Direct callers observed (2 total): 0x1f7144 (FUN_00fd7139), 0x1fe98e (FUN_00fde980)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfe46b8

## Supported behavioral claims
This body a 24-instruction body over 94 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2046b8 (FUN_00fe46b8). Direct callers (sample): 0x1f7144 (FUN_00fd7139), 0x1fe98e (FUN_00fde980). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f5ea6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00fd5ea6 push ebp
00fd5ea7 mov ebp esp
00fd5ea9 push esi
00fd5eaa mov esi dword ptr [ebp + 8]
00fd5ead push edi
00fd5eae push esi
00fd5eaf mov edi ecx
00fd5eb1 call 0xfe46b8
00fd5eb6 mov eax dword ptr [esi + 0x4b0]
00fd5ebc mov dword ptr [edi + 0x4b0] eax
00fd5ec2 mov eax dword ptr [esi + 0x4b4]
00fd5ec8 mov dword ptr [edi + 0x4b4] eax
00fd5ece mov eax dword ptr [esi + 0x4b8]
00fd5ed4 mov dword ptr [edi + 0x4b8] eax
00fd5eda mov eax dword ptr [esi + 0x4bc]
00fd5ee0 mov dword ptr [edi + 0x4bc] eax
00fd5ee6 mov eax dword ptr [esi + 0x4c0]
00fd5eec mov dword ptr [edi + 0x4c0] eax
00fd5ef2 mov eax dword ptr [esi + 0x4c4]
00fd5ef8 mov dword ptr [edi + 0x4c4] eax
00fd5efe pop edi
00fd5eff pop esi
00fd5f00 pop ebp
00fd5f01 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
