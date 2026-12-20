# FUN_00e0f5ba (0x2f5ba)

- Ticket: T-600
- RVA: `0x2f5ba` / VA: `0xe0f5ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 28 instructions
- Body SHA256: `644bb451fad9af07c1ae9dfcbb66da1916e3d8f716139fde855c428e77dd028a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-600-0x2f5ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2f5ba.txt`

<!-- procedure-contracts: 0x2f5ba -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x1eeb3d (FUN_00fceb23), 0x1f1210 (FUN_00fd10e7)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:6, add:2, pop:2, and:1, shr:1, cmp:1, jb:1, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe0f624, 0x11a0848, 0x11b6514, 0x11b6564, 0x110d6a8, 0x110d53a

## Supported behavioral claims
A 28-instruction body over 108 retained bytes with 2 observed direct callers. Mnemonic profile: mov:11, push:6, add:2, pop:2, and:1, shr:1, cmp:1, jb:1, call:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1eeb3d (FUN_00fceb23), 0x1f1210 (FUN_00fd10e7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2f5ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00e0f5ba mov eax dword ptr [ecx]
00e0f5bc add eax 0x3f
00e0f5bf and eax 0xffffffc0
00e0f5c2 mov dword ptr [ecx] eax
00e0f5c4 shr eax 6
00e0f5c7 mov dword ptr [edx] eax
00e0f5c9 push esi
00e0f5ca cmp eax 0x40
00e0f5cd jb 0xe0f624
00e0f5cf mov dword ptr [0xb642060] 0x11a0848
00e0f5d9 mov esi 0x11b6514
00e0f5de mov dword ptr [0xb642058] esi
00e0f5e4 mov dword ptr [0xb64205c] 0x1ec
00e0f5ee mov dword ptr [0xb642064] 1
00e0f5f8 mov byte ptr [0xb642069] 1
00e0f5ff push dword ptr [ecx]
00e0f601 push 0x40
00e0f603 push dword ptr [edx]
00e0f605 push 0x11b6564
00e0f60a push 0xb642054
00e0f60f call 0x110d6a8
00e0f614 add esp 0x14
00e0f617 mov edx 0x1ed
00e0f61c mov ecx esi
00e0f61e pop esi
00e0f61f jmp 0x110d53a
00e0f624 pop esi
00e0f625 ret
```

## Acceptance
The per-RVA result in [acceptance-t600.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t600.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-600` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
