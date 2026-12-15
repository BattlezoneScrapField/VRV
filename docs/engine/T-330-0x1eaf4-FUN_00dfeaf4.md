# FUN_00dfeaf4 (0x1eaf4)

- Ticket: T-330
- RVA: `0x1eaf4` / VA: `0xdfeaf4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 37 instructions
- Body SHA256: `a98a4497cf09d3614963769d1984f9cbebeccd28c6415ad5718f93b97b6898ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1eaf4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eaf4.txt`

<!-- procedure-contracts: 0x1eaf4 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1eba4 (FUN_00dfeba4), 0x1f19a (FUN_00dff19a), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1f3a6 (FUN_00dff377), 0x169c4e (FUN_00f4982c)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:20, push:5, call:4, lea:3, xor:2, pop:1, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x1119816, 0xe539f5, 0xdfeba4, 0xdff19a, 0xe539be

## Supported behavioral claims
This body a 37-instruction body over 101 retained bytes with 2 observed direct callers. Mnemonic profile: mov:20, push:5, call:4, lea:3, xor:2, pop:1, rep movsd:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1eba4 (FUN_00dfeba4), 0x1f19a (FUN_00dff19a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f3a6 (FUN_00dff377), 0x169c4e (FUN_00f4982c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eaf4; no runtime behavior is claimed.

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
00dfeaf4 push 8
00dfeaf6 mov eax 0x1119816
00dfeafb call 0xe539f5
00dfeb00 mov edx ecx
00dfeb02 mov dword ptr [ebp - 0x10] edx
00dfeb05 mov eax dword ptr [ebp + 8]
00dfeb08 mov edi edx
00dfeb0a push 8
00dfeb0c pop ecx
00dfeb0d mov esi eax
00dfeb0f rep movsd dword ptr es:[edi] dword ptr [esi]
00dfeb11 lea edi [edx + 0x20]
00dfeb14 mov dword ptr [ebp + 8] edi
00dfeb17 lea ebx [eax + 0x20]
00dfeb1a mov eax dword ptr [ebx]
00dfeb1c lea esi [edi + 4]
00dfeb1f mov dword ptr [edi] eax
00dfeb21 xor eax eax
00dfeb23 push eax
00dfeb24 push eax
00dfeb25 mov dword ptr [ebp - 0x14] esi
00dfeb28 mov dword ptr [esi] eax
00dfeb2a mov dword ptr [esi + 4] eax
00dfeb2d call 0xdfeba4
00dfeb32 mov dword ptr [esi] eax
00dfeb34 xor eax eax
00dfeb36 mov dword ptr [ebp - 4] eax
00dfeb39 mov dword ptr [edi + 0xc] eax
00dfeb3c mov dword ptr [edi + 0x10] eax
00dfeb3f mov dword ptr [edi + 0x14] eax
00dfeb42 push ebx
00dfeb43 mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
