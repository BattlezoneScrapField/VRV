# FUN_00ecc12d (0xec12d)

- Ticket: T-330
- RVA: `0xec12d` / VA: `0xecc12d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `ccc42ea20a08581bd22d1723bd97751167403479f15125d880ef1e4caf07d695`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xec12d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xec12d.txt`

<!-- procedure-contracts: 0xec12d -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xec119 (FUN_00ecc119)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecc15d, 0xe5458d, 0xecc119, 0xecc15f

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xec119 (FUN_00ecc119). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xec12d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ecc12d push ebp
00ecc12e mov ebp esp
00ecc130 push ecx
00ecc131 push esi
00ecc132 push 0x7c
00ecc134 mov ecx 0x14b4038
00ecc139 call 0x110c613
00ecc13e mov esi eax
00ecc140 mov dword ptr [ebp - 4] esi
00ecc143 test esi esi
00ecc145 je 0xecc15d
00ecc147 push 0x7c
00ecc149 push 0
00ecc14b push esi
00ecc14c call 0xe5458d
00ecc151 add esp 0xc
00ecc154 mov ecx esi
00ecc156 call 0xecc119
00ecc15b jmp 0xecc15f
00ecc15d xor eax eax
00ecc15f pop esi
00ecc160 leave
00ecc161 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
