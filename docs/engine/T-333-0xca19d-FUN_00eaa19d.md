# FUN_00eaa19d (0xca19d)

- Ticket: T-333
- RVA: `0xca19d` / VA: `0xeaa19d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 10 instructions
- Body SHA256: `f7f67e8b22fcc23be848dd353591e5035d784727f1f43be87c17c65183a7e13d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xca19d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca19d.txt`

<!-- procedure-contracts: 0xca19d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xac2bf (FUN_00e8c2bf)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xe8c2bf

## Supported behavioral claims
This body a 10-instruction body over 26 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xac2bf (FUN_00e8c2bf). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca19d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00eaa19d push esi
00eaa19e mov esi ecx
00eaa1a0 mov ecx dword ptr [esi + 0x3c]
00eaa1a3 call 0xdeb37d
00eaa1a8 mov ecx dword ptr [esi + 0x34]
00eaa1ab mov edx eax
00eaa1ad call 0xe8c2bf
00eaa1b2 mov dword ptr [esi + 0x38] eax
00eaa1b5 pop esi
00eaa1b6 ret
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
