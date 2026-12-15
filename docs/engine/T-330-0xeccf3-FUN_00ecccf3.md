# FUN_00ecccf3 (0xeccf3)

- Ticket: T-330
- RVA: `0xeccf3` / VA: `0xecccf3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `50c1c56c6a725e6d7afdf3e94a851e4acbdc06eaf3e9b9b143f9e264c0d78233`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xeccf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeccf3.txt`

<!-- procedure-contracts: 0xeccf3 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeccdf (FUN_00ecccdf)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeccd27, 0xe5458d, 0xecccdf, 0xeccd29

## Supported behavioral claims
This body a 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeccdf (FUN_00ecccdf). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeccf3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ecccf3 push ebp
00ecccf4 mov ebp esp
00ecccf6 push ecx
00ecccf7 push esi
00ecccf8 push edi
00ecccf9 mov edi 0x80
00ecccfe mov ecx 0x14b3e80
00eccd03 push edi
00eccd04 call 0x110c613
00eccd09 mov esi eax
00eccd0b mov dword ptr [ebp - 4] esi
00eccd0e test esi esi
00eccd10 je 0xeccd27
00eccd12 push edi
00eccd13 push 0
00eccd15 push esi
00eccd16 call 0xe5458d
00eccd1b add esp 0xc
00eccd1e mov ecx esi
00eccd20 call 0xecccdf
00eccd25 jmp 0xeccd29
00eccd27 xor eax eax
00eccd29 pop edi
00eccd2a pop esi
00eccd2b leave
00eccd2c ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
