# FUN_00fb7eff (0x1d7eff)

- Ticket: T-607
- RVA: `0x1d7eff` / VA: `0xfb7eff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 45 instructions
- Body SHA256: `eb3ceb36284450fbfcaca943e2aae8315df97a279cb28519388343ae3eb8bd61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d7eff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d7eff.txt`

<!-- procedure-contracts: 0x1d7eff -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0x1ca97b (FUN_00faa792), 0x1ca9a4 (FUN_00faa792), 0x1caa42 (FUN_00faa792), 0x1cd9c0 (FUN_00fad8b5), 0x1cecba (FUN_00faec70), 0x1cf4f9 (FUN_00faee6a)
- Branch census: `{"jumps_conditional": 10, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: cmp:10, jne:6, jmp:6, mov:5, push:4, je:4, xor:2, pop:2, or:1, movzx:1, cdq:1, idiv:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb7f0a, 0xfb7f33, 0xfb7f14, 0xfb7f68, 0xfb7f1d, 0xfb7f33, 0xfb7f65, 0xfb7f65

## Supported behavioral claims
A 45-instruction body over 122 retained bytes with 6 observed direct callers. Mnemonic profile: cmp:10, jne:6, jmp:6, mov:5, push:4, je:4, xor:2, pop:2, or:1, movzx:1, cdq:1, idiv:1. Branch census: {"jumps_conditional": 10, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1ca97b (FUN_00faa792), 0x1ca9a4 (FUN_00faa792), 0x1caa42 (FUN_00faa792), 0x1cd9c0 (FUN_00fad8b5), 0x1cecba (FUN_00faec70), 0x1cf4f9 (FUN_00faee6a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d7eff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00fb7eff xor eax eax
00fb7f01 cmp ecx 2
00fb7f04 jne 0xfb7f0a
00fb7f06 push 4
00fb7f08 jmp 0xfb7f33
00fb7f0a cmp ecx 4
00fb7f0d jne 0xfb7f14
00fb7f0f or eax 0xffffffff
00fb7f12 jmp 0xfb7f68
00fb7f14 cmp ecx 9
00fb7f17 jne 0xfb7f1d
00fb7f19 push 0x1e
00fb7f1b jmp 0xfb7f33
00fb7f1d cmp ecx 0xa
00fb7f20 je 0xfb7f65
00fb7f22 cmp ecx 0xe
00fb7f25 je 0xfb7f65
00fb7f27 cmp ecx 0xf
00fb7f2a je 0xfb7f65
00fb7f2c cmp ecx 0x14
00fb7f2f jne 0xfb7f36
00fb7f31 push 6
00fb7f33 pop eax
00fb7f34 jmp 0xfb7f68
00fb7f36 cmp ecx 0x21
00fb7f39 jne 0xfb7f49
00fb7f3b mov eax dword ptr [0x12a2ec0]
00fb7f40 movzx eax byte ptr [eax + 0x8d4]
00fb7f47 jmp 0xfb7f68
00fb7f49 cmp ecx 0x22
00fb7f4c jne 0xfb7f68
00fb7f4e mov eax dword ptr [0x12a2ec0]
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
