# FUN_00e9c3af (0xbc3af)

- Ticket: T-338
- RVA: `0xbc3af` / VA: `0xe9c3af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 18 instructions
- Body SHA256: `de999fb430b1708a7b56bf646357b57575f76e01bef14deb014f126389ba8690`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbc3af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbc3af.txt`

<!-- procedure-contracts: 0xbc3af -->

## Observed static contract
- Direct callees observed: 0x156c38 (FUN_00f36c38)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9c3d8, 0xe9c3cf, 0xf36c38

## Supported behavioral claims
This body a 18-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:2, pop:2, push:1, test:1, je:1, cmp:1, jne:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x156c38 (FUN_00f36c38). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbc3af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e9c3af push esi
00e9c3b0 mov esi ecx
00e9c3b2 mov ecx dword ptr [esi + 0x38]
00e9c3b5 mov eax dword ptr [ecx]
00e9c3b7 call dword ptr [eax + 0x18]
00e9c3ba test al al
00e9c3bc je 0xe9c3d8
00e9c3be mov ecx dword ptr [esi + 0x34]
00e9c3c1 cmp dword ptr [ecx + 0x440] 0x1f
00e9c3c8 jne 0xe9c3cf
00e9c3ca call 0xf36c38
00e9c3cf mov dword ptr [esi + 0x24] 3
00e9c3d6 pop esi
00e9c3d7 ret
00e9c3d8 mov ecx dword ptr [esi + 0x38]
00e9c3db pop esi
00e9c3dc mov eax dword ptr [ecx]
00e9c3de jmp dword ptr [eax + 0x1c]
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
