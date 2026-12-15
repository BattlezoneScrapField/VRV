# FUN_00ecdc8a (0xedc8a)

- Ticket: T-324
- RVA: `0xedc8a` / VA: `0xecdc8a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 24 instructions
- Body SHA256: `8922ea78baa11e62b27010b8ab02c9ee3aa9b57f2f96c8673b40b0dd7aba3820`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0xedc8a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedc8a.txt`

<!-- procedure-contracts: 0xedc8a -->

## Observed static contract
- Direct callees observed: 0xedb20 (FUN_00ecdb20), 0xf36fa (FUN_00ed36fa), 0xf3769 (FUN_00ed3769)
- Direct callers observed (8 total): 0x9f3a9 (FUN_00e7f30a), 0xed409 (FUN_00ecd3eb), 0x1197a2 (unnamed), 0x119afe (FUN_00ef9ae7), 0x119c03 (unnamed), 0x11db6d (unnamed), 0x12413d (FUN_00f0368d), 0x2f84ce (FUN_010d7050)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: cmp:4, je:4, mov:3, call:3, pop:2, ret:2, and:2, push:1, jne:1, test:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecdca0, 0xecdb20, 0xecdce1, 0xecdce1, 0xecdcda, 0xed36fa, 0xecdcd3, 0xed3769

## Supported behavioral claims
This body a 24-instruction body over 89 retained bytes with 8 observed direct callers. Mnemonic profile: cmp:4, je:4, mov:3, call:3, pop:2, ret:2, and:2, push:1. Branch census: {"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0xedb20 (FUN_00ecdb20), 0xf36fa (FUN_00ed36fa), 0xf3769 (FUN_00ed3769). Direct callers (sample): 0x9f3a9 (FUN_00e7f30a), 0xed409 (FUN_00ecd3eb), 0x1197a2 (unnamed), 0x119afe (FUN_00ef9ae7), 0x119c03 (unnamed), 0x11db6d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedc8a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00ecdc8a push ecx
00ecdc8b mov eax dword ptr [0x12a2ec0]
00ecdc90 cmp byte ptr [eax + 0x8ca] 0
00ecdc97 jne 0xecdca0
00ecdc99 call 0xecdb20
00ecdc9e pop ecx
00ecdc9f ret
00ecdca0 cmp dword ptr [0x126ab88] 0
00ecdca7 je 0xecdce1
00ecdca9 cmp dword ptr [0x126ab8c] 0
00ecdcb0 je 0xecdce1
00ecdcb2 cmp byte ptr [0x188fe1f] 0
00ecdcb9 je 0xecdcda
00ecdcbb mov ecx dword ptr [0x629fecc]
00ecdcc1 call 0xed36fa
00ecdcc6 test eax eax
00ecdcc8 je 0xecdcd3
00ecdcca mov ecx eax
00ecdccc call 0xed3769
00ecdcd1 jmp 0xecdcda
00ecdcd3 and dword ptr [0x629fecc] 0
00ecdcda and dword ptr [0x126ab8c] 0
00ecdce1 pop ecx
00ecdce2 ret
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
