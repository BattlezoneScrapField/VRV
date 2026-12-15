# FUN_00fd0d4b (0x1f0d4b)

- Ticket: T-414
- RVA: `0x1f0d4b` / VA: `0xfd0d4b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 25 instructions
- Body SHA256: `8e05029ee5b4297a12a7af33e906561b4fb1cd215e943084797318f1fd819e09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-414-0x1f0d4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0d4b.txt`

<!-- procedure-contracts: 0x1f0d4b -->

## Observed static contract
- Direct callees observed: 0x222cc5 (FUN_01002cc5), 0x2debe0 (FUN_010bebe0), 0x219124 (FUN_00ff9124), 0x2c8fa0 (FUN_010a8fa0)
- Direct callers observed (3 total): 0xfbb40 (FUN_00edb8f8), 0x1b77c9 (FUN_00f97386), 0x1ba868 (FUN_00f99e70)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, call:4, sub:1, cmp:1, je:1, movaps:1, lea:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfd0d94, 0x1002cc5, 0x10bebe0, 0xff9124, 0x10a8fa0

## Supported behavioral claims
This body a 25-instruction body over 76 retained bytes with 3 observed direct callers. Mnemonic profile: push:6, mov:6, call:4, sub:1, cmp:1, je:1, movaps:1, lea:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x222cc5 (FUN_01002cc5), 0x2debe0 (FUN_010bebe0), 0x219124 (FUN_00ff9124), 0x2c8fa0 (FUN_010a8fa0). Direct callers (sample): 0xfbb40 (FUN_00edb8f8), 0x1b77c9 (FUN_00f97386), 0x1ba868 (FUN_00f99e70). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0d4b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fd0d4b push ebp
00fd0d4c mov ebp esp
00fd0d4e sub esp 0x2c
00fd0d51 cmp dword ptr [0x12a2398] 0
00fd0d58 push esi
00fd0d59 mov esi ecx
00fd0d5b je 0xfd0d94
00fd0d5d mov eax dword ptr [ebp + 8]
00fd0d60 mov ecx dword ptr [0x12a8e18]
00fd0d66 mov dword ptr [0x12a23b4] eax
00fd0d6b call 0x1002cc5
00fd0d70 movaps xmm1 xmm0
00fd0d73 lea ecx [ebp - 0x2c]
00fd0d76 call 0x10bebe0
00fd0d7b push dword ptr [ebp + 0xc]
00fd0d7e push ecx
00fd0d7f push edx
00fd0d80 push esi
00fd0d81 call 0xff9124
00fd0d86 mov cl 1
00fd0d88 call 0x10a8fa0
00fd0d8d and dword ptr [0x12a23b4] 0
00fd0d94 pop esi
00fd0d95 leave
00fd0d96 ret
```

## Acceptance
The per-RVA result in [acceptance-t414.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t414.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-414` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
