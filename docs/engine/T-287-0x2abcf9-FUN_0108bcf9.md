# FUN_0108bcf9 (0x2abcf9)

- Ticket: T-287
- RVA: `0x2abcf9` / VA: `0x108bcf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 30 instructions
- Body SHA256: `0940dc3dea5136d37aa16d033d601c32e2cad4cb4e315334495d28620de785e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-287-0x2abcf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abcf9.txt`

<!-- procedure-contracts: 0x2abcf9 -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1e86e6 (FUN_00fc8699)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, xor:3, push:1, sub:1, lea:1, call:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 19
- Image immediates referenced: 0x123c034, 0x1010101, 0x1000001, 0x1010101, 0x1000001, 0x1010101, 0x1000001, 0x1010101

## Supported behavioral claims
This body a 30-instruction body over 133 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, xor:3, push:1, sub:1, lea:1, call:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1e86e6 (FUN_00fc8699). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abcf9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
0108bcf9 push ebp
0108bcfa mov ebp esp
0108bcfc sub esp 0x44
0108bcff mov eax dword ptr [0x123c034]
0108bd04 xor eax ebp
0108bd06 mov dword ptr [ebp - 4] eax
0108bd09 xor eax eax
0108bd0b mov dword ptr [ebp - 0x44] 0x1010101
0108bd12 mov dword ptr [ebp - 0x1c] eax
0108bd15 mov dword ptr [ebp - 0x18] eax
0108bd18 mov dword ptr [ebp - 0x14] eax
0108bd1b mov dword ptr [ebp - 0x10] eax
0108bd1e lea eax [edx + ecx*8]
0108bd21 mov ecx dword ptr [ebp - 4]
0108bd24 mov dword ptr [ebp - 0x40] 0x1000001
0108bd2b xor ecx ebp
0108bd2d mov dword ptr [ebp - 0x3c] 0x1010101
0108bd34 mov dword ptr [ebp - 0x38] 0x1000001
0108bd3b mov dword ptr [ebp - 0x34] 0x1010101
0108bd42 mov dword ptr [ebp - 0x30] 0x1000001
0108bd49 mov dword ptr [ebp - 0x2c] 0x1010101
0108bd50 mov dword ptr [ebp - 0x28] 0x1000000
0108bd57 mov dword ptr [ebp - 0x24] 0x10101
0108bd5e mov dword ptr [ebp - 0x20] 0x1000000
0108bd65 mov dword ptr [ebp - 0xc] 0x1010101
0108bd6c mov dword ptr [ebp - 8] 0x1000001
0108bd73 mov al byte ptr [ebp + eax - 0x44]
0108bd77 call 0xe52e4c
0108bd7c leave
0108bd7d ret
```

## Acceptance
The per-RVA result in [acceptance-t287.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t287.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-287` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
