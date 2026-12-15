# FUN_00fd07bc (0x1f07bc)

- Ticket: T-211
- RVA: `0x1f07bc` / VA: `0xfd07bc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 554 bytes, decoded 554 bytes, 135 instructions
- Body SHA256: `b128a1fda87416050443e6dd6b0f636dc1b37416d1ab8321248dcfe1777c9d4e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f07bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f07bc.txt`

<!-- procedure-contracts: 0x1f07bc -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:4, jumps_conditional:17, jumps_direct:2, returns:1
- Direct callees observed: 0x1f0ab1 (FUN_00fd0ab1), 0x1f0ab1 (FUN_00fd0ab1), 0x1da35 (FUN_00dfda35), 0x2b75e0 (FUN_010975e0), 0x1f0ab1 (FUN_00fd0ab1), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x11b535 (FUN_00efb373)
- Mnemonic profile (top): mov:46, and:13, cmp:11, call:10, push:7, je:7, jne:7, xor:6, test:6, add:4, pop:4, movss:3
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 23
- Image immediates referenced (sample): 0x123c034, 0x123d730, 0xfd09d4, 0xfd0ab1, 0xfd0842, 0xfd0842, 0xfd0842, 0xfd0842

## Supported behavioral claims
This body a 135-instruction 8-byte-aligned cookie-framed dispatcher. It compares the global [0x123d730] with 2, calls the shared 0xfd0ab1 three times and 0xdfda35 and 0x10975e0, and closes with __security_check_cookie. The scout census records 135 decoded instructions, 13 and-mask operations and the six call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SEH-framed dispatcher and
UI-handler family of BZCC 2.0.185. The resolver 0x32dd81 is shared by 0x1f07bc,
0x1f1cc4, 0x1f26af and 0x1f3204; the helper 0xdedb5b is shared by 0x1f1bdc,
0x1f1cc4, 0x1f2e7f and 0x1f3130. The trio 0x1f4c75, 0x1f5c5f and 0x1f6e60
are SEH frames with a 4-byte alloca, a 0xfe4d32 call and repeated 0x16b0a5
calls with 39/10/13 movss operations respectively. 0x1f1cc4 reaches the
in-family 0xb467 constructor twice, and 0x1f5c5f reaches 0xfd3204 twice.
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

## Disassembly excerpt (first 32 instructions of 135)
```asm
00fd07bc push ebp
00fd07bd mov ebp esp
00fd07bf and esp 0xfffffff8
00fd07c2 sub esp 0x3c
00fd07c5 mov eax dword ptr [0x123c034]
00fd07ca xor eax esp
00fd07cc mov dword ptr [esp + 0x38] eax
00fd07d0 cmp dword ptr [0x123d730] 2
00fd07d7 push ebx
00fd07d8 push esi
00fd07d9 push edi
00fd07da mov dword ptr [esp + 0x14] ecx
00fd07de ja 0xfd09d4
00fd07e4 mov eax dword ptr [0x12a8e18]
00fd07e9 xor edx edx
00fd07eb mov dword ptr [esp + 0x10] edx
00fd07ef mov ecx dword ptr [eax + 0x60]
00fd07f2 mov eax dword ptr [0x129aa24]
00fd07f7 and ecx 0x1ff
00fd07fd add ecx ecx
00fd07ff mov eax dword ptr [eax + ecx*8 + 4]
00fd0803 mov dword ptr [esp + 0x1c] eax
00fd0807 call 0xfd0ab1
00fd080c xor edi edi
00fd080e mov ebx dword ptr [0x12a23cc]
00fd0814 mov esi dword ptr [edi + ebx + 4]
00fd0818 jmp 0xfd0842
00fd081a mov esi dword ptr [esi + 4]
00fd081d test ecx ecx
00fd081f je 0xfd0842
00fd0821 cmp dword ptr [ecx + 0x2e0] 0
00fd0828 je 0xfd0842
```

## Acceptance
The per-RVA result in [T-211 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t211.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t211.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
