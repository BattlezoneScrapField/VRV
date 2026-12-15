# CopyFrom (0x1838b2)

- Ticket: T-337
- RVA: `0x1838b2` / VA: `0xf638b2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `227379048320f4452ff15dd781724f63a5be3684eddbafbdf735032525bb6274`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1838b2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1838b2.txt`

<!-- procedure-contracts: 0x1838b2 -->

## Observed static contract
- Direct callees observed: 0x185447 (FUN_00f65447)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf65447

## Supported behavioral claims
This body a 16-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x185447 (FUN_00f65447). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1838b2; no runtime behavior is claimed.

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
00f638b2 push ebp
00f638b3 mov ebp esp
00f638b5 push esi
00f638b6 mov esi dword ptr [ebp + 8]
00f638b9 push edi
00f638ba push esi
00f638bb mov edi ecx
00f638bd call 0xf65447
00f638c2 mov eax dword ptr [esi + 0x9f0]
00f638c8 mov dword ptr [edi + 0x9f0] eax
00f638ce mov eax dword ptr [esi + 0x9f4]
00f638d4 mov dword ptr [edi + 0x9f4] eax
00f638da pop edi
00f638db pop esi
00f638dc pop ebp
00f638dd ret 4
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
