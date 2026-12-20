# SetScavengerMaxScrap (0xd427c)

- Ticket: T-604
- RVA: `0xd427c` / VA: `0xeb427c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 36 instructions
- Body SHA256: `47adec455bea4cfb87c2353cb37fcd0cce9eec98301b52f33ad2845783e94ecf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd427c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd427c.txt`

<!-- procedure-contracts: 0xd427c -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:11, cmp:4, test:3, jmp:3, push:2, jne:2, jns:2, xor:2, cmovg:2, pop:2, call:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb42de, 0xeb42bb, 0xeb42a9, 0xeb42b3, 0xeb42dd, 0xeb42dd, 0xeb42cd

## Supported behavioral claims
A 36-instruction body over 100 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, cmp:4, test:3, jmp:3, push:2, jne:2, jns:2, xor:2, cmovg:2, pop:2, call:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd427c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00eb427c push ebp
00eb427d mov ebp esp
00eb427f mov ecx dword ptr [ebp + 8]
00eb4282 call 0xdeb37d
00eb4287 mov edx eax
00eb4289 test edx edx
00eb428b je 0xeb42de
00eb428d mov ecx dword ptr [edx + 0x478]
00eb4293 push esi
00eb4294 mov eax dword ptr [ecx + 0x20]
00eb4297 cmp eax 0x53434156
00eb429c jne 0xeb42bb
00eb429e mov ecx dword ptr [ebp + 0xc]
00eb42a1 test ecx ecx
00eb42a3 jns 0xeb42a9
00eb42a5 xor ecx ecx
00eb42a7 jmp 0xeb42b3
00eb42a9 mov esi 0x3e8
00eb42ae cmp ecx esi
00eb42b0 cmovg ecx esi
00eb42b3 mov dword ptr [edx + 0xa04] ecx
00eb42b9 jmp 0xeb42dd
00eb42bb cmp eax 0x53435648
00eb42c0 jne 0xeb42dd
00eb42c2 mov eax dword ptr [ebp + 0xc]
00eb42c5 test eax eax
00eb42c7 jns 0xeb42cd
00eb42c9 xor eax eax
00eb42cb jmp 0xeb42d7
00eb42cd mov esi 0x3e8
00eb42d2 cmp eax esi
00eb42d4 cmovg eax esi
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
