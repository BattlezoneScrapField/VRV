# FUN_00f2aab8 (0x14aab8)

- Ticket: T-516
- RVA: `0x14aab8` / VA: `0xf2aab8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 21 instructions
- Body SHA256: `83376b9e8b75aacd8044b16dba778575b304a7178547ce730b4b197171f30e6c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x14aab8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14aab8.txt`

<!-- procedure-contracts: 0x14aab8 -->

## Observed static contract
- Direct callees observed: 0x7366c (`eh_vector_destructor_iterator')
- Direct callers observed (2 total): 0x127908 (FUN_00f078f9), 0x161396 (FUN_00f41387)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:9, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112161e, 0x123c034, 0xdfc6fc, 0xe5366c

## Supported behavioral claims
A 21-instruction body over 65 retained bytes with 2 observed direct callers. Mnemonic profile: push:9, mov:6, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7366c (`eh_vector_destructor_iterator'). Direct callers (sample): 0x127908 (FUN_00f078f9), 0x161396 (FUN_00f41387). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14aab8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00f2aab8 push ebp
00f2aab9 mov ebp esp
00f2aabb push -1
00f2aabd push 0x112161e
00f2aac2 mov eax dword ptr fs:[0]
00f2aac8 push eax
00f2aac9 mov eax dword ptr [0x123c034]
00f2aace xor eax ebp
00f2aad0 push eax
00f2aad1 lea eax [ebp - 0xc]
00f2aad4 mov dword ptr fs:[0] eax
00f2aada push 0xdfc6fc
00f2aadf push 0x10
00f2aae1 push 0xc4
00f2aae6 push ecx
00f2aae7 call 0xe5366c
00f2aaec mov ecx dword ptr [ebp - 0xc]
00f2aaef mov dword ptr fs:[0] ecx
00f2aaf6 pop ecx
00f2aaf7 leave
00f2aaf8 ret
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
