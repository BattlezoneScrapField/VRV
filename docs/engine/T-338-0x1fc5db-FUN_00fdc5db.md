# FUN_00fdc5db (0x1fc5db)

- Ticket: T-338
- RVA: `0x1fc5db` / VA: `0xfdc5db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `4630327c65d84cba727a3ed237e0648f9ff7a6bad9f4d0fbdf3c538589e9be24`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fc5db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fc5db.txt`

<!-- procedure-contracts: 0x1fc5db -->

## Observed static contract
- Direct callees observed: 0x2046b8 (FUN_00fe46b8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfe46b8

## Supported behavioral claims
This body a 16-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2046b8 (FUN_00fe46b8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fc5db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00fdc5db push ebp
00fdc5dc mov ebp esp
00fdc5de push esi
00fdc5df mov esi dword ptr [ebp + 8]
00fdc5e2 push edi
00fdc5e3 push esi
00fdc5e4 mov edi ecx
00fdc5e6 call 0xfe46b8
00fdc5eb mov al byte ptr [esi + 0x4b0]
00fdc5f1 mov byte ptr [edi + 0x4b0] al
00fdc5f7 mov eax dword ptr [esi + 0x498]
00fdc5fd mov dword ptr [edi + 0x498] eax
00fdc603 pop edi
00fdc604 pop esi
00fdc605 pop ebp
00fdc606 ret 4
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
