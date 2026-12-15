# FUN_00f0f5cd (0x12f5cd)

- Ticket: T-442
- RVA: `0x12f5cd` / VA: `0xf0f5cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 44 instructions
- Body SHA256: `557c7489b9619fc826dd56d61d16e22fe942bf345dd3cdb6f3f3040a6e452d6a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-442-0x12f5cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12f5cd.txt`

<!-- procedure-contracts: 0x12f5cd -->

## Observed static contract
- Direct callees observed: 0xca48 (FUN_00deca48)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:5, test:4, je:4, jne:4, pop:4, cmp:3, call:3, sub:1, xorps:1, comiss:1, jb:1
- SSE/FPU mnemonics: comiss
- Stack memory operands: 1
- Image immediates referenced: 0xf0f633, 0xf0f633, 0xf0f633, 0xf0f633, 0xf0f633, 0xf0f633, 0xf0f633, 0xdeca48

## Supported behavioral claims
This body a 44-instruction body over 110 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, push:5, test:4, je:4, jne:4, pop:4, cmp:3, call:3, sub:1, xorps:1, comiss:1, jb:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xca48 (FUN_00deca48). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss. These are static observations from the retained linear decode of 0x12f5cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00f0f5cd push ebp
00f0f5ce mov ebp esp
00f0f5d0 push esi
00f0f5d1 mov esi dword ptr [ebp + 8]
00f0f5d4 push edi
00f0f5d5 mov edi ecx
00f0f5d7 test esi esi
00f0f5d9 je 0xf0f633
00f0f5db mov eax dword ptr [edi + 0x528]
00f0f5e1 sub eax 1
00f0f5e4 jne 0xf0f633
00f0f5e6 cmp esi edi
00f0f5e8 je 0xf0f633
00f0f5ea mov eax dword ptr [esi + 0x2ec]
00f0f5f0 cmp eax 0xa
00f0f5f3 je 0xf0f633
00f0f5f5 cmp eax 0xb
00f0f5f8 je 0xf0f633
00f0f5fa mov eax dword ptr [esi]
00f0f5fc mov ecx esi
00f0f5fe call dword ptr [eax + 0xd8]
00f0f604 test al al
00f0f606 jne 0xf0f633
00f0f608 mov eax dword ptr [esi]
00f0f60a mov ecx esi
00f0f60c call dword ptr [eax + 0xdc]
00f0f612 test al al
00f0f614 jne 0xf0f633
00f0f616 push esi
00f0f617 mov ecx edi
00f0f619 call 0xdeca48
00f0f61e test al al
```

## Acceptance
The per-RVA result in [acceptance-t442.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t442.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-442` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
