# GetEjectRatio (0xd2143)

- Ticket: T-602
- RVA: `0xd2143` / VA: `0xeb2143`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 20 instructions
- Body SHA256: `180f625412177c53f4a1b0bc10307c645cb6245000ec0dfc253eebba2571ff3b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2143.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2143.txt`

<!-- procedure-contracts: 0xd2143 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, fld:2, pop:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb2171, 0xeb2171, 0xeb2177, 0x11fd824

## Supported behavioral claims
A 20-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, fld:2, pop:2, jmp:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2143; no runtime behavior is claimed.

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
00eb2143 push ebp
00eb2144 mov ebp esp
00eb2146 mov ecx dword ptr [ebp + 8]
00eb2149 push esi
00eb214a call 0xdeb37d
00eb214f mov esi eax
00eb2151 test esi esi
00eb2153 je 0xeb2171
00eb2155 mov edx dword ptr [esi]
00eb2157 mov ecx esi
00eb2159 call dword ptr [edx + 0xcc]
00eb215f test al al
00eb2161 je 0xeb2171
00eb2163 mov eax dword ptr [esi + 0x478]
00eb2169 fld dword ptr [eax + 0x2fc8]
00eb216f jmp 0xeb2177
00eb2171 fld dword ptr [0x11fd824]
00eb2177 pop esi
00eb2178 pop ebp
00eb2179 ret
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
