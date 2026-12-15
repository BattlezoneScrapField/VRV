# FUN_00ecbff3 (0xebff3)

- Ticket: T-337
- RVA: `0xebff3` / VA: `0xecbff3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `6b3faf0dc7ce3185b53dd0ceedabb023df42a7d0c8ab30ebee1bd219258e7e7d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xebff3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xebff3.txt`

<!-- procedure-contracts: 0xebff3 -->

## Observed static contract
- Direct callees observed: 0xebed2 (FUN_00ecbed2), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x11b89 (FUN_00df1b83)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f581, 0x123c034, 0x11901b0, 0xecbed2, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xebed2 (FUN_00ecbed2), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x11b89 (FUN_00df1b83). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xebff3; no runtime behavior is claimed.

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
00ecbff3 push ebp
00ecbff4 mov ebp esp
00ecbff6 push -1
00ecbff8 push 0x111f581
00ecbffd mov eax dword ptr fs:[0]
00ecc003 push eax
00ecc004 push esi
00ecc005 mov eax dword ptr [0x123c034]
00ecc00a xor eax ebp
00ecc00c push eax
00ecc00d lea eax [ebp - 0xc]
00ecc010 mov dword ptr fs:[0] eax
00ecc016 mov esi ecx
00ecc018 mov dword ptr [esi] 0x11901b0
00ecc01e call 0xecbed2
00ecc023 mov ecx esi
00ecc025 mov dword ptr [esi + 0x11c] 0x13
00ecc02f call 0xec6af8
00ecc034 mov ecx dword ptr [ebp - 0xc]
00ecc037 mov dword ptr fs:[0] ecx
00ecc03e pop ecx
00ecc03f pop esi
00ecc040 leave
00ecc041 ret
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
