# ~MemoryPool<RakNet::RemoteClient*> (0x2b9fa)

- Ticket: T-336
- RVA: `0x2b9fa` / VA: `0xe0b9fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 19 instructions
- Body SHA256: `88b499b7d4b0d0c0bc4665b3c02613e6f52792c41c86598fdbdf4cda8bbf597a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2b9fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b9fa.txt`

<!-- procedure-contracts: 0x2b9fa -->

## Observed static contract
- Direct callees observed: 0x2c37e (Clear)
- Direct callers observed (1 total): 0x2ab604 (FUN_0108b54c)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1119420, 0x123c034, 0x11b40bc, 0xe0c37e

## Supported behavioral claims
This body a 19-instruction body over 59 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c37e (Clear). Direct callers (sample): 0x2ab604 (FUN_0108b54c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b9fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e0b9fa push ebp
00e0b9fb mov ebp esp
00e0b9fd push -1
00e0b9ff push 0x1119420
00e0ba04 mov eax dword ptr fs:[0]
00e0ba0a push eax
00e0ba0b mov eax dword ptr [0x123c034]
00e0ba10 xor eax ebp
00e0ba12 push eax
00e0ba13 lea eax [ebp - 0xc]
00e0ba16 mov dword ptr fs:[0] eax
00e0ba1c push 0x5b
00e0ba1e push 0x11b40bc
00e0ba23 call 0xe0c37e
00e0ba28 mov ecx dword ptr [ebp - 0xc]
00e0ba2b mov dword ptr fs:[0] ecx
00e0ba32 pop ecx
00e0ba33 leave
00e0ba34 ret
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
