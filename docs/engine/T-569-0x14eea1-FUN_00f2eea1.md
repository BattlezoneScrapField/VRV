# FUN_00f2eea1 (0x14eea1)

- Ticket: T-569
- RVA: `0x14eea1` / VA: `0xf2eea1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 18 instructions
- Body SHA256: `f91c4cc7320c14b7cef5a74ba533aba9e0b61befe54b9653191b76c98e0880a5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-569-0x14eea1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14eea1.txt`

<!-- procedure-contracts: 0x14eea1 -->

## Observed static contract
- Direct callees observed: 0x17526e (FUN_00f5526e)
- Direct callers observed (1 total): 0x4001 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, call:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119ee3c, 0xf5526e, 0x119ee48

## Supported behavioral claims
A 18-instruction body over 68 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:6, call:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x17526e (FUN_00f5526e). Direct callers (sample): 0x4001 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14eea1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f2eea1 push ebp
00f2eea2 mov ebp esp
00f2eea4 push ecx
00f2eea5 push esi
00f2eea6 push ecx
00f2eea7 push 0x119ee3c
00f2eeac mov esi 0x1511660
00f2eeb1 push 0x464c4147
00f2eeb6 mov ecx esi
00f2eeb8 call 0xf5526e
00f2eebd and dword ptr [0x15117a8] 0
00f2eec4 mov eax esi
00f2eec6 mov dword ptr [0x1511660] 0x119ee48
00f2eed0 mov word ptr [0x1512d3b] 0x101
00f2eed9 mov byte ptr [0x1512d58] 1
00f2eee0 pop esi
00f2eee1 leave
00f2eee2 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t569.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t569.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-569` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
