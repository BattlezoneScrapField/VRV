# ClearThrust (0xd57e4)

- Ticket: T-604
- RVA: `0xd57e4` / VA: `0xeb57e4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 19 instructions
- Body SHA256: `58ea6c19938c4444b4647bc217de04a198d7dfa2b2bd84babf879e3ca3fc3cf5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd57e4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd57e4.txt`

<!-- procedure-contracts: 0xd57e4 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, and:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb5819, 0xeb5819

## Supported behavioral claims
A 19-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, and:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd57e4; no runtime behavior is claimed.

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
00eb57e4 push ebp
00eb57e5 mov ebp esp
00eb57e7 mov ecx dword ptr [ebp + 8]
00eb57ea push esi
00eb57eb call 0xdeb37d
00eb57f0 mov esi eax
00eb57f2 test esi esi
00eb57f4 je 0xeb5819
00eb57f6 mov edx dword ptr [esi]
00eb57f8 mov ecx esi
00eb57fa call dword ptr [edx + 0xcc]
00eb5800 test al al
00eb5802 je 0xeb5819
00eb5804 and dword ptr [esi + 0x71c] 0
00eb580b and dword ptr [esi + 0x718] 0
00eb5812 mov byte ptr [esi + 0x720] 0
00eb5819 pop esi
00eb581a pop ebp
00eb581b ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
