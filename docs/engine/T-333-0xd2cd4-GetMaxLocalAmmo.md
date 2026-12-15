# GetMaxLocalAmmo (0xd2cd4)

- Ticket: T-333
- RVA: `0xd2cd4` / VA: `0xeb2cd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 24 instructions
- Body SHA256: `28e8f01158252c9159102f331b8ed8d7cc3e65a20597fbfab824f8d026511991`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd2cd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2cd4.txt`

<!-- procedure-contracts: 0xd2cd4 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "returns": 2}`
- Mnemonic profile: mov:4, test:4, je:4, push:2, call:2, pop:2, ret:2, cmp:1, ja:1, fld:1, fldz:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb2d11, 0xeb2d11, 0xf36c88, 0xeb2d11, 0xeb2d11, 0xf14818, 0xeb2d11

## Supported behavioral claims
This body a 24-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, test:4, je:4, push:2, call:2, pop:2, ret:2, cmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x134818 (FUN_00f14818). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2cd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eb2cd4 push ebp
00eb2cd5 mov ebp esp
00eb2cd7 mov ecx dword ptr [ebp + 8]
00eb2cda test ecx ecx
00eb2cdc je 0xeb2d11
00eb2cde cmp dword ptr [ebp + 0xc] 4
00eb2ce2 ja 0xeb2d11
00eb2ce4 call 0xf36c88
00eb2ce9 test eax eax
00eb2ceb je 0xeb2d11
00eb2ced mov ecx dword ptr [eax + 0x4b8]
00eb2cf3 test ecx ecx
00eb2cf5 je 0xeb2d11
00eb2cf7 push dword ptr [ebp + 0xc]
00eb2cfa call 0xf14818
00eb2cff test eax eax
00eb2d01 je 0xeb2d11
00eb2d03 mov eax dword ptr [eax + 0x4a0]
00eb2d09 fld dword ptr [eax + 0x6ac]
00eb2d0f pop ebp
00eb2d10 ret
00eb2d11 fldz
00eb2d13 pop ebp
00eb2d14 ret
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
