# GetPosition (0xd1fec)

- Ticket: T-602
- RVA: `0xd1fec` / VA: `0xeb1fec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 39 instructions
- Body SHA256: `75087373583576437b333c718c35cfa152b743d6fd32fff5a2f8b1310a2aadfc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1fec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1fec.txt`

<!-- procedure-contracts: 0xd1fec -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0xcc6b (FUN_00decc6b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:14, mov:8, push:3, call:2, test:2, jmp:2, jne:1, jns:1, xor:1, dec:1, cmp:1, cmovg:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 8
- Image immediates referenced: 0xe80d22, 0xeb2025, 0xeb206c, 0xeb2030, 0xeb2039, 0xdecc6b

## Supported behavioral claims
A 39-instruction body over 135 retained bytes with 0 observed direct callers. Mnemonic profile: movss:14, mov:8, push:3, call:2, test:2, jmp:2, jne:1, jns:1, xor:1, dec:1, cmp:1, cmovg:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0xcc6b (FUN_00decc6b). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd1fec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00eb1fec push ebp
00eb1fed mov ebp esp
00eb1fef push ecx
00eb1ff0 push ecx
00eb1ff1 mov ecx dword ptr [ebp + 8]
00eb1ff4 call 0xe80d22
00eb1ff9 mov edx eax
00eb1ffb test edx edx
00eb1ffd jne 0xeb2025
00eb1fff mov eax dword ptr [ebp + 0x10]
00eb2002 movss xmm0 dword ptr [0xb6d9b98]
00eb200a movss dword ptr [eax] xmm0
00eb200e movss xmm0 dword ptr [0xb6d9b9c]
00eb2016 movss dword ptr [eax + 4] xmm0
00eb201b movss xmm0 dword ptr [0xb6d9ba0]
00eb2023 jmp 0xeb206c
00eb2025 mov ecx dword ptr [ebp + 0xc]
00eb2028 test ecx ecx
00eb202a jns 0xeb2030
00eb202c xor ecx ecx
00eb202e jmp 0xeb2039
00eb2030 mov eax dword ptr [edx + 8]
00eb2033 dec eax
00eb2034 cmp ecx eax
00eb2036 cmovg ecx eax
00eb2039 mov eax dword ptr [edx + 0xc]
00eb203c movss xmm0 dword ptr [eax + ecx*8]
00eb2041 movss xmm1 dword ptr [eax + ecx*8 + 4]
00eb2047 movss dword ptr [ebp - 4] xmm0
00eb204c movss dword ptr [ebp - 8] xmm1
00eb2051 call 0xdecc6b
00eb2056 mov eax dword ptr [ebp + 0x10]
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
