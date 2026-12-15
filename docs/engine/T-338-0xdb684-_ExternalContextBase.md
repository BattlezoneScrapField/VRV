# ~ExternalContextBase (0xdb684)

- Ticket: T-338
- RVA: `0xdb684` / VA: `0xebb684`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `48a5a5bf9e3bd37cf1766096a39c3745851a40b16d683fdad2e67eae0b9de193`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdb684.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb684.txt`

<!-- procedure-contracts: 0xdb684 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0x10b43 (FUN_00df0b3d)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111eb72, 0x123c034, 0x118db54, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0x10b43 (FUN_00df0b3d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdb684; no runtime behavior is claimed.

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
00ebb684 push ebp
00ebb685 mov ebp esp
00ebb687 push -1
00ebb689 push 0x111eb72
00ebb68e mov eax dword ptr fs:[0]
00ebb694 push eax
00ebb695 push esi
00ebb696 mov eax dword ptr [0x123c034]
00ebb69b xor eax ebp
00ebb69d push eax
00ebb69e lea eax [ebp - 0xc]
00ebb6a1 mov dword ptr fs:[0] eax
00ebb6a7 mov esi ecx
00ebb6a9 mov dword ptr [esi] 0x118db54
00ebb6af call 0xec0cbe
00ebb6b4 mov ecx esi
00ebb6b6 call 0xec0c79
00ebb6bb mov ecx dword ptr [ebp - 0xc]
00ebb6be mov dword ptr fs:[0] ecx
00ebb6c5 pop ecx
00ebb6c6 pop esi
00ebb6c7 leave
00ebb6c8 ret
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
