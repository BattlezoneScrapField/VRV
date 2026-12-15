# OrderedList<RakNet::RakNetGUID,RakNet::NatPunchthroughServer::User*,&public:_static_int___cdecl_RakNet::NatPunchthroughServer::NatPunchthroughUserComp(struct_RakNet::RakNetGUID_const&,struct_RakNet::NatPunchthroughServer::User*_const&)> (0x2b7a1)

- Ticket: T-336
- RVA: `0x2b7a1` / VA: `0xe0b7a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 15 instructions
- Body SHA256: `07855fd6edd1f5b6239b177252b6a1cd30fb9a4e338fd44e4df8f1d6548c3702`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2b7a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b7a1.txt`

<!-- procedure-contracts: 0x2b7a1 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b96b (operator=), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x28989 (NatPunchthroughServer)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:8, call:3, push:2, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111a013, 0xe539f5, 0xe0b96b, 0xe539be

## Supported behavioral claims
This body a 15-instruction body over 48 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, call:3, push:2, xor:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2b96b (operator=), 0x739be (__EH_epilog3). Direct callers (sample): 0x28989 (NatPunchthroughServer). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b7a1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00e0b7a1 push 4
00e0b7a3 mov eax 0x111a013
00e0b7a8 call 0xe539f5
00e0b7ad mov esi ecx
00e0b7af mov dword ptr [ebp - 0x10] esi
00e0b7b2 xor eax eax
00e0b7b4 mov dword ptr [esi + 8] eax
00e0b7b7 mov dword ptr [esi] eax
00e0b7b9 mov dword ptr [esi + 4] eax
00e0b7bc push dword ptr [ebp + 8]
00e0b7bf mov dword ptr [ebp - 4] eax
00e0b7c2 call 0xe0b96b
00e0b7c7 mov eax esi
00e0b7c9 call 0xe539be
00e0b7ce ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
