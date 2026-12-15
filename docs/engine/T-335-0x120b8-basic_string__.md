# basic_string<> (0x120b8)

- Ticket: T-335
- RVA: `0x120b8` / VA: `0xdf20b8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 12 instructions
- Body SHA256: `622117ff48cde8dfa89fc4cd52bf4d58e25a777ecb456cd19da223b89b79a13f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x120b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x120b8.txt`

<!-- procedure-contracts: 0x120b8 -->

## Observed static contract
- Direct callees observed: 0x1204d (FUN_00df204d)
- Direct callers observed (5 total): 0x2f429a (FUN_010d2c30), 0x2f441a (FUN_010d2c30), 0x2f45be (FUN_010d2c30), 0x2f474a (FUN_010d2c30), 0x2f6e1e (FUN_010d48d0)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, and:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdf204d

## Supported behavioral claims
This body a 12-instruction body over 29 retained bytes with 5 observed direct callers. Mnemonic profile: push:3, mov:3, and:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1204d (FUN_00df204d). Direct callers (sample): 0x2f429a (FUN_010d2c30), 0x2f441a (FUN_010d2c30), 0x2f45be (FUN_010d2c30), 0x2f474a (FUN_010d2c30), 0x2f6e1e (FUN_010d48d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x120b8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00df20b8 push ebp
00df20b9 mov ebp esp
00df20bb push esi
00df20bc push dword ptr [ebp + 8]
00df20bf mov esi ecx
00df20c1 and dword ptr [esi + 0x10] 0
00df20c5 and dword ptr [esi + 0x14] 0
00df20c9 call 0xdf204d
00df20ce mov eax esi
00df20d0 pop esi
00df20d1 pop ebp
00df20d2 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
