# FUN_00e3fba0 (0x5fba0)

- Ticket: T-194
- RVA: `0x5fba0` / VA: `0xe3fba0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 316 bytes, decoded 316 bytes, 115 instructions
- Body SHA256: `e86e666719047ccebbf1b45a5e6e414a98037409337a694f6e2c87c0d85bef72`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-194-0x5fba0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5fba0.txt`

<!-- procedure-contracts: 0x5fba0 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:2, jumps_conditional:9, jumps_direct:2, returns:1
- Direct callees observed: 0x5dd64 (FUN_00e3dd64), 0x5fb44 (FUN_00e3fb44), 0x5d131 (FUN_00e3d131), 0x5de5e (FUN_00e3de5e), 0x623a3 (FUN_00e423a3), 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:42, push:17, call:10, pop:6, xor:5, lea:5, test:5, cmp:4, inc:3, add:3, je:3, jne:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 32
- Image immediates referenced (sample): 0x123c034, 0xe3fccf, 0x11335dc, 0xe3dd64, 0xe3fccd, 0x12593a0, 0xe3fccd, 0xe3fc61

## Supported behavioral claims
This body a 115-instruction cookie-framed mode-4 handler. It reads the object [ebp+0xc], takes ebx=[ebp+8] into a stack local, compares [eax+0x24] against 4 and on a match loads [eax+0x20] before further calls; a mismatch branches to 0xe3fccf. The scout census records 115 decoded instructions, the mode gate and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced mode-dispatch family of BZCC
2.0.185. Every member opens with a stack cookie [0x123c034] (several with an
8-byte-aligned frame) and reads the object argument [ebp+0xc] to test the field
[object+0x24] as a mode. Individual members handle specific modes: 0x5edd0 mode
1, 0x5eec9 mode 2, 0x5f6c5 and 0x60865 mode 3, 0x5fba0 and 0x60132 mode 4,
0x5fd64 mode 5 and 0x5f8e1 mode 8; 0x5f789 requires mode >= 2 with a range check,
while 0x5ec2e, 0x5f022 and 0x5f116 are cookie-framed routines over several
stack arguments without a single mode gate in the first instructions. On their
matched branches they load the adjacent field [object+0x20] and make further
calls. All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 115)
```asm
00e3fba0 push ebp
00e3fba1 mov ebp esp
00e3fba3 sub esp 0x3c
00e3fba6 mov eax dword ptr [0x123c034]
00e3fbab xor eax ebp
00e3fbad mov dword ptr [ebp - 4] eax
00e3fbb0 mov eax dword ptr [ebp + 0xc]
00e3fbb3 push ebx
00e3fbb4 mov ebx dword ptr [ebp + 8]
00e3fbb7 mov dword ptr [ebp - 0x34] ebx
00e3fbba cmp dword ptr [eax + 0x24] 4
00e3fbbe jne 0xe3fccf
00e3fbc4 mov eax dword ptr [eax + 0x20]
00e3fbc7 push esi
00e3fbc8 push edi
00e3fbc9 push 0xc
00e3fbcb mov ecx dword ptr [eax + 4]
00e3fbce xor edi edi
00e3fbd0 mov esi dword ptr [eax + 8]
00e3fbd3 mov eax dword ptr [eax + 0xc]
00e3fbd6 mov dword ptr [ebp - 0x28] eax
00e3fbd9 lea eax [ebp - 0x24]
00e3fbdc push edi
00e3fbdd push eax
00e3fbde mov dword ptr [ebp - 0x38] ecx
00e3fbe1 call dword ptr [0x11335dc]
00e3fbe7 lea eax [ebp - 0x24]
00e3fbea mov dword ptr [ebp - 0x24] 0xc
00e3fbf1 xor edx edx
00e3fbf3 mov dword ptr [ebp - 0x20] esi
00e3fbf6 push eax
00e3fbf7 inc edx
```

## Acceptance
The per-RVA result in [T-194 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t194.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t194.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
