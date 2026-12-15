# ~ExternalContextBase (0xd0fd9)

- Ticket: T-338
- RVA: `0xd0fd9` / VA: `0xeb0fd9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `c5fda35040e21d82e4e8e090f5a662a6412253fe3e4ae19b31e10da2bb265d08`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd0fd9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd0fd9.txt`

<!-- procedure-contracts: 0xd0fd9 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0xfe22 (FUN_00defe1c)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e95a, 0x123c034, 0x118c7c8, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xfe22 (FUN_00defe1c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd0fd9; no runtime behavior is claimed.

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
00eb0fd9 push ebp
00eb0fda mov ebp esp
00eb0fdc push -1
00eb0fde push 0x111e95a
00eb0fe3 mov eax dword ptr fs:[0]
00eb0fe9 push eax
00eb0fea push esi
00eb0feb mov eax dword ptr [0x123c034]
00eb0ff0 xor eax ebp
00eb0ff2 push eax
00eb0ff3 lea eax [ebp - 0xc]
00eb0ff6 mov dword ptr fs:[0] eax
00eb0ffc mov esi ecx
00eb0ffe mov dword ptr [esi] 0x118c7c8
00eb1004 call 0xec0cbe
00eb1009 mov ecx esi
00eb100b call 0xec0c79
00eb1010 mov ecx dword ptr [ebp - 0xc]
00eb1013 mov dword ptr fs:[0] ecx
00eb101a pop ecx
00eb101b pop esi
00eb101c leave
00eb101d ret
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
