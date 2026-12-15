# FUN_00f0aa2e (0x12aa2e)

- Ticket: T-336
- RVA: `0x12aa2e` / VA: `0xf0aa2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 95 bytes, decoded 95 bytes, 29 instructions
- Body SHA256: `46f40c363cfbec5b3f50250dbe716c388b5ddb949ba8095f2e67f5ac2ac99e1a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x12aa2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12aa2e.txt`

<!-- procedure-contracts: 0x12aa2e -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x2b7760 (FUN_01097760)
- Direct callers observed (1 total): 0x12badb (FUN_00f0ba96)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:6, call:3, pop:2, test:1, je:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xf0aa88, 0x1097760

## Supported behavioral claims
This body a 29-instruction body over 95 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:6, call:3, pop:2, test:1, je:1, or:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x2b7760 (FUN_01097760). Direct callers (sample): 0x12badb (FUN_00f0ba96). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12aa2e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00f0aa2e push ebp
00f0aa2f mov ebp esp
00f0aa31 mov ecx dword ptr [ecx + 0x894]
00f0aa37 push esi
00f0aa38 call 0xf36c88
00f0aa3d mov esi eax
00f0aa3f test esi esi
00f0aa41 je 0xf0aa88
00f0aa43 mov edx dword ptr [ebp + 8]
00f0aa46 or dword ptr [esi + 0xfc] 5
00f0aa4d push edx
00f0aa4e push edx
00f0aa4f mov ecx dword ptr [edx]
00f0aa51 mov dword ptr [esi + 0x80] ecx
00f0aa57 mov ecx esi
00f0aa59 mov eax dword ptr [edx + 4]
00f0aa5c mov dword ptr [esi + 0x84] eax
00f0aa62 mov eax dword ptr [edx + 8]
00f0aa65 mov dword ptr [esi + 0x88] eax
00f0aa6b mov dword ptr [esi + 0x8c] 0x3f800000
00f0aa75 call 0x1097760
00f0aa7a mov eax dword ptr [esi]
00f0aa7c mov ecx esi
00f0aa7e push 0
00f0aa80 push 0
00f0aa82 call dword ptr [eax + 0x124]
00f0aa88 pop esi
00f0aa89 pop ebp
00f0aa8a ret 4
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
