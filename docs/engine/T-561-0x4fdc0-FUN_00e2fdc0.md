# FUN_00e2fdc0 (0x4fdc0)

- Ticket: T-561
- RVA: `0x4fdc0` / VA: `0xe2fdc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 20 instructions
- Body SHA256: `047de5ddc0b24a94066a91d5b73edb94b61bac4063e54ced7db5227d6150a11b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-561-0x4fdc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4fdc0.txt`

<!-- procedure-contracts: 0x4fdc0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x2d511c (FUN_010b5040), 0x2d51a3 (FUN_010b5040), 0x2d53ea (unnamed)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1245d01, 0xe2fde1, 0x1133140, 0x1245d01, 0xe2fdfd, 0x1133144

## Supported behavioral claims
A 20-instruction body over 65 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2d511c (FUN_010b5040), 0x2d51a3 (FUN_010b5040), 0x2d53ea (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4fdc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e2fdc0 push ebp
00e2fdc1 mov ebp esp
00e2fdc3 mov dl byte ptr [0x1245d01]
00e2fdc9 push esi
00e2fdca mov esi ecx
00e2fdcc test dl dl
00e2fdce je 0xe2fde1
00e2fdd0 push 0x13dc3c8
00e2fdd5 call dword ptr [0x1133140]
00e2fddb mov dl byte ptr [0x1245d01]
00e2fde1 mov al byte ptr [ebp + 8]
00e2fde4 mov byte ptr [esi + 0x99] al
00e2fdea pop esi
00e2fdeb test dl dl
00e2fded je 0xe2fdfd
00e2fdef mov dword ptr [ebp + 8] 0x13dc3c8
00e2fdf6 pop ebp
00e2fdf7 jmp dword ptr [0x1133144]
00e2fdfd pop ebp
00e2fdfe ret 4
```

## Acceptance
The per-RVA result in [acceptance-t561.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t561.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-561` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
