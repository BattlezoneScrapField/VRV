# FUN_00e88ded (0xa8ded)

- Ticket: T-318
- RVA: `0xa8ded` / VA: `0xe88ded`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `720b644d1b72e80e2858ccc44ca3d8a2095b009e20f54ba084bdf9bdf2fb0f26`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0xa8ded.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa8ded.txt`

<!-- procedure-contracts: 0xa8ded -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xa8dd9 (FUN_00e88dd9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xe88e1d, 0xe5458d, 0xe88dd9, 0xe88e1f

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xa8dd9 (FUN_00e88dd9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xa8ded; no runtime behavior is claimed.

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
00e88ded push ebp
00e88dee mov ebp esp
00e88df0 push ecx
00e88df1 push esi
00e88df2 push 0x60
00e88df4 mov ecx 0x1497cd0
00e88df9 call 0x110c613
00e88dfe mov esi eax
00e88e00 mov dword ptr [ebp - 4] esi
00e88e03 test esi esi
00e88e05 je 0xe88e1d
00e88e07 push 0x60
00e88e09 push 0
00e88e0b push esi
00e88e0c call 0xe5458d
00e88e11 add esp 0xc
00e88e14 mov ecx esi
00e88e16 call 0xe88dd9
00e88e1b jmp 0xe88e1f
00e88e1d xor eax eax
00e88e1f pop esi
00e88e20 leave
00e88e21 ret
```

## Acceptance
The per-RVA result in [acceptance-t318.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t318.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-318` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
