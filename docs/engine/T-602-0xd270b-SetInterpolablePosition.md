# SetInterpolablePosition (0xd270b)

- Ticket: T-602
- RVA: `0xd270b` / VA: `0xeb270b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 21 instructions
- Body SHA256: `85474ec07534efb99096fba0ead2a96ba5cbba6efa721ef4c160620c02d8338e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd270b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd270b.txt`

<!-- procedure-contracts: 0xd270b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x2b7900 (FUN_01097900), 0x2b7a40 (FUN_01097a40)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:5, push:4, call:3, je:3, cmp:2, pop:2, test:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb273d, 0xeb272d, 0x1097900, 0xeb273d, 0x1097a40

## Supported behavioral claims
A 21-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, call:3, je:3, cmp:2, pop:2, test:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x2b7900 (FUN_01097900), 0x2b7a40 (FUN_01097a40). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd270b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb270b push ebp
00eb270c mov ebp esp
00eb270e mov ecx dword ptr [ebp + 8]
00eb2711 push esi
00eb2712 call 0xdeb37d
00eb2717 mov esi eax
00eb2719 test esi esi
00eb271b je 0xeb273d
00eb271d cmp dword ptr [ebp + 0xc] 0
00eb2721 je 0xeb272d
00eb2723 push dword ptr [ebp + 0xc]
00eb2726 mov ecx esi
00eb2728 call 0x1097900
00eb272d cmp dword ptr [ebp + 0x10] 0
00eb2731 je 0xeb273d
00eb2733 push dword ptr [ebp + 0x10]
00eb2736 mov ecx esi
00eb2738 call 0x1097a40
00eb273d pop esi
00eb273e pop ebp
00eb273f ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
