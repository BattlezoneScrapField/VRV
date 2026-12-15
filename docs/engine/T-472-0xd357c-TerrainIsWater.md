# TerrainIsWater (0xd357c)

- Ticket: T-472
- RVA: `0xd357c` / VA: `0xeb357c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 27 instructions
- Body SHA256: `580cb4ff42cf39f663a84834ae19be09644d137bee9c00ec58b823dc10c3158b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xd357c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd357c.txt`

<!-- procedure-contracts: 0xd357c -->

## Observed static contract
- Direct callees observed: 0x27098d (FUN_0105098d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movsd:6, mov:4, movss:2, mulss:2, cvtps2pd:2, subsd:2, addsd:2, push:1, sub:1, call:1, shr:1, and:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd
- Stack memory operands: 5
- Image immediates referenced: 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0x105098d

## Supported behavioral claims
A 27-instruction body over 115 retained bytes with 0 observed direct callers. Mnemonic profile: movsd:6, mov:4, movss:2, mulss:2, cvtps2pd:2, subsd:2, addsd:2, push:1, sub:1, call:1, shr:1, and:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x27098d (FUN_0105098d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0xd357c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb357c push ebp
00eb357d mov ebp esp
00eb357f sub esp 0x10
00eb3582 mov eax dword ptr [ebp + 8]
00eb3585 movss xmm0 dword ptr [eax]
00eb3589 mulss xmm0 dword ptr [0x12facd8]
00eb3591 cvtps2pd xmm1 xmm0
00eb3594 movsd xmm0 qword ptr [0x1246530]
00eb359c subsd xmm1 xmm0
00eb35a0 movsd xmm0 qword ptr [0x1246538]
00eb35a8 addsd xmm0 xmm1
00eb35ac movsd qword ptr [ebp - 0x10] xmm0
00eb35b1 movss xmm0 dword ptr [eax + 8]
00eb35b6 mulss xmm0 dword ptr [0x12facd8]
00eb35be mov ecx dword ptr [ebp - 0x10]
00eb35c1 cvtps2pd xmm1 xmm0
00eb35c4 movsd xmm0 qword ptr [0x1246530]
00eb35cc subsd xmm1 xmm0
00eb35d0 movsd xmm0 qword ptr [0x1246538]
00eb35d8 addsd xmm0 xmm1
00eb35dc movsd qword ptr [ebp - 8] xmm0
00eb35e1 mov edx dword ptr [ebp - 8]
00eb35e4 call 0x105098d
00eb35e9 shr eax 1
00eb35eb and al 1
00eb35ed leave
00eb35ee ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
