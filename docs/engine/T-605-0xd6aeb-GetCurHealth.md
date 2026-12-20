# GetCurHealth (0xd6aeb)

- Ticket: T-605
- RVA: `0xd6aeb` / VA: `0xeb6aeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 21 instructions
- Body SHA256: `7a0793365adc403c013a904b80119b12bedf89bdccd8042bb99f2edae304b51c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6aeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6aeb.txt`

<!-- procedure-contracts: 0xd6aeb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, push:3, movsd:3, leave:2, ret:2, call:1, test:1, jne:1, movss:1, cvtps2pd:1, subsd:1, addsd:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6b03, 0x1246530, 0x1246538

## Supported behavioral claims
A 21-instruction body over 69 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:3, movsd:3, leave:2, ret:2, call:1, test:1, jne:1, movss:1, cvtps2pd:1, subsd:1, addsd:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, subsd. These are static observations from the retained linear decode of 0xd6aeb; no runtime behavior is claimed.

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
00eb6aeb push ebp
00eb6aec mov ebp esp
00eb6aee push ecx
00eb6aef push ecx
00eb6af0 mov ecx dword ptr [ebp + 8]
00eb6af3 call 0xdeb37d
00eb6af8 test eax eax
00eb6afa jne 0xeb6b03
00eb6afc mov eax 0xfffffb2e
00eb6b01 leave
00eb6b02 ret
00eb6b03 movss xmm1 dword ptr [eax + 0x560]
00eb6b0b movsd xmm0 qword ptr [0x1246530]
00eb6b13 cvtps2pd xmm1 xmm1
00eb6b16 subsd xmm1 xmm0
00eb6b1a movsd xmm0 qword ptr [0x1246538]
00eb6b22 addsd xmm0 xmm1
00eb6b26 movsd qword ptr [ebp - 8] xmm0
00eb6b2b mov eax dword ptr [ebp - 8]
00eb6b2e leave
00eb6b2f ret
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
