# FUN_00ece6c6 (0xee6c6)

- Ticket: T-336
- RVA: `0xee6c6` / VA: `0xece6c6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 30 instructions
- Body SHA256: `6e4da6028d3e87cc0c1c56f6cae0e90c8a2098a6a1b7971270e52f52791cf04e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xee6c6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee6c6.txt`

<!-- procedure-contracts: 0xee6c6 -->

## Observed static contract
- Direct callees observed: 0xedfc6 (FUN_00ecdfc6), 0x72ea4 (free)
- Direct callers observed (1 total): 0xedf1d (FUN_00ecdefe)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:6, pop:5, mov:3, call:3, add:3, je:2, sub:2, and:2, cmp:1, test:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecdfc6, 0xece6ee, 0xe52ea4, 0xece706, 0xece6f7

## Supported behavioral claims
This body a 30-instruction body over 75 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, pop:5, mov:3, call:3, add:3, je:2, sub:2, and:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xedfc6 (FUN_00ecdfc6), 0x72ea4 (free). Direct callers (sample): 0xedf1d (FUN_00ecdefe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xee6c6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00ece6c6 push esi
00ece6c7 push edi
00ece6c8 mov esi ecx
00ece6ca call 0xecdfc6
00ece6cf cmp dword ptr [esi + 4] 0
00ece6d3 je 0xece6ee
00ece6d5 push dword ptr [esi + 4]
00ece6d8 call 0xe52ea4
00ece6dd pop ecx
00ece6de push -0x10
00ece6e0 pop eax
00ece6e1 sub eax dword ptr [esi + 8]
00ece6e4 add dword ptr [0x126ac10] eax
00ece6ea and dword ptr [esi + 4] 0
00ece6ee push 3
00ece6f0 add esi 0xb4
00ece6f6 pop edi
00ece6f7 mov ecx dword ptr [esi]
00ece6f9 test ecx ecx
00ece6fb je 0xece706
00ece6fd mov eax dword ptr [ecx]
00ece6ff push 1
00ece701 call dword ptr [eax]
00ece703 and dword ptr [esi] 0
00ece706 add esi 4
00ece709 sub edi 1
00ece70c jne 0xece6f7
00ece70e pop edi
00ece70f pop esi
00ece710 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
