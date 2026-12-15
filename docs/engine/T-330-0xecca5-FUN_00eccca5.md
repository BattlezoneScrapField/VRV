# FUN_00eccca5 (0xecca5)

- Ticket: T-330
- RVA: `0xecca5` / VA: `0xeccca5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `deafff9dd3175538686bf9119e5d6416a4ff097c8aa60f5f60382791b4b1c86a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xecca5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecca5.txt`

<!-- procedure-contracts: 0xecca5 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xecc91 (FUN_00eccc91)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecccd9, 0xe5458d, 0xeccc91, 0xecccdb

## Supported behavioral claims
This body a 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xecc91 (FUN_00eccc91). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecca5; no runtime behavior is claimed.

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
00eccca5 push ebp
00eccca6 mov ebp esp
00eccca8 push ecx
00eccca9 push esi
00ecccaa push edi
00ecccab mov edi 0x80
00ecccb0 mov ecx 0x14b3ed8
00ecccb5 push edi
00ecccb6 call 0x110c613
00ecccbb mov esi eax
00ecccbd mov dword ptr [ebp - 4] esi
00ecccc0 test esi esi
00ecccc2 je 0xecccd9
00ecccc4 push edi
00ecccc5 push 0
00ecccc7 push esi
00ecccc8 call 0xe5458d
00eccccd add esp 0xc
00ecccd0 mov ecx esi
00ecccd2 call 0xeccc91
00ecccd7 jmp 0xecccdb
00ecccd9 xor eax eax
00ecccdb pop edi
00ecccdc pop esi
00ecccdd leave
00ecccde ret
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
