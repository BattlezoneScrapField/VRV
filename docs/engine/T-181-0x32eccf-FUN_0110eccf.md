# FUN_0110eccf (0x32eccf)

- Ticket: T-181
- RVA: `0x32eccf` / VA: `0x110eccf` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 185 bytes, decoded 185 bytes, 64 instructions
- Body SHA256: `5ecdcfc014c691904002faa6579d5c07b712cd58d37944960eb1c275ac63e49d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-181-0x32eccf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32eccf.txt`

<!-- procedure-contracts: 0x32eccf -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:5, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0x520fd (FUN_00e3208f), 0x2fc575 (FUN_010dc510)
- Mnemonic profile (top): push:29, mov:11, lea:8, call:6, pop:3, xor:2, add:2, sub:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x123c034, 0x113373c, 0x1133958, 0xe52e4c

## Supported behavioral claims
This body a 64-instruction routine with stack cookie [0x123c034] that zeroes four stack buffers [ebp-0x30c] (size 4), [ebp-0x104] (size 0x100), [ebp-0x308] (size 0x104) and [ebp-0x204] (size 0x100) via indirect [0x113373c]. It then calls indirect [0x1133958] four times, formatting esi with width 4 into [ebp-0x30c], edi with 0x101 into [ebp-0x104], ebx with 0x105 into [ebp-0x308] and [ebp+0x10] with 0x101 into [ebp-0x204], each with -1. It checks the cookie via 0xe52e4c and returns. The scout census records 1 direct call site and 2 observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed string-formatting and lookup-table family. The format routines 0x32ea02 and 0x32eccf zero stack buffers through indirect helpers [0x1133738]/[0x113373c] and format arguments into them via [0x1133958] with widths 4, 0x101 and 0x105; 0x32f34f calls the in-set helper 0x32ea02 into a 0x104-byte buffer. The temporary-based routines 0x32ef82, 0x32efd0, 0x32f026, 0x32f3ce, 0x32f40d and 0x32f512 build a 0x20c/0x210-byte stack temporary with 0x110f55c and constant 0x12627d8, then reach in-set helpers 0x110f078, 0x110f46b, 0x110f4af, 0x110f453, indirect [0x1133754] or 0x110e891. The lookup routines 0x32f240 and 0x32f2d0 multiply two arguments with imul, call indirect [0x11330bc]/[0x1133198], check flag byte [object+0xc] bits 4/0x20/0x40 and reach the failure reporters 0x110ea84/0x110ea58 after indirect [0x1133164]. The tiny routine 0x32eab0 returns two dwords from indirect [0x11330fc]. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 64)
```asm
0110eccf push ebp
0110ecd0 mov ebp esp
0110ecd2 sub esp 0x310
0110ecd8 mov eax dword ptr [0x123c034]
0110ecdd xor eax ebp
0110ecdf mov dword ptr [ebp - 4] eax
0110ece2 mov eax dword ptr [ebp + 0x10]
0110ece5 push ebx
0110ece6 mov ebx dword ptr [ebp + 0xc]
0110ece9 push esi
0110ecea push edi
0110eceb mov edi dword ptr [ebp + 8]
0110ecee mov esi edx
0110ecf0 mov dword ptr [ebp - 0x310] eax
0110ecf6 mov edx 0x100
0110ecfb push edx
0110ecfc lea eax [ebp - 0x204]
0110ed02 push eax
0110ed03 push 0x104
0110ed08 lea eax [ebp - 0x308]
0110ed0e push eax
0110ed0f push edx
0110ed10 lea eax [ebp - 0x104]
0110ed16 push eax
0110ed17 push 3
0110ed19 lea eax [ebp - 0x30c]
0110ed1f push eax
0110ed20 push ecx
0110ed21 call dword ptr [0x113373c]
0110ed27 push -1
0110ed29 lea eax [ebp - 0x30c]
0110ed2f push eax
```

## Acceptance
The per-RVA result in [T-181 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t181.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t181.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
