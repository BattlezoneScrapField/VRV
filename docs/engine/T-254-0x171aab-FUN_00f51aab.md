# FUN_00f51aab (0x171aab)

- Ticket: T-254
- RVA: `0x171aab` / VA: `0xf51aab` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 783 bytes, decoded 783 bytes, 175 instructions
- Body SHA256: `ba8ad6d44c3b58456e32bd0afcb84e85f96b253538c38d7253ac9f3171602d24`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-254-0x171aab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x171aab.txt`

<!-- procedure-contracts: 0x171aab -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:0, jumps_conditional:16, jumps_direct:5, returns:1
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x238dd1 (FUN_01018dd1), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x1f58e (FUN_00dff58e), 0x3372c1 (FUN_011172c1), 0x21e7a7 (FUN_00ffe7a7), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total, sample): 0x172092 (FUN_00f51f49)
- Mnemonic profile (top): mov:50, push:18, movups:16, movss:15, call:14, cmp:10, movaps:9, jne:7, je:7, jmp:5, test:5, add:3
- SSE/FPU mnemonics observed: addss, comiss, movss, subss
- Stack/frame memory operands: 32
- Image immediates referenced (sample): 0x112267d, 0x1118d38, 0xf51daf, 0xf51daf, 0xf51b50, 0xf51b47, 0xf51b59, 0xf51ca5

## Supported behavioral claims
This body a 175-instruction routine with one caller. It has 50 mov, 18 push, 16 movups, 15 movss, 14 call, 10 cmp and 9 movaps instructions and an addss/comiss/movss/subss profile; the census records 14 direct calls, 16 conditional jumps, 5 direct jumps and one return. Resolved callees include __EH_prolog3_GS_align, 0x238dd1, 0x32c613, memset and 0x1f58e. The scout census records 175 decoded instructions over 783 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object-construction and
helper family of BZCC 2.0.185. Eleven of the twelve call memset (0x7458d), and
the 0x170e94/0x172c9b/0x171aab group adds EH prologue frames and memcpy with
SSE movss/mulss/addss field stores. 0x173220 (11 callers), 0x173d30 (12) and
0x173e08 (13) are the most-called helpers, each built on memset and short
direct-call chains. All groupings rest on observed call edges, operands and
mnemonics from the retained disassembly and scout census; no runtime game
behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 175)
```asm
00f51aab push 0x10
00f51aad push 0xe8
00f51ab2 mov eax 0x112267d
00f51ab7 call 0x1118d38
00f51abc mov esi ecx
00f51abe mov eax dword ptr [ebx + 8]
00f51ac1 xor edi edi
00f51ac3 mov ecx dword ptr [esi + 0x478]
00f51ac9 mov dword ptr [ebp - 0xac] eax
00f51acf mov dword ptr [ebp - 0xa4] ecx
00f51ad5 movups xmm0 xmmword ptr [eax + 0x50]
00f51ad9 mov edx dword ptr [eax + 0x2ec]
00f51adf movaps xmmword ptr [ebp - 0xa0] xmm0
00f51ae6 movups xmm0 xmmword ptr [eax + 0x60]
00f51aea movaps xmmword ptr [ebp - 0x90] xmm0
00f51af1 movups xmm0 xmmword ptr [eax + 0x70]
00f51af5 movaps xmmword ptr [ebp - 0x80] xmm0
00f51af9 movups xmm0 xmmword ptr [eax + 0x80]
00f51b00 movaps xmmword ptr [ebp - 0x70] xmm0
00f51b04 cmp dword ptr [esi + 0x804] edi
00f51b0a jne 0xf51daf
00f51b10 cmp dword ptr [esi + 0x800] edi
00f51b16 jne 0xf51daf
00f51b1c or dword ptr [esi + 0x2e8] 0x800
00f51b26 mov eax dword ptr [ecx + 0x2758]
00f51b2c mov dword ptr [ebp - 0xa8] eax
00f51b32 cmp eax 4
00f51b35 jne 0xf51b50
00f51b37 cmp edx 0x10
00f51b3a jne 0xf51b47
00f51b3c push 3
00f51b3e pop eax
```

## Acceptance
The per-RVA result in [T-254 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t254.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t254.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
