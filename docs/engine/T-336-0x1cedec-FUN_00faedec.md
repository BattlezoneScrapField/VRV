# FUN_00faedec (0x1cedec)

- Ticket: T-336
- RVA: `0x1cedec` / VA: `0xfaedec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 48 instructions
- Body SHA256: `7a11bead5b264abf08fdfa7c1045437b87651bf49a4537a4c5d4c875b4910bef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1cedec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cedec.txt`

<!-- procedure-contracts: 0x1cedec -->

## Observed static contract
- Direct callees observed: 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c)
- Direct callers observed (2 total): 0x1ca820 (FUN_00faa792), 0x1cec88 (FUN_00faec70)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, pop:6, cmp:5, xor:4, inc:3, je:2, jne:2, jmp:2, add:2, call:2, jl:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfaee2a, 0xfaee2a, 0xfaee13, 0xfaee31, 0xfaee31, 0xfaee31, 0x111337c, 0xfaedf6

## Supported behavioral claims
This body a 48-instruction body over 126 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:6, pop:6, cmp:5, xor:4, inc:3, je:2, jne:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c). Direct callers (sample): 0x1ca820 (FUN_00faa792), 0x1cec88 (FUN_00faec70). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cedec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00faedec push ecx
00faeded push esi
00faedee push edi
00faedef xor esi esi
00faedf1 mov edi 0x7fffffff
00faedf6 mov eax edi
00faedf8 mov edx 0x80000000
00faedfd test esi esi
00faedff je 0xfaee2a
00faee01 cmp esi 1
00faee04 je 0xfaee2a
00faee06 cmp esi 2
00faee09 jne 0xfaee13
00faee0b xor edx edx
00faee0d push 0xe
00faee0f inc edx
00faee10 pop eax
00faee11 jmp 0xfaee31
00faee13 cmp esi 0x14
00faee16 jne 0xfaee31
00faee18 mov eax dword ptr [0x12a8e18]
00faee1d xor edx edx
00faee1f inc edx
00faee20 mov eax dword ptr [eax + 0xbc]
00faee26 add eax eax
00faee28 jmp 0xfaee31
00faee2a mov eax 0x98967f
00faee2f xor edx edx
00faee31 mov ecx dword ptr [esi*4 + 0x129b910]
00faee38 push eax
00faee39 call 0x111337c
00faee3e inc esi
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
