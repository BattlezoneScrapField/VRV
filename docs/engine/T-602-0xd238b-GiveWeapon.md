# GiveWeapon (0xd238b)

- Ticket: T-602
- RVA: `0xd238b` / VA: `0xeb238b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 18 instructions
- Body SHA256: `286167e0455b7d0535396ee26006b703b7457502ca12326183c26992ddc262e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd238b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd238b.txt`

<!-- procedure-contracts: 0xd238b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x205515 (FUN_00fe5515), 0x1917da (FUN_00f717da)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, call:3, pop:3, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb23b2, 0xfe5515, 0xf717da

## Supported behavioral claims
A 18-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:3, call:3, pop:3, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x205515 (FUN_00fe5515), 0x1917da (FUN_00f717da). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd238b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eb238b push ebp
00eb238c mov ebp esp
00eb238e mov ecx dword ptr [ebp + 8]
00eb2391 push esi
00eb2392 call 0xdeb37d
00eb2397 mov esi eax
00eb2399 test esi esi
00eb239b je 0xeb23b2
00eb239d mov ecx dword ptr [ebp + 0x10]
00eb23a0 call 0xfe5515
00eb23a5 push dword ptr [ebp + 0xc]
00eb23a8 mov edx eax
00eb23aa mov ecx esi
00eb23ac call 0xf717da
00eb23b1 pop ecx
00eb23b2 pop esi
00eb23b3 pop ebp
00eb23b4 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
