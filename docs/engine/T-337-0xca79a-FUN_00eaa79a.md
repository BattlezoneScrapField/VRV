# FUN_00eaa79a (0xca79a)

- Ticket: T-337
- RVA: `0xca79a` / VA: `0xeaa79a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 16 instructions
- Body SHA256: `4a42eadc1956dede558a1089155dbe8826ea9fc18f2da76b2437a39cd392bc1b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xca79a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca79a.txt`

<!-- procedure-contracts: 0xca79a -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0xe0fcc (FUN_00ec0fcc)
- Direct callers observed (2 total): 0x1183f (FUN_00df1829), 0xcbc74 (FUN_00eabc50)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff9bd7, 0xff9bd7, 0xec0fcc

## Supported behavioral claims
This body a 16-instruction body over 43 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0xe0fcc (FUN_00ec0fcc). Direct callers (sample): 0x1183f (FUN_00df1829), 0xcbc74 (FUN_00eabc50). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca79a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eaa79a push ebp
00eaa79b mov ebp esp
00eaa79d push esi
00eaa79e mov esi ecx
00eaa7a0 mov ecx dword ptr [esi + 0x70]
00eaa7a3 call 0xff9bd7
00eaa7a8 mov ecx dword ptr [esi + 0x74]
00eaa7ab mov dword ptr [esi + 0x70] eax
00eaa7ae call 0xff9bd7
00eaa7b3 push dword ptr [ebp + 8]
00eaa7b6 mov ecx esi
00eaa7b8 mov dword ptr [esi + 0x74] eax
00eaa7bb call 0xec0fcc
00eaa7c0 pop esi
00eaa7c1 pop ebp
00eaa7c2 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
