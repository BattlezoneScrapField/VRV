# ~ExternalContextBase (0xd1e11)

- Ticket: T-338
- RVA: `0xd1e11` / VA: `0xeb1e11`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `d950493e1b35e9c5339d2e35417c8228599b3a76894f30f6325ee7b61df78f59`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd1e11.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1e11.txt`

<!-- procedure-contracts: 0xd1e11 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0xff4b (FUN_00deff45)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ea47, 0x123c034, 0x118c9f4, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xff4b (FUN_00deff45). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1e11; no runtime behavior is claimed.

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
00eb1e11 push ebp
00eb1e12 mov ebp esp
00eb1e14 push -1
00eb1e16 push 0x111ea47
00eb1e1b mov eax dword ptr fs:[0]
00eb1e21 push eax
00eb1e22 push esi
00eb1e23 mov eax dword ptr [0x123c034]
00eb1e28 xor eax ebp
00eb1e2a push eax
00eb1e2b lea eax [ebp - 0xc]
00eb1e2e mov dword ptr fs:[0] eax
00eb1e34 mov esi ecx
00eb1e36 mov dword ptr [esi] 0x118c9f4
00eb1e3c call 0xec0cbe
00eb1e41 mov ecx esi
00eb1e43 call 0xec0c79
00eb1e48 mov ecx dword ptr [ebp - 0xc]
00eb1e4b mov dword ptr fs:[0] ecx
00eb1e52 pop ecx
00eb1e53 pop esi
00eb1e54 leave
00eb1e55 ret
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
