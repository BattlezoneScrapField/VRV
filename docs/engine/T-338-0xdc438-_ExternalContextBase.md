# ~ExternalContextBase (0xdc438)

- Ticket: T-338
- RVA: `0xdc438` / VA: `0xebc438`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `85bbcedfdc90a8bc8647bb3a1b8461917405e067823bae715f6080cb382e80de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdc438.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc438.txt`

<!-- procedure-contracts: 0xdc438 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0x10bbc (FUN_00df0bb6)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ec34, 0x123c034, 0x118dd00, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0x10bbc (FUN_00df0bb6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdc438; no runtime behavior is claimed.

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
00ebc438 push ebp
00ebc439 mov ebp esp
00ebc43b push -1
00ebc43d push 0x111ec34
00ebc442 mov eax dword ptr fs:[0]
00ebc448 push eax
00ebc449 push esi
00ebc44a mov eax dword ptr [0x123c034]
00ebc44f xor eax ebp
00ebc451 push eax
00ebc452 lea eax [ebp - 0xc]
00ebc455 mov dword ptr fs:[0] eax
00ebc45b mov esi ecx
00ebc45d mov dword ptr [esi] 0x118dd00
00ebc463 call 0xec0cbe
00ebc468 mov ecx esi
00ebc46a call 0xec0c79
00ebc46f mov ecx dword ptr [ebp - 0xc]
00ebc472 mov dword ptr fs:[0] ecx
00ebc479 pop ecx
00ebc47a pop esi
00ebc47b leave
00ebc47c ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
