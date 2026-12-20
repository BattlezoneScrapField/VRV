# FUN_00deea5a (0xea5a)

- Ticket: T-597
- RVA: `0xea5a` / VA: `0xdeea5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `68e3bfd7268c54ab06f3f01f8160de32edf0793c4efd0b018055dd0b32d95ad1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0xea5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xea5a.txt`

<!-- procedure-contracts: 0xea5a -->

## Observed static contract
- Direct callees observed: 0xbd86c (FUN_00e9d86c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9d86c, 0xdeea88, 0xdeea7e, 0x110c88b, 0xdeea88, 0xdeabb0

## Supported behavioral claims
A 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbd86c (FUN_00e9d86c), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xea5a; no runtime behavior is claimed.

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
00deea5a push ebp
00deea5b mov ebp esp
00deea5d push esi
00deea5e mov esi ecx
00deea60 call 0xe9d86c
00deea65 test byte ptr [ebp + 8] 1
00deea69 je 0xdeea88
00deea6b test byte ptr [ebp + 8] 4
00deea6f jne 0xdeea7e
00deea71 push esi
00deea72 mov ecx 0x14a88a0
00deea77 call 0x110c88b
00deea7c jmp 0xdeea88
00deea7e push 0x60
00deea80 push esi
00deea81 call 0xdeabb0
00deea86 pop ecx
00deea87 pop ecx
00deea88 mov eax esi
00deea8a pop esi
00deea8b pop ebp
00deea8c ret 4
```

## Acceptance
The per-RVA result in [acceptance-t597.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t597.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-597` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
