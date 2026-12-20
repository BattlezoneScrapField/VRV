# FUN_00e2fcc0 (0x4fcc0)

- Ticket: T-661
- RVA: `0x4fcc0` / VA: `0xe2fcc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 20 instructions
- Body SHA256: `87e94435e2d32d7893165778024d17218fde2b15d575099a1dd1869f9e8c2044`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-661-0x4fcc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4fcc0.txt`

<!-- procedure-contracts: 0x4fcc0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2d2a0e (FUN_010b2250)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1245d01, 0xe2fce1, 0x1133140, 0x1245d01, 0xe2fcfa, 0x1133144

## Supported behavioral claims
A 20-instruction body over 62 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:3, pop:3, test:2, je:2, call:1, jmp:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2d2a0e (FUN_010b2250). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4fcc0; no runtime behavior is claimed.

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
00e2fcc0 push ebp
00e2fcc1 mov ebp esp
00e2fcc3 mov dl byte ptr [0x1245d01]
00e2fcc9 push esi
00e2fcca mov esi ecx
00e2fccc test dl dl
00e2fcce je 0xe2fce1
00e2fcd0 push 0x13dc3c8
00e2fcd5 call dword ptr [0x1133140]
00e2fcdb mov dl byte ptr [0x1245d01]
00e2fce1 mov eax dword ptr [ebp + 8]
00e2fce4 mov dword ptr [esi + 0x54] eax
00e2fce7 pop esi
00e2fce8 test dl dl
00e2fcea je 0xe2fcfa
00e2fcec mov dword ptr [ebp + 8] 0x13dc3c8
00e2fcf3 pop ebp
00e2fcf4 jmp dword ptr [0x1133144]
00e2fcfa pop ebp
00e2fcfb ret 4
```

## Acceptance
The per-RVA result in [acceptance-t661.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t661.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-661` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
