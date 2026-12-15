# FUN_0108dca1 (0x2adca1)

- Ticket: T-196
- RVA: `0x2adca1` / VA: `0x108dca1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 477 bytes, decoded 477 bytes, 178 instructions
- Body SHA256: `6e954839df6fa01b21592e06895b68c5d22cd20e8d4d64af1e6a7ff212481c36`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-196-0x2adca1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2adca1.txt`

<!-- procedure-contracts: 0x2adca1 -->

## Observed static contract
- Branches: calls_direct:15, calls_indirect:0, jumps_conditional:21, jumps_direct:4, returns:1
- Direct callees observed: 0x2ad322 (FUN_0108d322), 0x293ad4 (FUN_01073ad4), 0x4770e (FUN_00e2770e), 0x293410 (FUN_01073410), 0x4aa97 (FUN_00e2aa97), 0x4aa97 (FUN_00e2aa97), 0x4aa97 (FUN_00e2aa97), 0x2934ac (FUN_010734ac)
- Direct callers observed (2 total, sample): 0x2b0032 (FUN_0108f8f5), 0x2b07f7 (FUN_0108f8f5)
- Mnemonic profile (top): mov:47, push:29, je:16, call:15, lea:15, cmp:13, test:8, pop:6, add:5, sub:4, and:4, jmp:4
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 13
- Image immediates referenced (sample): 0x108de74, 0x108d322, 0x108de74, 0x1073ad4, 0xe2770e, 0x1073410, 0x108dd53, 0x108dd53

## Supported behavioral claims
This body a 178-instruction range-checked record builder. It takes edi=[esp+0x18], computes [edi]-[edi+8], requires the result >= 0x20, calls the allocator 0x108d322 into esi and then copies/fills fields. The scout census records 178 decoded instructions, the 0x20-byte bound check and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced record/string construction
family of BZCC 2.0.185. The seed 0x2ad9ff sets [ebx+0x14]=1 and calls the helper
0x108dfc9. Several members allocate or initialize records: 0x2aa902 allocates
0xc bytes through 0xe539f5 with source constant 0x112b765; 0x2ad66a calls the
in-family allocator 0x108d322 and stores stack arguments into +0x28/+0x2c and
zeros +0x44/+0x18/+0x30/+0x34; 0x2ad751 calls the initializer 0x108d66a;
0x2adca1 range-checks a 0x20-byte input before calling 0x108d322. 0x2ad4b8 scans
a NUL-terminated table at [edi+0xf00]/[edi+0xf04] and 0x2ae2b6 iterates a 0x8a8
table bounded by [edi+0x8ac]. 0x2ab54c and 0x2b08d3 are SEH-framed routines with
handlers 0x112b83c/0x112bb11. 0x2ae070 runs a loop bounded by 0x3e8; 0x2af666
dispatches on a selector bounded by 7; 0x2ad83f converts a stack string.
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

## Disassembly excerpt (first 32 instructions of 178)
```asm
0108dca1 push ecx
0108dca2 push ebx
0108dca3 push ebp
0108dca4 push esi
0108dca5 push edi
0108dca6 mov edi dword ptr [esp + 0x18]
0108dcaa mov ebp ecx
0108dcac mov byte ptr [esp + 0x13] 0
0108dcb1 mov eax dword ptr [edi]
0108dcb3 sub eax dword ptr [edi + 8]
0108dcb6 cmp eax 0x20
0108dcb9 jb 0x108de74
0108dcbf call 0x108d322
0108dcc4 mov esi eax
0108dcc6 test esi esi
0108dcc8 je 0x108de74
0108dcce mov eax dword ptr [esp + 0x1c]
0108dcd2 mov dword ptr [esi + 0x28] eax
0108dcd5 mov eax dword ptr [esp + 0x20]
0108dcd9 mov dword ptr [esi + 0x2c] eax
0108dcdc mov ecx dword ptr [edi + 8]
0108dcdf push 7
0108dce1 pop ebx
0108dce2 push 1
0108dce4 lea eax [ecx - 1]
0108dce7 and eax ebx
0108dce9 sub ecx eax
0108dceb lea eax [esp + 0x1c]
0108dcef add ecx ebx
0108dcf1 push 3
0108dcf3 mov dword ptr [edi + 8] ecx
0108dcf6 mov ecx edi
```

## Acceptance
The per-RVA result in [T-196 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t196.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t196.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
