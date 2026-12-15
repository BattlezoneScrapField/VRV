# FUN_00deaf2c (0xaf2c)

- Ticket: T-379
- RVA: `0xaf2c` / VA: `0xdeaf2c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 13 instructions
- Body SHA256: `c3f77616fabd7ec0fde2b4f26020029c8bc1ff114a1a8e646f2444967b3dc648`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xaf2c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaf2c.txt`

<!-- procedure-contracts: 0xaf2c -->

## Observed static contract
- Direct callees observed: 0xb038 (FUN_00deb038)
- Direct callers observed (50 total): 0x21cc8 (FUN_00e01c01), 0x6531d (FUN_00e452ec), 0x6533c (FUN_00e452ec), 0x667b7 (FUN_00e46725), 0x729de (FUN_00e529a5), 0x72b3b (FUN_00e529fb), 0xa0bac (FUN_00e80ae0), 0xb07e2 (FUN_00e90772)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb038

## Supported behavioral claims
This body a 13-instruction body over 31 retained bytes with 50 observed direct callers. Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb038 (FUN_00deb038). Direct callers (sample): 0x21cc8 (FUN_00e01c01), 0x6531d (FUN_00e452ec), 0x6533c (FUN_00e452ec), 0x667b7 (FUN_00e46725), 0x729de (FUN_00e529a5), 0x72b3b (FUN_00e529fb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xaf2c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00deaf2c push ebp
00deaf2d mov ebp esp
00deaf2f mov eax dword ptr [ebp + 8]
00deaf32 lea ecx [ebp + 0x10]
00deaf35 push ecx
00deaf36 push 0
00deaf38 push dword ptr [ebp + 0xc]
00deaf3b push 0x104
00deaf40 push eax
00deaf41 call 0xdeb038
00deaf46 add esp 0x14
00deaf49 pop ebp
00deaf4a ret
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
