# AddPower (0xd3107)

- Ticket: T-604
- RVA: `0xd3107` / VA: `0xeb3107`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 24 instructions
- Body SHA256: `8d8353e9c573846bcf56e15547309b177b4ab66a320717ffcbf99920b075279a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3107.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3107.txt`

<!-- procedure-contracts: 0xd3107 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 3}`
- Mnemonic profile: mov:7, pop:3, ret:3, cmp:2, xor:2, push:1, ja:1, jmp:1, test:1, je:1, add:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb311b, 0xeb311d, 0xeb3139, 0xeb3134

## Supported behavioral claims
A 24-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, pop:3, ret:3, cmp:2, xor:2, push:1, ja:1, jmp:1, test:1, je:1, add:1, jle:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 3}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3107; no runtime behavior is claimed.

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
00eb3107 push ebp
00eb3108 mov ebp esp
00eb310a mov ecx dword ptr [ebp + 8]
00eb310d cmp ecx 0xf
00eb3110 ja 0xeb311b
00eb3112 mov ecx dword ptr [ecx*4 + 0x126d940]
00eb3119 jmp 0xeb311d
00eb311b xor ecx ecx
00eb311d test ecx ecx
00eb311f je 0xeb3139
00eb3121 mov eax dword ptr [ebp + 0xc]
00eb3124 add dword ptr [ecx + 8] eax
00eb3127 mov eax dword ptr [ecx + 0xc]
00eb312a cmp dword ptr [ecx + 8] eax
00eb312d jle 0xeb3134
00eb312f mov dword ptr [ecx + 8] eax
00eb3132 pop ebp
00eb3133 ret
00eb3134 mov eax dword ptr [ecx + 8]
00eb3137 pop ebp
00eb3138 ret
00eb3139 xor eax eax
00eb313b pop ebp
00eb313c ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
