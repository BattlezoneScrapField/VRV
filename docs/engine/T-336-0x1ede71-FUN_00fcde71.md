# FUN_00fcde71 (0x1ede71)

- Ticket: T-336
- RVA: `0x1ede71` / VA: `0xfcde71`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 150 bytes, decoded 150 bytes, 56 instructions
- Body SHA256: `5cd24ab3a4b99da7e08723171a447dcf037d1027075fae2ed8da90adf7d0f08c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1ede71.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ede71.txt`

<!-- procedure-contracts: 0x1ede71 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x74575 (memcpy), 0x72ea4 (free)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:14, push:9, pop:6, cmp:4, je:3, jb:3, call:3, xor:2, test:2, inc:2, lea:1, mul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcde90, 0xfcdf04, 0xfcde86, 0xfcdefb, 0xfcdea7, 0xe52e9b, 0xfcdee2, 0xe54575

## Supported behavioral claims
This body a 56-instruction body over 150 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:9, pop:6, cmp:4, je:3, jb:3, call:3, xor:2. Branch census: {"calls_direct": 3, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x74575 (memcpy), 0x72ea4 (free). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ede71; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00fcde71 mov eax dword ptr [0x12a23c0]
00fcde76 xor edx edx
00fcde78 push esi
00fcde79 mov esi dword ptr [0x12a23c8]
00fcde7f push edi
00fcde80 mov edi ecx
00fcde82 test eax eax
00fcde84 je 0xfcde90
00fcde86 cmp edi dword ptr [esi + edx*4]
00fcde89 je 0xfcdf04
00fcde8b inc edx
00fcde8c cmp edx eax
00fcde8e jb 0xfcde86
00fcde90 mov ecx dword ptr [0x12a23c4]
00fcde96 cmp eax ecx
00fcde98 jb 0xfcdefb
00fcde9a mov eax 0x80
00fcde9f cmp ecx 0x20
00fcdea2 jb 0xfcdea7
00fcdea4 lea eax [ecx + ecx]
00fcdea7 push ebx
00fcdea8 xor ecx ecx
00fcdeaa mov dword ptr [0x12a23c4] eax
00fcdeaf push 4
00fcdeb1 pop edx
00fcdeb2 mul edx
00fcdeb4 seto cl
00fcdeb7 neg ecx
00fcdeb9 or ecx eax
00fcdebb push ecx
00fcdebc call 0xe52e9b
00fcdec1 mov ebx dword ptr [0x12a23c8]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
