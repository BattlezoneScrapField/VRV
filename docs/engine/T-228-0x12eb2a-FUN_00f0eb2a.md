# FUN_00f0eb2a (0x12eb2a)

- Ticket: T-228
- RVA: `0x12eb2a` / VA: `0xf0eb2a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 326 bytes, decoded 326 bytes, 97 instructions
- Body SHA256: `9d7e768940ee1e4e3e8f82b36d583f3aa087bc439765c4a14c681d30ebdc0ef9`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-228-0x12eb2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12eb2a.txt`

<!-- procedure-contracts: 0x12eb2a -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x1f3296 (FUN_00fd3296), 0x1f3296 (FUN_00fd3296), 0x15cce7 (FUN_00f3cce7), 0xa0621 (FUN_00e80621), 0x156342 (FUN_00f36342), 0x10aca (FUN_00df0aca), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x12eb04 (FUN_00f0e974)
- Mnemonic profile (top): mov:25, push:16, movss:13, call:7, pop:6, movups:4, movaps:4, and:3, xor:3, addss:3, mulss:3, test:2
- SSE/FPU mnemonics observed: addss, movss, mulss
- Stack/frame memory operands: 23
- Image immediates referenced (sample): 0x123c034, 0x119a70c, 0xfd3296, 0xf0eba6, 0x119a718, 0xfd3296, 0xf0ebdc, 0xf3cce7

## Supported behavioral claims
This body a 97-instruction routine. It calls 0x1f3296 twice with intervening eax tests, loads [eax+0x80]/[eax+0x84] with movss into locals, and reaches 0x15cce7, 0xa0621 and 0x156342. The scout census records 97 decoded instructions, 13 movss and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE object-state/comparison
family of BZCC 2.0.185. Several bodies reach the resolver 0xdeabb1; others
share 0x15cce7/0xa0621; 0x130ff3 and 0x13109a are parallel 55-instruction
bodies; 0x1315c1 is a 259-instruction ten-caller scope-framed body. All
groupings rest on observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 97)
```asm
00f0eb2a push ebx
00f0eb2b mov ebx esp
00f0eb2d push ecx
00f0eb2e push ecx
00f0eb2f and esp 0xfffffff0
00f0eb32 add esp 4
00f0eb35 push ebp
00f0eb36 mov ebp dword ptr [ebx + 4]
00f0eb39 mov dword ptr [esp + 4] ebp
00f0eb3d mov ebp esp
00f0eb3f sub esp 0x68
00f0eb42 mov eax dword ptr [0x123c034]
00f0eb47 xor eax ebp
00f0eb49 mov dword ptr [ebp - 4] eax
00f0eb4c push esi
00f0eb4d push edi
00f0eb4e mov edi ecx
00f0eb50 mov edx 0x119a70c
00f0eb55 push 0xa
00f0eb57 movups xmm0 xmmword ptr [edi + 0x50]
00f0eb5b mov eax dword ptr [edi + 0x478]
00f0eb61 movaps xmmword ptr [ebp - 0x50] xmm0
00f0eb65 movups xmm0 xmmword ptr [edi + 0x60]
00f0eb69 movaps xmmword ptr [ebp - 0x40] xmm0
00f0eb6d movups xmm0 xmmword ptr [edi + 0x70]
00f0eb71 mov esi dword ptr [eax + 0x2b9c]
00f0eb77 movaps xmmword ptr [ebp - 0x30] xmm0
00f0eb7b movups xmm0 xmmword ptr [edi + 0x80]
00f0eb82 mov dword ptr [ebp - 0x54] eax
00f0eb85 movaps xmmword ptr [ebp - 0x20] xmm0
00f0eb89 call 0xfd3296
00f0eb8e pop ecx
```

## Acceptance
The per-RVA result in [T-228 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t228.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t228.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
