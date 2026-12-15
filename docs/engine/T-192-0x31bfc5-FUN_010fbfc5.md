# FUN_010fbfc5 (0x31bfc5)

- Ticket: T-192
- RVA: `0x31bfc5` / VA: `0x10fbfc5` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 216 bytes, decoded 216 bytes, 81 instructions
- Body SHA256: `5fd234dd23e49f9cc1c0405ccd252ca1359c85cf2aa3f8d516cc41f66506a202`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-192-0x31bfc5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31bfc5.txt`

<!-- procedure-contracts: 0x31bfc5 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:1, jumps_conditional:12, jumps_direct:4, returns:1
- Direct callees observed: 0x31c0ed (FUN_010fc0ed)
- Direct callers observed (1 total, sample): 0x31c410 (FUN_010fc155)
- Mnemonic profile (top): mov:17, push:9, add:7, cmp:6, test:4, je:4, lea:4, sub:4, jmp:4, jne:4, shl:3, pop:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0x10fc040, 0x10fc040, 0x10fbff8, 0x10fc000, 0x10fc000, 0x10fc039, 0x10fc00f, 0x1133904

## Supported behavioral claims
This body an 81-instruction indexed byte-copy routine. It reads the argument [ebp+8], reads the byte [ebp+0xc], indexes the table [edi+0x4310] by that byte via esi = esi + eax*2 - 1, and loops copying bytes under a sign check. A null argument or null first byte exits immediately. The scout census records 81 decoded instructions, the indexed access and both early-exit branches; no meaning is assigned to the indexed table entries.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced ODF/parameter and name-resolution
family of BZCC 2.0.185. The seed 0x31c155 compares a word from the argument against
the global [0x148c208] and switches on the following word, calling the in-family
helpers 0x31c93d, 0x31d212 and 0x31d9f8. 0x31d212 resolves a $-prefixed name by
finding a 0x2e separator and copying the substring into a 0x100-byte buffer;
0x31bb67 scans a name at [object+0x2c0] and reports an overlong name through the
diagnostic globals. Four members (0x31ca59, 0x31cbfa, 0x31d867, 0x31e9a1) look up
or insert objects in containers at +0x290/+0x298 via 0xe39c57/0xe39c94 and report
duplicates with line-numbered diagnostics. Three constructors (0x319a44, 0x31c495,
0x31d9f8) allocate through 0xe539f5 and initialize vtable-like constants such as
0x11fad24/0x11fa888/0x11fa880. 0x31bfc5 copies bytes using the indexed table
[edi+0x4310]. 0x31c93d walks a parameter list and formats 0x100-byte buffers.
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

## Disassembly excerpt (first 32 instructions of 81)
```asm
010fbfc5 push ebp
010fbfc6 mov ebp esp
010fbfc8 push ecx
010fbfc9 push ebx
010fbfca mov ebx dword ptr [ebp + 8]
010fbfcd xor al al
010fbfcf mov byte ptr [ebp - 1] al
010fbfd2 push esi
010fbfd3 push edi
010fbfd4 mov edi ecx
010fbfd6 test ebx ebx
010fbfd8 je 0x10fc040
010fbfda cmp byte ptr [ebx] al
010fbfdc je 0x10fc040
010fbfde movzx eax byte ptr [ebp + 0xc]
010fbfe2 mov esi dword ptr [edi + 0x4310]
010fbfe8 mov dword ptr [ebp + 0xc] eax
010fbfeb lea esi [esi + eax*2]
010fbfee sub esi 1
010fbff1 jns 0x10fbff8
010fbff3 add esi 0x14
010fbff6 jmp 0x10fc000
010fbff8 cmp esi 0x14
010fbffb jl 0x10fc000
010fbffd sub esi 0x14
010fc000 mov eax dword ptr [edi + 0x4310]
010fc006 cmp esi eax
010fc008 je 0x10fc039
010fc00a mov ecx ebx
010fc00c lea edx [ecx + 1]
010fc00f mov al byte ptr [ecx]
010fc011 inc ecx
```

## Acceptance
The per-RVA result in [T-192 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t192.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t192.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
