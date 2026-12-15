# ~OrderedList<RakNet::RakNetGUID,RakNet::NatPunchthroughServer::User*,&public:_static_int___cdecl_RakNet::NatPunchthroughServer::NatPunchthroughUserComp(struct_RakNet::RakNetGUID_const&,struct_RakNet::NatPunchthroughServer::User*_const&)> (0x2b7d1)

- Ticket: T-547
- RVA: `0x2b7d1` / VA: `0xe0b7d1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 9 instructions
- Body SHA256: `10c677e19c0517cebbfeaec73e60a34f635bf02b12b881d5cadfb979e6d2f371`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-547-0x2b7d1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b7d1.txt`

<!-- procedure-contracts: 0x2b7d1 -->

## Observed static contract
- Direct callees observed: 0x2c2f4 (Clear)
- Direct callers observed (1 total): 0x296ac2 (FUN_01076a5f)
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:4, mov:2, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b407c, 0xe0c2f4, 0xe0b5c8

## Supported behavioral claims
A 9-instruction body over 25 retained bytes with 1 observed direct caller. Mnemonic profile: push:4, mov:2, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x2c2f4 (Clear). Direct callers (sample): 0x296ac2 (FUN_01076a5f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b7d1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00e0b7d1 push esi
00e0b7d2 push 0x4b
00e0b7d4 push 0x11b407c
00e0b7d9 push 0
00e0b7db mov esi ecx
00e0b7dd call 0xe0c2f4
00e0b7e2 mov ecx esi
00e0b7e4 pop esi
00e0b7e5 jmp 0xe0b5c8
```

## Acceptance
The per-RVA result in [acceptance-t547.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t547.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-547` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
