# FUN_00e1e1ba (0x3e1ba)

- Ticket: T-626
- RVA: `0x3e1ba` / VA: `0xe1e1ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 33 instructions
- Body SHA256: `4606c3c0603e6269cd6420a2b3e691e524e34769db1e469c41a2d0fc5622a807`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-626-0x3e1ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e1ba.txt`

<!-- procedure-contracts: 0x3e1ba -->

## Observed static contract
- Direct callees observed: 0x3e71c (FUN_00e1e71c)
- Direct callers observed (1 total): 0x25bb1b (FUN_0103babc)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:4, pop:3, lea:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1e71c

## Supported behavioral claims
A 33-instruction body over 84 retained bytes with 1 observed direct caller. Mnemonic profile: mov:22, push:4, pop:3, lea:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3e71c (FUN_00e1e71c). Direct callers (sample): 0x25bb1b (FUN_0103babc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3e1ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00e1e1ba push ebp
00e1e1bb mov ebp esp
00e1e1bd push esi
00e1e1be mov esi dword ptr [ebp + 8]
00e1e1c1 push edi
00e1e1c2 mov edi ecx
00e1e1c4 lea eax [esi + 4]
00e1e1c7 push eax
00e1e1c8 lea ecx [edi + 4]
00e1e1cb call 0xe1e71c
00e1e1d0 mov eax dword ptr [esi + 0x18]
00e1e1d3 mov dword ptr [edi + 0x18] eax
00e1e1d6 mov eax dword ptr [esi + 0x1c]
00e1e1d9 mov dword ptr [edi + 0x1c] eax
00e1e1dc mov eax dword ptr [esi + 0x20]
00e1e1df mov dword ptr [edi + 0x20] eax
00e1e1e2 mov eax dword ptr [esi + 0x24]
00e1e1e5 mov dword ptr [edi + 0x24] eax
00e1e1e8 mov eax dword ptr [esi + 0x28]
00e1e1eb mov dword ptr [edi + 0x28] eax
00e1e1ee mov eax dword ptr [esi + 0x2c]
00e1e1f1 mov dword ptr [edi + 0x2c] eax
00e1e1f4 mov eax dword ptr [esi + 0x30]
00e1e1f7 mov dword ptr [edi + 0x30] eax
00e1e1fa mov eax dword ptr [esi + 0x34]
00e1e1fd mov dword ptr [edi + 0x34] eax
00e1e200 mov eax dword ptr [esi + 0x38]
00e1e203 mov dword ptr [edi + 0x38] eax
00e1e206 mov eax edi
00e1e208 pop edi
00e1e209 pop esi
00e1e20a pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t626.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t626.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-626` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
