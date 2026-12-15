# FUN_00e7c7cd (0x9c7cd)

- Ticket: T-324
- RVA: `0x9c7cd` / VA: `0xe7c7cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 95 bytes, decoded 95 bytes, 29 instructions
- Body SHA256: `f22c563517a84cb11cdc538516340c65dd6e792b24dbb14bcd6b9df836efa08c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x9c7cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9c7cd.txt`

<!-- procedure-contracts: 0x9c7cd -->

## Observed static contract
- Direct callees observed: 0x651f3 (FUN_00e451f3), 0x9c51d (FUN_00e7c51d), 0x32f29f (FUN_0110f29f), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af)
- Direct callers observed (5 total): 0x9c335 (FUN_00e7c332), 0x9c5be (FUN_00e7c599), 0x2fc6d3 (FUN_010dc510), 0x2fc95a (FUN_010dc710), 0x2fc982 (FUN_010dc710)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 4, "jumps_direct": 2}`
- Mnemonic profile: push:7, call:5, cmp:3, jle:2, pop:2, and:2, lea:2, jmp:2, mov:1, je:1, jne:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe7c7ea, 0xe7c809, 0xe7c7fa, 0xe7c809, 0xe451f3, 0xe4ae9b, 0xe7c51d, 0x110f29f

## Supported behavioral claims
This body a 29-instruction body over 95 retained bytes with 5 observed direct callers. Mnemonic profile: push:7, call:5, cmp:3, jle:2, pop:2, and:2, lea:2, jmp:2. Branch census: {"calls_direct": 5, "jumps_conditional": 4, "jumps_direct": 2}. Resolved callees (sample): 0x651f3 (FUN_00e451f3), 0x9c51d (FUN_00e7c51d), 0x32f29f (FUN_0110f29f), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x9c335 (FUN_00e7c332), 0x9c5be (FUN_00e7c599), 0x2fc6d3 (FUN_010dc510), 0x2fc95a (FUN_010dc710), 0x2fc982 (FUN_010dc710). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9c7cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00e7c7cd push esi
00e7c7ce mov esi ecx
00e7c7d0 cmp dword ptr [esi] 0
00e7c7d3 je 0xe7c7ea
00e7c7d5 jle 0xe7c809
00e7c7d7 cmp dword ptr [esi] 2
00e7c7da jle 0xe7c7fa
00e7c7dc cmp dword ptr [esi] 3
00e7c7df jne 0xe7c809
00e7c7e1 push dword ptr [esi + 0x64]
00e7c7e4 call 0xe451f3
00e7c7e9 pop ecx
00e7c7ea and dword ptr [esi] 0
00e7c7ed lea ecx [esi + 0x70]
00e7c7f0 and dword ptr [esi + 0x68] 0
00e7c7f4 pop esi
00e7c7f5 jmp 0xe4ae9b
00e7c7fa call 0xe7c51d
00e7c7ff lea ecx [esi + 0x54]
00e7c802 call 0x110f29f
00e7c807 jmp 0xe7c7ea
00e7c809 push 7
00e7c80b push 0x11ccfe4
00e7c810 push 0x16c
00e7c815 push 0x11784d4
00e7c81a call 0x110f78a
00e7c81f add esp 0x10
00e7c822 push 0x1178634
00e7c827 call 0x110f7af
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
