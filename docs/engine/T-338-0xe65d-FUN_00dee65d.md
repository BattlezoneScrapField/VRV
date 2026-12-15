# FUN_00dee65d (0xe65d)

- Ticket: T-338
- RVA: `0xe65d` / VA: `0xdee65d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `8b8547f3bd32837edcec147b3a01c1839b98dd6b1941bc0a9218399092fba8a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xe65d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe65d.txt`

<!-- procedure-contracts: 0xe65d -->

## Observed static contract
- Direct callees observed: 0xb808a (FUN_00e9808a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9808a, 0xdee68b, 0xdee681, 0x110c88b, 0xdee68b, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb808a (FUN_00e9808a), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe65d; no runtime behavior is claimed.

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
00dee65d push ebp
00dee65e mov ebp esp
00dee660 push esi
00dee661 mov esi ecx
00dee663 call 0xe9808a
00dee668 test byte ptr [ebp + 8] 1
00dee66c je 0xdee68b
00dee66e test byte ptr [ebp + 8] 4
00dee672 jne 0xdee681
00dee674 push esi
00dee675 mov ecx 0x14a3cd0
00dee67a call 0x110c88b
00dee67f jmp 0xdee68b
00dee681 push 0x60
00dee683 push esi
00dee684 call 0xdeabb0
00dee689 pop ecx
00dee68a pop ecx
00dee68b mov eax esi
00dee68d pop esi
00dee68e pop ebp
00dee68f ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
