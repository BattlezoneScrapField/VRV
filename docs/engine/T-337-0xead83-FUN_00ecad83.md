# FUN_00ecad83 (0xead83)

- Ticket: T-337
- RVA: `0xead83` / VA: `0xecad83`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 37 instructions
- Body SHA256: `147ac0a559bab724886e1f6f30086cfa19eeb08e584d59afac87e9b89530c908`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xead83.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xead83.txt`

<!-- procedure-contracts: 0xead83 -->

## Observed static contract
- Direct callees observed: 0x24cc6e (FUN_0102cc6e), 0x1346e8 (FUN_00f146e8), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0x11773 (FUN_00df176d)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:14, push:8, call:4, test:2, je:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f38c, 0x123c034, 0x118f83c, 0x102cc6e, 0xecadc7, 0xecaddb, 0xf146e8, 0xec0c79

## Supported behavioral claims
This body a 37-instruction body over 109 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:8, call:4, test:2, je:2, pop:2, xor:1, lea:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x24cc6e (FUN_0102cc6e), 0x1346e8 (FUN_00f146e8), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0x11773 (FUN_00df176d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xead83; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00ecad83 push ebp
00ecad84 mov ebp esp
00ecad86 push -1
00ecad88 push 0x111f38c
00ecad8d mov eax dword ptr fs:[0]
00ecad93 push eax
00ecad94 push esi
00ecad95 mov eax dword ptr [0x123c034]
00ecad9a xor eax ebp
00ecad9c push eax
00ecad9d lea eax [ebp - 0xc]
00ecada0 mov dword ptr fs:[0] eax
00ecada6 mov esi ecx
00ecada8 mov ecx dword ptr [esi + 0x14]
00ecadab mov dword ptr [esi] 0x118f83c
00ecadb1 call 0x102cc6e
00ecadb6 mov ecx dword ptr [esi + 0x38]
00ecadb9 test ecx ecx
00ecadbb je 0xecadc7
00ecadbd mov eax dword ptr [ecx]
00ecadbf push 1
00ecadc1 call dword ptr [eax]
00ecadc3 and dword ptr [esi + 0x38] 0
00ecadc7 mov eax dword ptr [esi + 0x14]
00ecadca mov ecx dword ptr [eax + 0x4b8]
00ecadd0 test ecx ecx
00ecadd2 je 0xecaddb
00ecadd4 push 0
00ecadd6 call 0xf146e8
00ecaddb mov ecx esi
00ecaddd call 0xec0c79
00ecade2 mov ecx dword ptr [ebp - 0xc]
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
