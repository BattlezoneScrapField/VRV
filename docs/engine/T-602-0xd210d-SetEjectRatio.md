# SetEjectRatio (0xd210d)

- Ticket: T-602
- RVA: `0xd210d` / VA: `0xeb210d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 19 instructions
- Body SHA256: `47bec5ced64b0d18f4e7543719ed655ecf430002e383020972ecd1757ccd4d62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd210d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd210d.txt`

<!-- procedure-contracts: 0xd210d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, movss:2, pop:2, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb2140, 0xeb2140

## Supported behavioral claims
A 19-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, movss:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd210d; no runtime behavior is claimed.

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
00eb210d push ebp
00eb210e mov ebp esp
00eb2110 mov ecx dword ptr [ebp + 8]
00eb2113 push esi
00eb2114 call 0xdeb37d
00eb2119 mov esi eax
00eb211b test esi esi
00eb211d je 0xeb2140
00eb211f mov edx dword ptr [esi]
00eb2121 mov ecx esi
00eb2123 call dword ptr [edx + 0xcc]
00eb2129 test al al
00eb212b je 0xeb2140
00eb212d mov eax dword ptr [esi + 0x478]
00eb2133 movss xmm0 dword ptr [ebp + 0xc]
00eb2138 movss dword ptr [eax + 0x2fc8] xmm0
00eb2140 pop esi
00eb2141 pop ebp
00eb2142 ret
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
