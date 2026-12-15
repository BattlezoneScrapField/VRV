# FUN_00fb4e6c (0x1d4e6c)

- Ticket: T-494
- RVA: `0x1d4e6c` / VA: `0xfb4e6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 34 instructions
- Body SHA256: `3f2dc3a5fc58a7de4dadcbf84efe7f0507ed91f74aca4ba95b9e7e441807b81c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-494-0x1d4e6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4e6c.txt`

<!-- procedure-contracts: 0x1d4e6c -->

## Observed static contract
- Direct callees observed: 0x1ead2a (FUN_00fcad2a), 0x1ea9c1 (FUN_00fca9c1), 0x1dc563 (FUN_00fbc563)
- Direct callers observed (8 total): 0x11a260 (unnamed), 0x11a330 (unnamed), 0x11a3f6 (unnamed), 0x11ae04 (FUN_00efaddb), 0x11ae39 (FUN_00efaddb), 0x11ae7b (FUN_00efaddb), 0x11aeb0 (FUN_00efaddb), 0x11af6a (FUN_00efaf33)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: cmp:6, push:4, mov:4, jne:3, call:3, test:2, js:2, je:2, pop:2, jmp:2, jg:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb4e93, 0xfcad2a, 0xfb4eb6, 0xfb4e98, 0xfb4eb2, 0xfb4eb6, 0xfb4eb6, 0xfca9c1

## Supported behavioral claims
A 34-instruction body over 89 retained bytes with 8 observed direct callers. Mnemonic profile: cmp:6, push:4, mov:4, jne:3, call:3, test:2, js:2, je:2, pop:2, jmp:2, jg:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1ead2a (FUN_00fcad2a), 0x1ea9c1 (FUN_00fca9c1), 0x1dc563 (FUN_00fbc563). Direct callers (sample): 0x11a260 (unnamed), 0x11a330 (unnamed), 0x11a3f6 (unnamed), 0x11ae04 (FUN_00efaddb), 0x11ae39 (FUN_00efaddb), 0x11ae7b (FUN_00efaddb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d4e6c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00fb4e6c cmp byte ptr [0x12a2391] 0
00fb4e73 push esi
00fb4e74 push edi
00fb4e75 mov edi edx
00fb4e77 mov esi ecx
00fb4e79 jne 0xfb4e93
00fb4e7b call 0xfcad2a
00fb4e80 test eax eax
00fb4e82 js 0xfb4eb6
00fb4e84 cmp byte ptr [0x129aa0d] 0
00fb4e8b je 0xfb4e98
00fb4e8d cmp esi eax
00fb4e8f jg 0xfb4eb2
00fb4e91 jne 0xfb4eb6
00fb4e93 mov al 1
00fb4e95 pop edi
00fb4e96 pop esi
00fb4e97 ret
00fb4e98 cmp esi eax
00fb4e9a jl 0xfb4eb6
00fb4e9c call 0xfca9c1
00fb4ea1 test eax eax
00fb4ea3 js 0xfb4eb2
00fb4ea5 cmp esi eax
00fb4ea7 jne 0xfb4eb2
00fb4ea9 cmp dword ptr [0x12a219c] 5
00fb4eb0 je 0xfb4e93
00fb4eb2 xor al al
00fb4eb4 jmp 0xfb4e95
00fb4eb6 mov ecx dword ptr [0x12a1a50]
00fb4ebc push edi
00fb4ebd push esi
```

## Acceptance
The per-RVA result in [acceptance-t494.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t494.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-494` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
