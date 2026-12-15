# FUN_00dee6ce (0xe6ce)

- Ticket: T-488
- RVA: `0xe6ce` / VA: `0xdee6ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 17 instructions
- Body SHA256: `336c8e1ad8ffd047c9ad7b9393691fcfd0b25128b430651339b21e9b2ded40ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-488-0xe6ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe6ce.txt`

<!-- procedure-contracts: 0xe6ce -->

## Observed static contract
- Direct callees observed: 0x1a4dd6 (FUN_00f84dd6), 0x1a4e03 (FUN_00f84e03)
- Direct callers observed (17 total): 0xb8ea2 (FUN_00e98d05), 0xba135 (FUN_00e99ddd), 0xbec3d (FUN_00e9eadb), 0xea335 (FUN_00eca2ab), 0x130712 (FUN_00f10639), 0x13320c (FUN_00f131f1), 0x139cb1 (FUN_00f19959), 0x13a8fc (FUN_00f1a75f)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, test:2, pop:2, jns:1, or:1, cmovns:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf84dd6, 0xdee6f0, 0xf84e03

## Supported behavioral claims
A 17-instruction body over 37 retained bytes with 17 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, test:2, pop:2, jns:1, or:1, cmovns:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1a4dd6 (FUN_00f84dd6), 0x1a4e03 (FUN_00f84e03). Direct callers (sample): 0xb8ea2 (FUN_00e98d05), 0xba135 (FUN_00e99ddd), 0xbec3d (FUN_00e9eadb), 0xea335 (FUN_00eca2ab), 0x130712 (FUN_00f10639), 0x13320c (FUN_00f131f1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe6ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00dee6ce push esi
00dee6cf push edi
00dee6d0 mov edi edx
00dee6d2 mov esi ecx
00dee6d4 call 0xf84dd6
00dee6d9 test eax eax
00dee6db jns 0xdee6f0
00dee6dd mov edx edi
00dee6df mov ecx esi
00dee6e1 call 0xf84e03
00dee6e6 or ecx 0xffffffff
00dee6e9 test eax eax
00dee6eb cmovns ecx eax
00dee6ee mov eax ecx
00dee6f0 pop edi
00dee6f1 pop esi
00dee6f2 ret
```

## Acceptance
The per-RVA result in [acceptance-t488.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t488.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-488` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
