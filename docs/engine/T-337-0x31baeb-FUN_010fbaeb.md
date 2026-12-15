# FUN_010fbaeb (0x31baeb)

- Ticket: T-337
- RVA: `0x31baeb` / VA: `0x10fbaeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 23 instructions
- Body SHA256: `5e21b404ee766c8077b2444a13a14b63bedd4d94173d3ededf1e97521f778ec0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x31baeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31baeb.txt`

<!-- procedure-contracts: 0x31baeb -->

## Observed static contract
- Direct callees observed: 0x59b84 (FUN_00e39b84)
- Direct callers observed (3 total): 0x31c28e (FUN_010fc155), 0x31c400 (FUN_010fc155), 0x31c445 (FUN_010fc155)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:2, sub:2, and:2, pop:2, je:1, jne:1, lea:1, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10fbb2e, 0x10fbb3a, 0xe39b84, 0x10fbb3a

## Supported behavioral claims
This body a 23-instruction body over 84 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:2, sub:2, and:2, pop:2, je:1, jne:1, lea:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x59b84 (FUN_00e39b84). Direct callers (sample): 0x31c28e (FUN_010fc155), 0x31c400 (FUN_010fc155), 0x31c445 (FUN_010fc155). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31baeb; no runtime behavior is claimed.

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
010fbaeb push ebp
010fbaec mov ebp esp
010fbaee mov eax dword ptr [ebp + 8]
010fbaf1 push esi
010fbaf2 mov esi ecx
010fbaf4 mov dword ptr [esi + 0x2bc] eax
010fbafa sub eax 1
010fbafd je 0x10fbb2e
010fbaff sub eax 1
010fbb02 jne 0x10fbb3a
010fbb04 lea ecx [esi + 0x4318]
010fbb0a call 0xe39b84
010fbb0f mov eax dword ptr [esi + 0x4328]
010fbb15 mov eax dword ptr [eax + 4]
010fbb18 and dword ptr [esi + 0x4330] 0
010fbb1f mov dword ptr [esi + 0x432c] eax
010fbb25 and dword ptr [esi + 0x4334] 0
010fbb2c jmp 0x10fbb3a
010fbb2e mov eax dword ptr [esi + 0x4314]
010fbb34 mov dword ptr [esi + 0x4310] eax
010fbb3a pop esi
010fbb3b pop ebp
010fbb3c ret 4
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
