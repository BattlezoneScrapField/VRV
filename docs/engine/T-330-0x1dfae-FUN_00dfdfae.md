# FUN_00dfdfae (0x1dfae)

- Ticket: T-330
- RVA: `0x1dfae` / VA: `0xdfdfae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 186 bytes, decoded 186 bytes, 56 instructions
- Body SHA256: `0e2c5f0355c0fae9c35ad033f101b1d53dba041864c2a359c8720ee6133194f9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1dfae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dfae.txt`

<!-- procedure-contracts: 0x1dfae -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1eb80 (FUN_00dfeb80), 0x1e86f (FUN_00dfe86f), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1f2c8 (FUN_00dff299), 0x1698d8 (FUN_00f4982c)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:31, push:8, call:5, lea:5, add:3, xor:2, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x1119791, 0xe539f5, 0xdfeb80, 0xdfe86f, 0x1133958, 0xe539be

## Supported behavioral claims
This body a 56-instruction body over 186 retained bytes with 2 observed direct callers. Mnemonic profile: mov:31, push:8, call:5, lea:5, add:3, xor:2, rep movsd:1, ret:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1eb80 (FUN_00dfeb80), 0x1e86f (FUN_00dfe86f), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f2c8 (FUN_00dff299), 0x1698d8 (FUN_00f4982c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dfae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00dfdfae push 0xc
00dfdfb0 mov eax 0x1119791
00dfdfb5 call 0xe539f5
00dfdfba mov ebx ecx
00dfdfbc mov dword ptr [ebp - 0x10] ebx
00dfdfbf mov edx dword ptr [ebp + 8]
00dfdfc2 lea edi [ebx + 0x44]
00dfdfc5 mov ecx 0x111
00dfdfca mov eax dword ptr [edx]
00dfdfcc lea esi [edx + 0x44]
00dfdfcf mov dword ptr [ebx] eax
00dfdfd1 rep movsd dword ptr es:[edi] dword ptr [esi]
00dfdfd3 mov eax dword ptr [edx + 0x488]
00dfdfd9 mov edi dword ptr [ebp - 0x10]
00dfdfdc mov dword ptr [ebx + 0x488] eax
00dfdfe2 add edi 0x494
00dfdfe8 mov eax dword ptr [edx + 0x48c]
00dfdfee mov dword ptr [ebx + 0x48c] eax
00dfdff4 mov eax dword ptr [edx + 0x490]
00dfdffa mov dword ptr [ebx + 0x490] eax
00dfe000 lea esi [edi + 4]
00dfe003 mov dword ptr [ebp - 0x14] edi
00dfe006 lea ebx [edx + 0x494]
00dfe00c mov eax dword ptr [ebx]
00dfe00e mov dword ptr [edi] eax
00dfe010 xor eax eax
00dfe012 push eax
00dfe013 push eax
00dfe014 mov dword ptr [ebp - 0x18] esi
00dfe017 mov dword ptr [esi] eax
00dfe019 mov dword ptr [esi + 4] eax
00dfe01c call 0xdfeb80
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
