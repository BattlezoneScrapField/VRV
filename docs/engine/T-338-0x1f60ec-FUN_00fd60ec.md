# FUN_00fd60ec (0x1f60ec)

- Ticket: T-338
- RVA: `0x1f60ec` / VA: `0xfd60ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `10f31d9234100479af270d06e86df3c9bb13177cf5c5993c72b5df6c7638f7f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1f60ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f60ec.txt`

<!-- procedure-contracts: 0x1f60ec -->

## Observed static contract
- Direct callees observed: 0x204640 (FUN_00fe4640)
- Direct callers observed (1 total): 0x1f71ae (FUN_00fd7189)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfe4640

## Supported behavioral claims
This body a 20-instruction body over 48 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x204640 (FUN_00fe4640). Direct callers (sample): 0x1f71ae (FUN_00fd7189). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f60ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00fd60ec push ebp
00fd60ed mov ebp esp
00fd60ef push esi
00fd60f0 mov esi dword ptr [ebp + 8]
00fd60f3 push edi
00fd60f4 mov edi ecx
00fd60f6 mov ecx esi
00fd60f8 push 0x1185e00
00fd60fd mov edx dword ptr [esi]
00fd60ff push 4
00fd6101 lea eax [edi + 0x4c8]
00fd6107 push eax
00fd6108 call dword ptr [edx + 0xb4]
00fd610e push esi
00fd610f mov ecx edi
00fd6111 call 0xfe4640
00fd6116 pop edi
00fd6117 pop esi
00fd6118 pop ebp
00fd6119 ret 4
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
