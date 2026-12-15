# FUN_00e7c3db (0x9c3db)

- Ticket: T-327
- RVA: `0x9c3db` / VA: `0xe7c3db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 29 instructions
- Body SHA256: `1e98df25da34739c9da0f68a3386e5b724c6276733771e82cd66c0529d515fd4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x9c3db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9c3db.txt`

<!-- procedure-contracts: 0x9c3db -->

## Observed static contract
- Direct callees observed: 0x32eaf1 (FUN_0110eaf1), 0x32f78a (FUN_0110f78a), 0xb23e (FUN_00deb23e), 0x32f7af (FUN_0110f7af)
- Direct callers observed (3 total): 0x9c522 (FUN_00e7c51d), 0x9c9d8 (FUN_00e7c9b7), 0x9c9f5 (FUN_00e7c9b7)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:12, mov:4, call:4, pop:3, lea:2, test:1, je:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110eaf1, 0xe7c3fd, 0x11ccfe4, 0x11784d4, 0x110f78a, 0xdeb23e, 0x1178508, 0x110f7af

## Supported behavioral claims
This body a 29-instruction body over 79 retained bytes with 3 observed direct callers. Mnemonic profile: push:12, mov:4, call:4, pop:3, lea:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32eaf1 (FUN_0110eaf1), 0x32f78a (FUN_0110f78a), 0xb23e (FUN_00deb23e), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x9c522 (FUN_00e7c51d), 0x9c9d8 (FUN_00e7c9b7), 0x9c9f5 (FUN_00e7c9b7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9c3db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00e7c3db push ebp
00e7c3dc mov ebp esp
00e7c3de push esi
00e7c3df push edi
00e7c3e0 mov edi dword ptr [ebp + 8]
00e7c3e3 mov esi ecx
00e7c3e5 push edi
00e7c3e6 push 0
00e7c3e8 lea ecx [esi + 0x54]
00e7c3eb mov dword ptr [esi + 0x6c] edi
00e7c3ee call 0x110eaf1
00e7c3f3 test al al
00e7c3f5 je 0xe7c3fd
00e7c3f7 pop edi
00e7c3f8 pop esi
00e7c3f9 pop ebp
00e7c3fa ret 4
00e7c3fd push 7
00e7c3ff push 0x11ccfe4
00e7c404 push 0x90
00e7c409 push 0x11784d4
00e7c40e call 0x110f78a
00e7c413 add esp 0x10
00e7c416 lea ecx [esi + 0xc]
00e7c419 call 0xdeb23e
00e7c41e push eax
00e7c41f push edi
00e7c420 push 0x1178508
00e7c425 call 0x110f7af
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
