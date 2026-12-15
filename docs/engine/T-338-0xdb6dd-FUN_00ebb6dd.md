# FUN_00ebb6dd (0xdb6dd)

- Ticket: T-338
- RVA: `0xdb6dd` / VA: `0xebb6dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `89911e0f4e62aafd5afd8e68b85e800e3da1178b0bce51455f6e534b04641f85`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdb6dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb6dd.txt`

<!-- procedure-contracts: 0xdb6dd -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdb6c9 (FUN_00ebb6c9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xebb70d, 0xe5458d, 0xebb6c9, 0xebb70f

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdb6c9 (FUN_00ebb6c9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdb6dd; no runtime behavior is claimed.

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
00ebb6dd push ebp
00ebb6de mov ebp esp
00ebb6e0 push ecx
00ebb6e1 push esi
00ebb6e2 push 0x60
00ebb6e4 mov ecx 0x14b3498
00ebb6e9 call 0x110c613
00ebb6ee mov esi eax
00ebb6f0 mov dword ptr [ebp - 4] esi
00ebb6f3 test esi esi
00ebb6f5 je 0xebb70d
00ebb6f7 push 0x60
00ebb6f9 push 0
00ebb6fb push esi
00ebb6fc call 0xe5458d
00ebb701 add esp 0xc
00ebb704 mov ecx esi
00ebb706 call 0xebb6c9
00ebb70b jmp 0xebb70f
00ebb70d xor eax eax
00ebb70f pop esi
00ebb710 leave
00ebb711 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
