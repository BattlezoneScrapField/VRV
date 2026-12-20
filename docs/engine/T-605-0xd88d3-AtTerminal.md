# AtTerminal (0xd88d3)

- Ticket: T-605
- RVA: `0xd88d3` / VA: `0xeb88d3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 225 bytes, decoded 225 bytes, 65 instructions
- Body SHA256: `2c560abd802299f765cae6bbb9bf85647504ebc55ef0b20405df2a03a0dbc248`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd88d3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd88d3.txt`

<!-- procedure-contracts: 0xd88d3 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xe09d (FUN_00dee09d), 0xd89b4 (FUN_00eb89b4), 0x173982 (FUN_00f53982)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:6, movsd:6, call:5, je:5, test:4, pop:4, cmp:3, movss:2, mulss:2, cvtps2pd:2, subsd:2
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd
- Stack memory operands: 7
- Image immediates referenced: 0xf36c88, 0xeb89a3, 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0xdee09d, 0xeb89a3

## Supported behavioral claims
A 65-instruction body over 225 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:6, movsd:6, call:5, je:5, test:4, pop:4, cmp:3, movss:2, mulss:2, cvtps2pd:2, subsd:2. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xe09d (FUN_00dee09d), 0xd89b4 (FUN_00eb89b4), 0x173982 (FUN_00f53982). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0xd88d3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00eb88d3 push ebp
00eb88d4 mov ebp esp
00eb88d6 and esp 0xfffffff8
00eb88d9 mov ecx dword ptr [ebp + 8]
00eb88dc sub esp 0x14
00eb88df push ebx
00eb88e0 push esi
00eb88e1 push edi
00eb88e2 call 0xf36c88
00eb88e7 mov ebx eax
00eb88e9 test ebx ebx
00eb88eb je 0xeb89a3
00eb88f1 movss xmm0 dword ptr [ebx + 0x80]
00eb88f9 mulss xmm0 dword ptr [0x12facd8]
00eb8901 cvtps2pd xmm1 xmm0
00eb8904 movsd xmm0 qword ptr [0x1246530]
00eb890c subsd xmm1 xmm0
00eb8910 movsd xmm0 qword ptr [0x1246538]
00eb8918 addsd xmm0 xmm1
00eb891c movsd qword ptr [esp + 0x18] xmm0
00eb8922 movss xmm0 dword ptr [ebx + 0x88]
00eb892a mulss xmm0 dword ptr [0x12facd8]
00eb8932 mov ecx dword ptr [esp + 0x18]
00eb8936 cvtps2pd xmm1 xmm0
00eb8939 movsd xmm0 qword ptr [0x1246530]
00eb8941 subsd xmm1 xmm0
00eb8945 movsd xmm0 qword ptr [0x1246538]
00eb894d addsd xmm0 xmm1
00eb8951 movsd qword ptr [esp + 0x10] xmm0
00eb8957 mov edx dword ptr [esp + 0x10]
00eb895b call 0xdee09d
00eb8960 mov edi dword ptr [eax]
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
