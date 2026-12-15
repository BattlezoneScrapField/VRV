# `scalar_deleting_destructor' (0x65f28)

- Ticket: T-333
- RVA: `0x65f28` / VA: `0xe45f28`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 19 instructions
- Body SHA256: `1b0e292df86340a5de93109427e3752c1d984d2fbd064d93bbc42b9fdfdac293`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x65f28.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x65f28.txt`

<!-- procedure-contracts: 0x65f28 -->

## Observed static contract
- Direct callees observed: 0xb2b8 (FID_conflict:_Tidy_deallocate), 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x66141 (FUN_00e46126)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, lea:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb2b8, 0xdeb2b8, 0xe45f4d, 0xe52e8d

## Supported behavioral claims
This body a 19-instruction body over 44 retained bytes with 1 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, lea:1, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb2b8 (FID_conflict:_Tidy_deallocate), 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x66141 (FUN_00e46126). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x65f28; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e45f28 push ebp
00e45f29 mov ebp esp
00e45f2b push esi
00e45f2c mov esi ecx
00e45f2e lea ecx [esi + 0x1c]
00e45f31 call 0xdeb2b8
00e45f36 mov ecx esi
00e45f38 call 0xdeb2b8
00e45f3d test byte ptr [ebp + 8] 1
00e45f41 je 0xe45f4d
00e45f43 push 0x38
00e45f45 push esi
00e45f46 call 0xe52e8d
00e45f4b pop ecx
00e45f4c pop ecx
00e45f4d mov eax esi
00e45f4f pop esi
00e45f50 pop ebp
00e45f51 ret 4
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
