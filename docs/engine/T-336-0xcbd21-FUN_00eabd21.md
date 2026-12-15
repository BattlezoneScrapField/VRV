# FUN_00eabd21 (0xcbd21)

- Ticket: T-336
- RVA: `0xcbd21` / VA: `0xeabd21`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `88b9a472b9e75c08125418935130345d4d278227d6b6a7be40cb0064f01b39f2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcbd21.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbd21.txt`

<!-- procedure-contracts: 0xcbd21 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc)
- Direct callers observed (3 total): 0xf8ef (`scalar_deleting_destructor'), 0xf914 (FUN_00def90e), 0xf94c (FUN_00def946)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e486, 0x123c034, 0x118b340, 0xec0cbe, 0xeaa5dc

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc). Direct callers (sample): 0xf8ef (`scalar_deleting_destructor'), 0xf914 (FUN_00def90e), 0xf94c (FUN_00def946). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbd21; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eabd21 push ebp
00eabd22 mov ebp esp
00eabd24 push -1
00eabd26 push 0x111e486
00eabd2b mov eax dword ptr fs:[0]
00eabd31 push eax
00eabd32 push esi
00eabd33 mov eax dword ptr [0x123c034]
00eabd38 xor eax ebp
00eabd3a push eax
00eabd3b lea eax [ebp - 0xc]
00eabd3e mov dword ptr fs:[0] eax
00eabd44 mov esi ecx
00eabd46 mov dword ptr [esi] 0x118b340
00eabd4c call 0xec0cbe
00eabd51 and dword ptr [esi + 0x20] 0
00eabd55 mov ecx esi
00eabd57 call 0xeaa5dc
00eabd5c mov ecx dword ptr [ebp - 0xc]
00eabd5f mov dword ptr fs:[0] ecx
00eabd66 pop ecx
00eabd67 pop esi
00eabd68 leave
00eabd69 ret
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
