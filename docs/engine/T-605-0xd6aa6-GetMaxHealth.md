# GetMaxHealth (0xd6aa6)

- Ticket: T-605
- RVA: `0xd6aa6` / VA: `0xeb6aa6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 21 instructions
- Body SHA256: `6f8ffb80ddc08c4f94061c794c7a945078647e5a0678076d9f55b28a13b1c45b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6aa6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6aa6.txt`

<!-- procedure-contracts: 0xd6aa6 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, push:3, movsd:3, leave:2, ret:2, call:1, test:1, jne:1, movss:1, cvtps2pd:1, subsd:1, addsd:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6abe, 0x1246530, 0x1246538

## Supported behavioral claims
A 21-instruction body over 69 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:3, movsd:3, leave:2, ret:2, call:1, test:1, jne:1, movss:1, cvtps2pd:1, subsd:1, addsd:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd. These are static observations from the retained linear decode of 0xd6aa6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb6aa6 push ebp
00eb6aa7 mov ebp esp
00eb6aa9 push ecx
00eb6aaa push ecx
00eb6aab mov ecx dword ptr [ebp + 8]
00eb6aae call 0xdeb37d
00eb6ab3 test eax eax
00eb6ab5 jne 0xeb6abe
00eb6ab7 mov eax 0xfffffb2e
00eb6abc leave
00eb6abd ret
00eb6abe movss xmm1 dword ptr [eax + 0x564]
00eb6ac6 movsd xmm0 qword ptr [0x1246530]
00eb6ace cvtps2pd xmm1 xmm1
00eb6ad1 subsd xmm1 xmm0
00eb6ad5 movsd xmm0 qword ptr [0x1246538]
00eb6add addsd xmm0 xmm1
00eb6ae1 movsd qword ptr [ebp - 8] xmm0
00eb6ae6 mov eax dword ptr [ebp - 8]
00eb6ae9 leave
00eb6aea ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
