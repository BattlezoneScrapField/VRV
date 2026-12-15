# `scalar_deleting_destructor' (0x6b19b)

- Ticket: T-333
- RVA: `0x6b19b` / VA: `0xe4b19b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 19 instructions
- Body SHA256: `9f06e7810f316a7ba07aae08f3b65fffc6d3c427c753f1e5f1809a375b59aa69`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x6b19b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6b19b.txt`

<!-- procedure-contracts: 0x6b19b -->

## Observed static contract
- Direct callees observed: 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x65698 (FUN_00e45698), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, lea:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb2b8, 0xe45698, 0xe4b1c0, 0xe52e8d

## Supported behavioral claims
This body a 19-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, lea:1, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb2b8 (FID_conflict:_Tidy_deallocate), 0x65698 (FUN_00e45698), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6b19b; no runtime behavior is claimed.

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
00e4b19b push ebp
00e4b19c mov ebp esp
00e4b19e push esi
00e4b19f mov esi ecx
00e4b1a1 lea ecx [esi + 0x20]
00e4b1a4 call 0xdeb2b8
00e4b1a9 mov ecx esi
00e4b1ab call 0xe45698
00e4b1b0 test byte ptr [ebp + 8] 1
00e4b1b4 je 0xe4b1c0
00e4b1b6 push 0x48
00e4b1b8 push esi
00e4b1b9 call 0xe52e8d
00e4b1be pop ecx
00e4b1bf pop ecx
00e4b1c0 mov eax esi
00e4b1c2 pop esi
00e4b1c3 pop ebp
00e4b1c4 ret 4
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
