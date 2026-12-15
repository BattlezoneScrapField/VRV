# FUN_00defde7 (0xfde7)

- Ticket: T-333
- RVA: `0xfde7` / VA: `0xdefde7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `c8595ad68320e985cf455a9459d8f3b0837f237b0e67ae59b362015deb26c0db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfde7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfde7.txt`

<!-- procedure-contracts: 0xfde7 -->

## Observed static contract
- Direct callees observed: 0xfcbf (FUN_00defcbf), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdefcbf, 0xdefe15, 0xdefe0b, 0x110c88b, 0xdefe15, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xfcbf (FUN_00defcbf), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfde7; no runtime behavior is claimed.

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
00defde7 push ebp
00defde8 mov ebp esp
00defdea push esi
00defdeb mov esi ecx
00defded call 0xdefcbf
00defdf2 test byte ptr [ebp + 8] 1
00defdf6 je 0xdefe15
00defdf8 test byte ptr [ebp + 8] 4
00defdfc jne 0xdefe0b
00defdfe push esi
00defdff mov ecx 0x14b3170
00defe04 call 0x110c88b
00defe09 jmp 0xdefe15
00defe0b push 0x60
00defe0d push esi
00defe0e call 0xdeabb0
00defe13 pop ecx
00defe14 pop ecx
00defe15 mov eax esi
00defe17 pop esi
00defe18 pop ebp
00defe19 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
