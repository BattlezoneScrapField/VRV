# FUN_00eab85b (0xcb85b)

- Ticket: T-336
- RVA: `0xcb85b` / VA: `0xeab85b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 28 instructions
- Body SHA256: `978d2b531c5b1ee1bb2f67c20782ce0d9a049fb59c3d48d2c97a4cfebbf1c825`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcb85b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb85b.txt`

<!-- procedure-contracts: 0xcb85b -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcbd6a (FUN_00eabd6a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:8, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeab895, 0xe5458d, 0xeabd6a, 0x118b0f8, 0xeab897

## Supported behavioral claims
This body a 28-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:8, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcbd6a (FUN_00eabd6a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb85b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eab85b push ebp
00eab85c mov ebp esp
00eab85e push ecx
00eab85f push esi
00eab860 push edi
00eab861 mov edi 0x88
00eab866 mov ecx 0x14adc48
00eab86b push edi
00eab86c call 0x110c613
00eab871 mov esi eax
00eab873 mov dword ptr [ebp - 4] esi
00eab876 test esi esi
00eab878 je 0xeab895
00eab87a push edi
00eab87b push 0
00eab87d push esi
00eab87e call 0xe5458d
00eab883 add esp 0xc
00eab886 mov ecx esi
00eab888 call 0xeabd6a
00eab88d mov dword ptr [esi] 0x118b0f8
00eab893 jmp 0xeab897
00eab895 xor esi esi
00eab897 pop edi
00eab898 mov eax esi
00eab89a pop esi
00eab89b leave
00eab89c ret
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
