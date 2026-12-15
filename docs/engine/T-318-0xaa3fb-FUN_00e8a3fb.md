# FUN_00e8a3fb (0xaa3fb)

- Ticket: T-318
- RVA: `0xaa3fb` / VA: `0xe8a3fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `ee4ed9c82c1f8b188eadd827cf12635ca76ff8be752da12d9612ccac6c32b220`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0xaa3fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaa3fb.txt`

<!-- procedure-contracts: 0xaa3fb -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xaa3e7 (FUN_00e8a3e7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xe8a42b, 0xe5458d, 0xe8a3e7, 0xe8a42d

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xaa3e7 (FUN_00e8a3e7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xaa3fb; no runtime behavior is claimed.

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
00e8a3fb push ebp
00e8a3fc mov ebp esp
00e8a3fe push ecx
00e8a3ff push esi
00e8a400 push 0x7c
00e8a402 mov ecx 0x1497f38
00e8a407 call 0x110c613
00e8a40c mov esi eax
00e8a40e mov dword ptr [ebp - 4] esi
00e8a411 test esi esi
00e8a413 je 0xe8a42b
00e8a415 push 0x7c
00e8a417 push 0
00e8a419 push esi
00e8a41a call 0xe5458d
00e8a41f add esp 0xc
00e8a422 mov ecx esi
00e8a424 call 0xe8a3e7
00e8a429 jmp 0xe8a42d
00e8a42b xor eax eax
00e8a42d pop esi
00e8a42e leave
00e8a42f ret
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
