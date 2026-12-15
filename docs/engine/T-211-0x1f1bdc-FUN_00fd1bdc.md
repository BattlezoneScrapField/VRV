# FUN_00fd1bdc (0x1f1bdc)

- Ticket: T-211
- RVA: `0x1f1bdc` / VA: `0xfd1bdc` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 232 bytes, decoded 232 bytes, 80 instructions
- Body SHA256: `f617fea6664c2a13cf164a37b1517886c0eea78902db47f05f792dcc255c916e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f1bdc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f1bdc.txt`

<!-- procedure-contracts: 0x1f1bdc -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:11, jumps_direct:3, returns:1
- Direct callees observed: 0xdb5b (FUN_00dedb5b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x1ec7c6 (FUN_00fcc71f)
- Mnemonic profile (top): mov:31, cmp:11, push:8, jne:6, xor:5, je:5, call:3, jmp:3, pop:3, lea:2, sub:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x123c034, 0xfd1ca1, 0xdedb5b, 0xfd1c5d, 0xfd1c5d, 0xfd1cb9, 0xfd1cb9, 0xfd1c7f

## Supported behavioral claims
This body an 80-instruction cookie-framed routine. It reads the global [0x65edbe4], uses 11 cmp and six jne gates, and calls 0xdedb5b before __security_check_cookie. The scout census records 80 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 80)
```asm
00fd1bdc push ebp
00fd1bdd mov ebp esp
00fd1bdf sub esp 0xc
00fd1be2 mov eax dword ptr [0x123c034]
00fd1be7 xor eax ebp
00fd1be9 mov dword ptr [ebp - 4] eax
00fd1bec mov eax dword ptr [0x65edbe4]
00fd1bf1 push ebx
00fd1bf2 push esi
00fd1bf3 push edi
00fd1bf4 mov esi dword ptr [eax]
00fd1bf6 cmp esi eax
00fd1bf8 je 0xfd1ca1
00fd1bfe mov ebx dword ptr [0x12a23d0]
00fd1c04 mov eax dword ptr [esi + 0x10]
00fd1c07 mov ecx ebx
00fd1c09 mov dword ptr [ebp - 8] eax
00fd1c0c lea eax [ebp - 8]
00fd1c0f push eax
00fd1c10 lea eax [ebp - 0xc]
00fd1c13 push eax
00fd1c14 call 0xdedb5b
00fd1c19 mov edi dword ptr [eax]
00fd1c1b cmp edi dword ptr [ebx + 4]
00fd1c1e je 0xfd1c5d
00fd1c20 mov ecx dword ptr [edi + 0xc]
00fd1c23 mov eax dword ptr [ecx + 0x24]
00fd1c26 cmp eax dword ptr [ecx + 0x1c]
00fd1c29 jne 0xfd1c5d
00fd1c2b mov eax dword ptr [ecx]
00fd1c2d push 1
00fd1c2f push 0xbf2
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
