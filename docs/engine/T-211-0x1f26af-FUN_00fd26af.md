# FUN_00fd26af (0x1f26af)

- Ticket: T-211
- RVA: `0x1f26af` / VA: `0xfd26af` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 49 instructions
- Body SHA256: `63b82ae09277aad3381450364df75ec25f82c127f72cb570bcc06c1ff349cab9`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f26af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f26af.txt`

<!-- procedure-contracts: 0x1f26af -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x16ac31 (FUN_00f4ac31), 0x32dd81 (FUN_0110dd81), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0x159aed (FUN_00f37a45), 0x15a144 (FUN_00f37a45), 0x15a58c (FUN_00f37a45), 0x181bba (FUN_00f61a61)
- Mnemonic profile (top): mov:16, push:12, pop:7, call:4, xor:2, lea:2, sub:1, add:1, test:1, je:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 10
- Image immediates referenced (sample): 0x123c034, 0x110dd81, 0xf4ac31, 0xfd2707, 0x110dd81, 0xe52e4c

## Supported behavioral claims
This body a 49-instruction cookie-framed helper. It reads the stack arguments [ebp+0xc] and [ebp+0x10], calls 0x110dd81, the shared 0xf4ac31 and 0x110dd81 again before __security_check_cookie. The scout census records 49 decoded instructions and the four call edges.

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

## Disassembly excerpt (first 32 instructions of 49)
```asm
00fd26af push ebp
00fd26b0 mov ebp esp
00fd26b2 sub esp 0x48
00fd26b5 mov eax dword ptr [0x123c034]
00fd26ba xor eax ebp
00fd26bc mov dword ptr [ebp - 4] eax
00fd26bf mov eax dword ptr [ebp + 0xc]
00fd26c2 push ebx
00fd26c3 mov ebx dword ptr [ebp + 0x10]
00fd26c6 push esi
00fd26c7 push edi
00fd26c8 mov edi ecx
00fd26ca mov dword ptr [ebp - 0x48] eax
00fd26cd mov eax dword ptr [ebp + 8]
00fd26d0 lea ecx [ebp - 0x44]
00fd26d3 push ecx
00fd26d4 push ecx
00fd26d5 push 0x40
00fd26d7 push 0
00fd26d9 push eax
00fd26da mov esi edx
00fd26dc mov byte ptr [ebp - 0x44] 0
00fd26e0 call 0x110dd81
00fd26e5 pop ecx
00fd26e6 pop ecx
00fd26e7 push eax
00fd26e8 mov edx esi
00fd26ea mov ecx edi
00fd26ec call 0xf4ac31
00fd26f1 add esp 0x10
00fd26f4 test al al
00fd26f6 je 0xfd2707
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
