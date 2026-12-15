# FUN_00ecb6d9 (0xeb6d9)

- Ticket: T-330
- RVA: `0xeb6d9` / VA: `0xecb6d9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `d1a03717bb54e301cfa0273b99db6fb4879d3d1f254eef0f5ab9d5c092f1c30d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xeb6d9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb6d9.txt`

<!-- procedure-contracts: 0xeb6d9 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeb6c5 (FUN_00ecb6c5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecb709, 0xe5458d, 0xecb6c5, 0xecb70b

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeb6c5 (FUN_00ecb6c5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb6d9; no runtime behavior is claimed.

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
00ecb6d9 push ebp
00ecb6da mov ebp esp
00ecb6dc push ecx
00ecb6dd push esi
00ecb6de push 0x7c
00ecb6e0 mov ecx 0x14b40e8
00ecb6e5 call 0x110c613
00ecb6ea mov esi eax
00ecb6ec mov dword ptr [ebp - 4] esi
00ecb6ef test esi esi
00ecb6f1 je 0xecb709
00ecb6f3 push 0x7c
00ecb6f5 push 0
00ecb6f7 push esi
00ecb6f8 call 0xe5458d
00ecb6fd add esp 0xc
00ecb700 mov ecx esi
00ecb702 call 0xecb6c5
00ecb707 jmp 0xecb70b
00ecb709 xor eax eax
00ecb70b pop esi
00ecb70c leave
00ecb70d ret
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
