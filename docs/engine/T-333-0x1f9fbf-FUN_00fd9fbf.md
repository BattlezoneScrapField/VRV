# FUN_00fd9fbf (0x1f9fbf)

- Ticket: T-333
- RVA: `0x1f9fbf` / VA: `0xfd9fbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 22 instructions
- Body SHA256: `9d32047ffeca9ca2a5777ae91d259c8a17c664bae86b4cb35632b825c8b82c4e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1f9fbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f9fbf.txt`

<!-- procedure-contracts: 0x1f9fbf -->

## Observed static contract
- Direct callees observed: 0x156b4d (FUN_00f36b4d), 0x20145d (FUN_00fe145d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:5, pop:3, cmp:2, jne:2, call:2, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfd9fd8, 0xfd9ff2, 0xf36b4d, 0xfe145d

## Supported behavioral claims
This body a 22-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, pop:3, cmp:2, jne:2, call:2, and:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156b4d (FUN_00f36b4d), 0x20145d (FUN_00fe145d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f9fbf; no runtime behavior is claimed.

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
00fd9fbf push ebp
00fd9fc0 mov ebp esp
00fd9fc2 push esi
00fd9fc3 push edi
00fd9fc4 mov edi dword ptr [ebp + 8]
00fd9fc7 mov esi ecx
00fd9fc9 cmp byte ptr [edi + 0x22] 0
00fd9fcd jne 0xfd9fd8
00fd9fcf cmp dword ptr [esi + 0x430] 0
00fd9fd6 jne 0xfd9ff2
00fd9fd8 mov eax dword ptr [esi + 0x430]
00fd9fde push 1
00fd9fe0 and dword ptr [eax + 0x2e8] 0xffffffef
00fd9fe7 mov ecx dword ptr [esi + 0x430]
00fd9fed call 0xf36b4d
00fd9ff2 push edi
00fd9ff3 mov ecx esi
00fd9ff5 call 0xfe145d
00fd9ffa pop edi
00fd9ffb pop esi
00fd9ffc pop ebp
00fd9ffd ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
