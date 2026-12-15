# ~ExternalContextBase (0xde8fa)

- Ticket: T-337
- RVA: `0xde8fa` / VA: `0xebe8fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `8284fdc8ed7b49f480e1f5896c92f230815b197aaa92073474a668c7251f95ee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xde8fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde8fa.txt`

<!-- procedure-contracts: 0xde8fa -->

## Observed static contract
- Direct callees observed: 0xde063 (FUN_00ebe063), 0xa163f (FUN_00e8163f)
- Direct callers observed (3 total): 0x10da6 (FUN_00df0da0), 0x10dc8 (FUN_00df0dc2), 0x10dfd (FUN_00df0df7)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ee84, 0x123c034, 0x118e5e8, 0xebe063, 0xe8163f

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xde063 (FUN_00ebe063), 0xa163f (FUN_00e8163f). Direct callers (sample): 0x10da6 (FUN_00df0da0), 0x10dc8 (FUN_00df0dc2), 0x10dfd (FUN_00df0df7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xde8fa; no runtime behavior is claimed.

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
00ebe8fa push ebp
00ebe8fb mov ebp esp
00ebe8fd push -1
00ebe8ff push 0x111ee84
00ebe904 mov eax dword ptr fs:[0]
00ebe90a push eax
00ebe90b push esi
00ebe90c mov eax dword ptr [0x123c034]
00ebe911 xor eax ebp
00ebe913 push eax
00ebe914 lea eax [ebp - 0xc]
00ebe917 mov dword ptr fs:[0] eax
00ebe91d mov esi ecx
00ebe91f mov dword ptr [esi] 0x118e5e8
00ebe925 call 0xebe063
00ebe92a mov ecx esi
00ebe92c call 0xe8163f
00ebe931 mov ecx dword ptr [ebp - 0xc]
00ebe934 mov dword ptr fs:[0] ecx
00ebe93b pop ecx
00ebe93c pop esi
00ebe93d leave
00ebe93e ret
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
