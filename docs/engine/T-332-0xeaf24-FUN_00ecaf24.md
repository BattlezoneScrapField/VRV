# FUN_00ecaf24 (0xeaf24)

- Ticket: T-332
- RVA: `0xeaf24` / VA: `0xecaf24`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `5bd89900c0d4cb5d232ba8cfb9f460afdf2958953ed706d7b8cb2c8b8a7b327b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xeaf24.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeaf24.txt`

<!-- procedure-contracts: 0xeaf24 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeaf10 (FUN_00ecaf10)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecaf54, 0xe5458d, 0xecaf10, 0xecaf56

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeaf10 (FUN_00ecaf10). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeaf24; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ecaf24 push ebp
00ecaf25 mov ebp esp
00ecaf27 push ecx
00ecaf28 push esi
00ecaf29 push 0x7c
00ecaf2b mov ecx 0x14b42a0
00ecaf30 call 0x110c613
00ecaf35 mov esi eax
00ecaf37 mov dword ptr [ebp - 4] esi
00ecaf3a test esi esi
00ecaf3c je 0xecaf54
00ecaf3e push 0x7c
00ecaf40 push 0
00ecaf42 push esi
00ecaf43 call 0xe5458d
00ecaf48 add esp 0xc
00ecaf4b mov ecx esi
00ecaf4d call 0xecaf10
00ecaf52 jmp 0xecaf56
00ecaf54 xor eax eax
00ecaf56 pop esi
00ecaf57 leave
00ecaf58 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
