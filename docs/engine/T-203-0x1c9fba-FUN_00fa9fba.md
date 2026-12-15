# FUN_00fa9fba (0x1c9fba)

- Ticket: T-203
- RVA: `0x1c9fba` / VA: `0xfa9fba` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 180 bytes, decoded 180 bytes, 61 instructions
- Body SHA256: `8b2db98ab39676023597e5a6d3d0298c77cbf2d1c76bd90aa697fb117739326f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1c9fba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9fba.txt`

<!-- procedure-contracts: 0x1c9fba -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:2, jumps_conditional:3, jumps_direct:0, returns:1
- Direct callees observed: 0x318e53 (FUN_010f8e53), 0x32db91 (FUN_0110db91), 0x318e7e (FUN_010f8e7e), 0x318847 (FUN_010f8847), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0x1c9991 (FUN_00fa8c86), 0x1cc266 (FUN_00fabe85)
- Mnemonic profile (top): mov:19, push:11, call:7, pop:4, xor:3, cmp:3, je:2, and:2, inc:2, sub:1, test:1, lea:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0x123c034, 0xfaa05f, 0x10f8e53, 0xfaa02b, 0x110db91, 0x10f8e7e, 0xfa9fed, 0x10f8847

## Supported behavioral claims
This body a 61-instruction cookie-framed routine. It calls 0x10f8e53, 0x110db91, 0x10f8e7e and 0x10f8847 before __security_check_cookie, using the same 0x10f8exx helper cluster as 0x1c65ca. The scout census records 61 decoded instructions and the five call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/state registry and
global-initialization family of BZCC 2.0.185. The shared string-lookup routine
0x1106e78 is called by 0x1c7005, 0x1c81a4, 0x1c835c, 0x1c8bed, 0x1ca22e,
0x1cbaef and the bulk initializer 0x1cbe85, which stores results into the
global slots [0x129aa00]/[0x129a988]/[0x129a9a4] and adjacent addresses using
the pointers 0x11afce0/0x11af870/0x11afcf8/0x11afd24. 0x1c7005 reaches the
in-family helpers 0xfa81a4 and 0xfac29f; 0x1c81a4 reaches 0xfaa22e; 0x1c835c
reaches 0xfa8bed; and 0x1cbde1 calls 0xfa65ca and 0xfabe85. The 0x10f8exx
helper cluster is shared by 0x1c65ca and 0x1c9fba. All groupings rest on
observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 61)
```asm
00fa9fba push ebp
00fa9fbb mov ebp esp
00fa9fbd sub esp 0x14
00fa9fc0 mov eax dword ptr [0x123c034]
00fa9fc5 xor eax ebp
00fa9fc7 mov dword ptr [ebp - 4] eax
00fa9fca mov ecx dword ptr [0x129a99c]
00fa9fd0 push ebx
00fa9fd1 push esi
00fa9fd2 push edi
00fa9fd3 test ecx ecx
00fa9fd5 je 0xfaa05f
00fa9fdb call 0x10f8e53
00fa9fe0 xor edi edi
00fa9fe2 mov esi 0x129a1c0
00fa9fe7 and dword ptr [ebp - 0x10] edi
00fa9fea push 0x61
00fa9fec pop ebx
00fa9fed cmp byte ptr [ebx + 0x129a13f] 0
00fa9ff4 mov dword ptr [ebp - 0x14] edi
00fa9ff7 je 0xfaa02b
00fa9ff9 push ecx
00fa9ffa mov ecx dword ptr [esi]
00fa9ffc mov eax esp
00fa9ffe mov byte ptr [ebp - 0xc] bl
00faa001 mov byte ptr [ebp - 0xb] 0
00faa005 and dword ptr [eax] 0
00faa008 call 0x110db91
00faa00d mov ecx dword ptr [0x129a99c]
00faa013 push eax
00faa014 lea eax [ebp - 0xc]
00faa017 push eax
```

## Acceptance
The per-RVA result in [T-203 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t203.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t203.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
