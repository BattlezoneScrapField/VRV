# FUN_00dedcf9 (0xdcf9)

- Ticket: T-209
- RVA: `0xdcf9` / VA: `0xdedcf9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 28 instructions
- Body SHA256: `9dc2d0075a8de97f2ca85680ca1a82f46f5b16d157fa62856395c9a56343d5e5`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-209-0xdcf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdcf9.txt`

<!-- procedure-contracts: 0xdcf9 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb7f0 (FUN_00deb7f0), 0xb4bb (FUN_00deb4bb), 0x739be (__EH_epilog3)
- Direct callers observed (7 total, sample): 0x356ff (FUN_00e156d0), 0xb1e59 (unnamed), 0xb224d (FUN_00e9221f), 0xb22ba (FUN_00e92292), 0xb2e12 (unnamed), 0xb3206 (FUN_00e931d8)
- Mnemonic profile (top): mov:16, push:4, call:4, xor:1, and:1, lea:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x111929d, 0xe539f5, 0xdeb7f0, 0xdeb4bb, 0xe539be

## Supported behavioral claims
This body a 28-instruction SEH-framed constructor structurally identical to 0xb467. It allocates via 0xe539f5 with the constant 8, zeroes [edi], and calls 0xdeb7f0 and the in-family 0xdeb4bb before __EH_epilog3. The scout census records 28 decoded instructions and the four call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-constructor and numeric
conversion family of BZCC 2.0.185. The shared record helper 0xdeb4bb is called
by 0xb467, 0xb949, 0xdbc0 and 0xdcf9; 0xdeb7f0 is shared by 0xb467, 0xb9d9,
0xdcf9, 0xe05b and 0xe07d. 0xb467 and 0xdcf9 are structurally identical SEH
constructors, as are the record-copy helpers 0xb9d9, 0xe05b and 0xe07d.
0xb949 and 0xdfcd use movd/cvtdq2pd/addsd for integer-to-float conversion and
0xdbc0 uses divss/mulss/addss. 0xbc6c and 0xbd77 are SEH catch frames.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 28)
```asm
00dedcf9 push 8
00dedcfb mov eax 0x111929d
00dedd00 call 0xe539f5
00dedd05 mov edi ecx
00dedd07 mov dword ptr [ebp - 0x10] edi
00dedd0a xor ebx ebx
00dedd0c mov dword ptr [ebp - 0x14] edi
00dedd0f and dword ptr [edi] 0
00dedd12 lea esi [edi + 4]
00dedd15 push ebx
00dedd16 push ebx
00dedd17 mov dword ptr [ebp - 0x10] esi
00dedd1a mov dword ptr [esi] ebx
00dedd1c mov dword ptr [esi + 4] ebx
00dedd1f call 0xdeb7f0
00dedd24 mov dword ptr [esi] eax
00dedd26 mov dword ptr [ebp - 4] ebx
00dedd29 mov dword ptr [edi + 0xc] ebx
00dedd2c mov dword ptr [edi + 0x10] ebx
00dedd2f mov dword ptr [edi + 0x14] ebx
00dedd32 mov byte ptr [ebp - 4] 1
00dedd36 mov ecx edi
00dedd38 push 8
00dedd3a mov dword ptr [edi] 0x3f800000
00dedd40 call 0xdeb4bb
00dedd45 mov eax edi
00dedd47 call 0xe539be
00dedd4c ret
```

## Acceptance
The per-RVA result in [T-209 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t209.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t209.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
