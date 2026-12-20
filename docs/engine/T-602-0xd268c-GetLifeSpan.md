# GetLifeSpan (0xd268c)

- Ticket: T-602
- RVA: `0xd268c` / VA: `0xeb268c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 18 instructions
- Body SHA256: `fd2478824dae8ec94dfe09c643ae768103db3ea3a3b4643e238c7397edfc24d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd268c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd268c.txt`

<!-- procedure-contracts: 0xd268c -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, push:2, fld:2, leave:2, ret:2, call:1, test:1, jne:1, movd:1, cvtdq2ps:1, mulss:1, movss:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb26a4, 0x11fd824

## Supported behavioral claims
A 18-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, fld:2, leave:2, ret:2, call:1, test:1, jne:1, movd:1, cvtdq2ps:1, mulss:1, movss:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd268c; no runtime behavior is claimed.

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
00eb268c push ebp
00eb268d mov ebp esp
00eb268f push ecx
00eb2690 mov ecx dword ptr [ebp + 8]
00eb2693 call 0xdeb37d
00eb2698 test eax eax
00eb269a jne 0xeb26a4
00eb269c fld dword ptr [0x11fd824]
00eb26a2 leave
00eb26a3 ret
00eb26a4 movd xmm0 dword ptr [eax + 0x548]
00eb26ac mov eax dword ptr [0x12a8e18]
00eb26b1 cvtdq2ps xmm0 xmm0
00eb26b4 mulss xmm0 dword ptr [eax + 0xcc]
00eb26bc movss dword ptr [ebp - 4] xmm0
00eb26c1 fld dword ptr [ebp - 4]
00eb26c4 leave
00eb26c5 ret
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
