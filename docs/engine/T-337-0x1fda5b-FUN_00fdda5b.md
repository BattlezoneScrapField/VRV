# FUN_00fdda5b (0x1fda5b)

- Ticket: T-337
- RVA: `0x1fda5b` / VA: `0xfdda5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 17 instructions
- Body SHA256: `092d18f694f075018586f9792d57678415f10c6804d7f311c2a2fc264e0fedfb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1fda5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fda5b.txt`

<!-- procedure-contracts: 0x1fda5b -->

## Observed static contract
- Direct callees observed: 0x1f70a4 (FUN_00fd70a4)
- Direct callers observed (1 total): 0x1ff218 (FUN_00fdf201)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfd70a4, 0x11b8bc4

## Supported behavioral claims
This body a 17-instruction body over 55 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:6, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f70a4 (FUN_00fd70a4). Direct callers (sample): 0x1ff218 (FUN_00fdf201). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fda5b; no runtime behavior is claimed.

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
00fdda5b push ebp
00fdda5c mov ebp esp
00fdda5e push ecx
00fdda5f push esi
00fdda60 push ecx
00fdda61 push dword ptr [ebp + 0xc]
00fdda64 mov esi ecx
00fdda66 push dword ptr [ebp + 8]
00fdda69 mov dword ptr [ebp - 4] esi
00fdda6c call 0xfd70a4
00fdda71 mov dword ptr [esi] 0x11b8bc4
00fdda77 mov eax esi
00fdda79 mov dword ptr [esi + 0x6b4] 0x42c80000
00fdda83 mov dword ptr [esi + 0x730] 0x3f800000
00fdda8d pop esi
00fdda8e leave
00fdda8f ret 0xc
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
