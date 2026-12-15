# FUN_00fac29f (0x1cc29f)

- Ticket: T-198
- RVA: `0x1cc29f` / VA: `0xfac29f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 905 bytes, decoded 905 bytes, 252 instructions
- Body SHA256: `dbbd13a2c25735f8382aa99333753b611f9afe822aad4d4f901a2cab51649897`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cc29f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cc29f.txt`

<!-- procedure-contracts: 0x1cc29f -->

## Observed static contract
- Branches: calls_direct:24, calls_indirect:5, jumps_conditional:25, jumps_direct:3, returns:1
- Direct callees observed: 0x1ce9a2 (FUN_00fae9a2), 0x1cc7e8 (FUN_00fac7e8), 0x1cc628 (FUN_00fac628), 0x318e53 (FUN_010f8e53), 0x1cfaaf (FUN_00fafaaf), 0x10844 (FUN_00df0844), 0x318e7e (FUN_010f8e7e), 0x318847 (FUN_010f8847)
- Direct callers observed (5 total, sample): 0x1c6ff4 (FUN_00fa6de0), 0x1c70d0 (FUN_00fa7005), 0x1c8353 (FUN_00fa81a4), 0x1c91d2 (FUN_00fa8c86), 0x1c9e47 (FUN_00fa9df9)
- Mnemonic profile (top): mov:80, push:33, call:29, cmp:19, add:11, je:10, test:9, xor:8, pop:7, jl:6, jne:6, inc:6
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 33
- Image immediates referenced (sample): 0x123c034, 0x123da00, 0xfac619, 0xfac619, 0xfac619, 0xfac619, 0xfae9a2, 0xfac300

## Supported behavioral claims
This body a 252-instruction cookie-framed conditional handler and the seed of this family. It compares the global [0x123da00] against zero with a jl exit to 0xfac619, compares [0x12a219c] against 1 and exits on a mismatch, then proceeds with further flag-dependent work. The scout census records 252 decoded instructions, both global gates and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-flag conditional family
of BZCC 2.0.185. Most members begin by testing one or more global dwords or
bytes: the seed 0x1cc29f gates on [0x123da00] and [0x12a219c]; 0x1ca27e and
0x1cc8ab also test [0x123da00]; 0x1cb59f and 0x1cc8ab read byte [0x129aa29];
0x1cb59f, 0x1cc946 test [0x129aa0d]; 0x1cb7d3 and 0x1ccaf3 test [0x129b31c];
0x1cbc24 and 0x1cc628 read objects [0x129b320]/[0x129aa58]; 0x1cdac6 reads
[0x129aa00] and sets byte [0x129a9fc]. 0x1cb59f and 0x1cfa31 call the pair
0x111344a/0x111426b with values 0x129b920 and 0x7dca4afd respectively; 0x1cb37f
calls the in-family helper 0xfacbfd; 0x1cc946 calls 0xfaf9de/0xf9e27f/0xfe7695.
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

## Disassembly excerpt (first 32 instructions of 252)
```asm
00fac29f push ebp
00fac2a0 mov ebp esp
00fac2a2 sub esp 0x2c
00fac2a5 mov eax dword ptr [0x123c034]
00fac2aa xor eax ebp
00fac2ac mov dword ptr [ebp - 4] eax
00fac2af cmp dword ptr [0x123da00] 0
00fac2b6 push ebx
00fac2b7 push esi
00fac2b8 push edi
00fac2b9 jl 0xfac619
00fac2bf cmp dword ptr [0x12a219c] 1
00fac2c6 jne 0xfac619
00fac2cc cmp byte ptr [0x129aa10] 0
00fac2d3 jne 0xfac619
00fac2d9 cmp dword ptr [0x129a9a8] 0
00fac2e0 je 0xfac619
00fac2e6 call 0xfae9a2
00fac2eb xor ebx ebx
00fac2ed cmp byte ptr [0xb673b0a] bl
00fac2f3 je 0xfac300
00fac2f5 call 0xfac7e8
00fac2fa mov byte ptr [0x129a9fc] bl
00fac300 cmp byte ptr [0xb673b09] bl
00fac306 je 0xfac31a
00fac308 cmp dword ptr [0x129b31c] ebx
00fac30e setne byte ptr [0x129aa29]
00fac315 jmp 0xfac619
00fac31a mov cl byte ptr [0x129aa0d]
00fac320 mov byte ptr [0x129a9fc] bl
00fac326 test cl cl
00fac328 je 0xfac33d
```

## Acceptance
The per-RVA result in [T-198 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t198.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t198.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
