# FUN_00f1bab6 (0x13bab6)

- Ticket: T-540
- RVA: `0x13bab6` / VA: `0xf1bab6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 21 instructions
- Body SHA256: `88dab454c0dd36fa44c360f7911396ba9de0879e54d2c8bacc6622d3335c0dd7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-540-0x13bab6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13bab6.txt`

<!-- procedure-contracts: 0x13bab6 -->

## Observed static contract
- Direct callees observed: 0x1d397f (FUN_00fb397f)
- Direct callers observed (3 total): 0x1403f4 (FUN_00f20282), 0x15e934 (FUN_00f3db65), 0x15f6ff (FUN_00f3db65)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: cmp:4, mov:4, je:3, xor:2, test:1, call:1, jmp:1, jne:1, inc:1, movzx:1, cmovne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf1bafa, 0xf1badd, 0xf1bafa, 0xfb397f, 0xf1bafa, 0xf1bafa

## Supported behavioral claims
A 21-instruction body over 71 retained bytes with 3 observed direct callers. Mnemonic profile: cmp:4, mov:4, je:3, xor:2, test:1, call:1, jmp:1, jne:1, inc:1, movzx:1, cmovne:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1d397f (FUN_00fb397f). Direct callers (sample): 0x1403f4 (FUN_00f20282), 0x15e934 (FUN_00f3db65), 0x15f6ff (FUN_00f3db65). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13bab6; no runtime behavior is claimed.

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
00f1bab6 xor dl dl
00f1bab8 test byte ptr [ecx + 0x2e8] 0xc0
00f1babf je 0xf1bafa
00f1bac1 cmp byte ptr [0x129aa0e] dl
00f1bac7 je 0xf1badd
00f1bac9 mov ecx dword ptr [ecx + 0x420]
00f1bacf cmp ecx -1
00f1bad2 je 0xf1bafa
00f1bad4 call 0xfb397f
00f1bad9 mov dl al
00f1badb jmp 0xf1bafa
00f1badd cmp ecx dword ptr [0x126d8c8]
00f1bae3 jne 0xf1bafa
00f1bae5 mov eax dword ptr [0x12a2ec0]
00f1baea xor ecx ecx
00f1baec inc ecx
00f1baed movzx edx dl
00f1baf0 cmp byte ptr [eax + 0xbb] 0
00f1baf7 cmovne edx ecx
00f1bafa mov al dl
00f1bafc ret
```

## Acceptance
The per-RVA result in [acceptance-t540.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t540.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-540` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
