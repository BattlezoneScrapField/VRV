# CopyFrom (0x222f6f)

- Ticket: T-338
- RVA: `0x222f6f` / VA: `0x1002f6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `7c213863ba95d296cf6ebfad71cf34881ce11f9e2832bc8c97554340451e24d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x222f6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x222f6f.txt`

<!-- procedure-contracts: 0x222f6f -->

## Observed static contract
- Direct callees observed: 0x1eed32 (FUN_00fced32)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfced32

## Supported behavioral claims
This body a 16-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1eed32 (FUN_00fced32). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x222f6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
01002f6f push ebp
01002f70 mov ebp esp
01002f72 push esi
01002f73 mov esi dword ptr [ebp + 8]
01002f76 push edi
01002f77 push esi
01002f78 mov edi ecx
01002f7a call 0xfced32
01002f7f mov eax dword ptr [esi + 0x160]
01002f85 mov dword ptr [edi + 0x160] eax
01002f8b mov eax dword ptr [esi + 0x164]
01002f91 mov dword ptr [edi + 0x164] eax
01002f97 pop edi
01002f98 pop esi
01002f99 pop ebp
01002f9a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
