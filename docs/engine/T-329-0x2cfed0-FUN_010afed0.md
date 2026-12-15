# FUN_010afed0 (0x2cfed0)

- Ticket: T-329
- RVA: `0x2cfed0` / VA: `0x10afed0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 257 bytes, decoded 257 bytes, 81 instructions
- Body SHA256: `53682beeea0684d13dec290f0d46b6d275eabaf5b3b17e6bd63c0250708eaf62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x2cfed0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cfed0.txt`

<!-- procedure-contracts: 0x2cfed0 -->

## Observed static contract
- Direct callees observed: 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x2d0b74 (FUN_010b07a0), 0x2d2b63 (FUN_010b2250)
- Branch census: `{"calls_direct": 3, "calls_indirect": 8, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:29, push:16, call:11, test:6, je:5, xor:2, lea:2, pop:2, sub:1, jne:1, add:1, cmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0x10b6710, 0x1245d01, 0x10aff03, 0x1133140, 0x1245d01, 0x10aff15, 0x1133144

## Supported behavioral claims
This body a 81-instruction body over 257 retained bytes with 2 observed direct callers. Mnemonic profile: mov:29, push:16, call:11, test:6, je:5, xor:2, lea:2, pop:2. Branch census: {"calls_direct": 3, "calls_indirect": 8, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x2d6710 (FUN_010b6710), 0x2d6710 (FUN_010b6710), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x2d0b74 (FUN_010b07a0), 0x2d2b63 (FUN_010b2250). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cfed0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 81 instructions)
```asm
010afed0 push ebp
010afed1 mov ebp esp
010afed3 sub esp 0x38
010afed6 mov eax dword ptr [0x123c034]
010afedb xor eax ebp
010afedd mov dword ptr [ebp - 4] eax
010afee0 push esi
010afee1 call 0x10b6710
010afee6 mov cl byte ptr [0x1245d01]
010afeec mov esi eax
010afeee test cl cl
010afef0 je 0x10aff03
010afef2 push 0x13dc3c8
010afef7 call dword ptr [0x1133140]
010afefd mov cl byte ptr [0x1245d01]
010aff03 mov esi dword ptr [esi + 0x18]
010aff06 test cl cl
010aff08 je 0x10aff15
010aff0a push 0x13dc3c8
010aff0f call dword ptr [0x1133144]
010aff15 test esi esi
010aff17 jne 0x10aff31
010aff19 push 0xc2c
010aff1e push 0x11cd058
010aff23 push 0x11cd698
010aff28 call dword ptr [0x1133834]
010aff2e add esp 0xc
010aff31 mov eax dword ptr [esi]
010aff33 lea ecx [ebp - 0x34]
010aff36 push ecx
010aff37 push 0x11cdb40
010aff3c push 0
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
