# FUN_00decdcb (0xcdcb)

- Ticket: T-334
- RVA: `0xcdcb` / VA: `0xdecdcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `db80a38206f80ec271b0acea3c874f923c0960966616ce8543ddee658cd593e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcdcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcdcb.txt`

<!-- procedure-contracts: 0xcdcb -->

## Observed static contract
- Direct callees observed: 0xa952c (FUN_00e8952c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8952c, 0xdecdfc, 0xdecdef, 0x110c88b, 0xdecdfc, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa952c (FUN_00e8952c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcdcb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00decdcb push ebp
00decdcc mov ebp esp
00decdce push esi
00decdcf mov esi ecx
00decdd1 call 0xe8952c
00decdd6 test byte ptr [ebp + 8] 1
00decdda je 0xdecdfc
00decddc test byte ptr [ebp + 8] 4
00decde0 jne 0xdecdef
00decde2 push esi
00decde3 mov ecx 0x1497d80
00decde8 call 0x110c88b
00decded jmp 0xdecdfc
00decdef push 0x15c
00decdf4 push esi
00decdf5 call 0xdeabb0
00decdfa pop ecx
00decdfb pop ecx
00decdfc mov eax esi
00decdfe pop esi
00decdff pop ebp
00dece00 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
