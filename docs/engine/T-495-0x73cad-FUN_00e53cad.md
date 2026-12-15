# FUN_00e53cad (0x73cad)

- Ticket: T-495
- RVA: `0x73cad` / VA: `0xe53cad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 18 instructions
- Body SHA256: `69ab712d50f99316246474ea6691fe1a98c4c2cf1c509497f9f18f13cee6b51a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-495-0x73cad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x73cad.txt`

<!-- procedure-contracts: 0x73cad -->

## Observed static contract
- Direct callees observed: 0x74653 (except1)
- Direct callers observed (11 total): 0x73b6b (FUN_00e53b10), 0x73bcc (FUN_00e53b10), 0x73c88 (FUN_00e53b10), 0x73ca0 (unnamed), 0x73d68 (FUN_00e53d1c), 0x73d72 (FUN_00e53d1c), 0x73d7e (FUN_00e53d1c), 0x73d88 (FUN_00e53d1c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:3, movsd:2, sub:1, wait:1, fnstcw:1, movzx:1, cmp:1, je:1, test:1, jne:1, fldcw:1, call:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 7
- Image immediates referenced: 0xe53cc5, 0xe53ced, 0x11380a0, 0xe54653

## Supported behavioral claims
A 18-instruction body over 68 retained bytes with 11 observed direct callers. Mnemonic profile: mov:3, movsd:2, sub:1, wait:1, fnstcw:1, movzx:1, cmp:1, je:1, test:1, jne:1, fldcw:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x74653 (except1). Direct callers (sample): 0x73b6b (FUN_00e53b10), 0x73bcc (FUN_00e53b10), 0x73c88 (FUN_00e53b10), 0x73ca0 (unnamed), 0x73d68 (FUN_00e53d1c), 0x73d72 (FUN_00e53d1c). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x73cad; no runtime behavior is claimed.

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
00e53cad sub esp 0x20
00e53cb0 wait
00e53cb1 fnstcw word ptr [esp]
00e53cb4 movzx eax word ptr [esp]
00e53cb8 cmp edx 8
00e53cbb je 0xe53cc5
00e53cbd test byte ptr [edx + 0x113807f] al
00e53cc3 jne 0xe53ced
00e53cc5 fldcw word ptr [0x11380a0]
00e53ccb mov dword ptr [esp] edx
00e53cce mov dword ptr [esp + 4] 0
00e53cd6 movsd qword ptr [esp + 8] xmm0
00e53cdc movsd qword ptr [esp + 0x10] xmm0
00e53ce2 mov dword ptr [esp + 0x18] eax
00e53ce6 call 0xe54653
00e53ceb fstp st(0)
00e53ced add esp 0x20
00e53cf0 ret
```

## Acceptance
The per-RVA result in [acceptance-t495.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t495.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-495` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
