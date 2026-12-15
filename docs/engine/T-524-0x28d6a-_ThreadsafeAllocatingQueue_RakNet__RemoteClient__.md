# ~ThreadsafeAllocatingQueue<RakNet::RemoteClient*> (0x28d6a)

- Ticket: T-524
- RVA: `0x28d6a` / VA: `0xe08d6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 13 instructions
- Body SHA256: `4e5d8d3bb8743b6f740a56b3ad9760acd7fdd4dde44abd96f87be548da3c19bd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-524-0x28d6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28d6a.txt`

<!-- procedure-contracts: 0x28d6a -->

## Observed static contract
- Direct callees observed: 0x2b6e5 (~Queue<RakNet::RemoteClient**>)
- Direct callers observed (5 total): 0x29939c (FUN_01079308), 0x2993a7 (FUN_01079308), 0x2993b2 (FUN_01079308), 0x2993bd (FUN_01079308), 0x2993c5 (FUN_01079308)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_direct": 1}`
- Mnemonic profile: push:3, lea:3, call:3, mov:2, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133150, 0xe0b6e5, 0x1133150, 0xe0b9fa

## Supported behavioral claims
A 13-instruction body over 39 retained bytes with 5 observed direct callers. Mnemonic profile: push:3, lea:3, call:3, mov:2, pop:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_direct": 1}. Resolved callees (sample): 0x2b6e5 (~Queue<RakNet::RemoteClient**>). Direct callers (sample): 0x29939c (FUN_01079308), 0x2993a7 (FUN_01079308), 0x2993b2 (FUN_01079308), 0x2993bd (FUN_01079308), 0x2993c5 (FUN_01079308). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x28d6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00e08d6a push edi
00e08d6b mov edi ecx
00e08d6d lea eax [edi + 0x3c]
00e08d70 push eax
00e08d71 call dword ptr [0x1133150]
00e08d77 lea ecx [edi + 0x2c]
00e08d7a call 0xe0b6e5
00e08d7f lea eax [edi + 0x14]
00e08d82 push eax
00e08d83 call dword ptr [0x1133150]
00e08d89 mov ecx edi
00e08d8b pop edi
00e08d8c jmp 0xe0b9fa
```

## Acceptance
The per-RVA result in [acceptance-t524.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t524.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-524` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
