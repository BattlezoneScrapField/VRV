# FUN_0109dae0 (0x2bdae0)

- Ticket: T-210
- RVA: `0x2bdae0` / VA: `0x109dae0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 63 instructions
- Body SHA256: `387571dbf2cf5d588b82557dc652d3ec700c1e066419a02f509e08cb4d4de6b1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-210-0x2bdae0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2bdae0.txt`

<!-- procedure-contracts: 0x2bdae0 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:14, jumps_direct:3, returns:1
- Direct callees observed: 0x2bcc50 (FUN_0109cc50)
- Direct callers observed (1 total, sample): 0xfc063 (FUN_00edc044)
- Mnemonic profile (top): mov:19, test:12, je:10, jne:4, push:3, nop:3, jmp:3, pop:3, cmp:2, and:1, call:1, xor:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x1258274, 0x109db77, 0x109db07, 0x109db00, 0x109db77, 0x109db20, 0x109db12, 0x109db77

## Supported behavioral claims
This body a 63-instruction 8-byte-aligned routine. It reads the pointer [0x1258274], exits when null or when [esi+8] is null, and reaches the shared helper 0x109cc50 with multiple test/je/jne gates. The scout census records 63 decoded instructions, the two null gates and the one call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE math and vector-initializer
family of BZCC 2.0.185. The shared helper 0x109cc50 is called by 0x2bb2a0,
0x2bb4b0, 0x2bdae0, 0x2be0b0 and 0x2be180; 0x109e180 is reached by 0x2baeb0
and 0x2bb2a0. The SSE group uses movd/cvtdq2ps, mulss/divss, ucomiss/lahf and
the libm tanf/atanf routines with the integer constants [0x65ee494]/[0x65ee498].
0x2baeb0 and 0x2c1520 are memset-heavy initializers, and 0x2c1ee0 allocates a
0xec-byte object. All groupings rest on observed call edges, operands and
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

## Disassembly excerpt (first 32 instructions of 63)
```asm
0109dae0 push ebp
0109dae1 mov ebp esp
0109dae3 and esp 0xfffffff8
0109dae6 push esi
0109dae7 mov esi dword ptr [0x1258274]
0109daed push edi
0109daee test esi esi
0109daf0 je 0x109db77
0109daf6 mov eax dword ptr [esi + 8]
0109daf9 test eax eax
0109dafb je 0x109db07
0109dafd nop dword ptr [eax]
0109db00 mov eax dword ptr [eax + 8]
0109db03 test eax eax
0109db05 jne 0x109db00
0109db07 test esi esi
0109db09 je 0x109db77
0109db0b mov eax dword ptr [esi + 8]
0109db0e test eax eax
0109db10 je 0x109db20
0109db12 mov esi eax
0109db14 mov eax dword ptr [esi + 8]
0109db17 test eax eax
0109db19 jne 0x109db12
0109db1b nop dword ptr [eax + eax]
0109db20 test esi esi
0109db22 je 0x109db77
0109db24 mov edi dword ptr [esi + 4]
0109db27 test edi edi
0109db29 je 0x109db77
0109db2b mov ecx edi
0109db2d call 0x109cc50
```

## Acceptance
The per-RVA result in [T-210 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t210.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t210.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
