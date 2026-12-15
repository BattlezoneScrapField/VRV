# FUN_010fcbfa (0x31cbfa)

- Ticket: T-192
- RVA: `0x31cbfa` / VA: `0x10fcbfa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 42 instructions
- Body SHA256: `b94f9d5a88ebbcd8bd6b68f4750d2d82a1b224ce97019263e7c32c7cf843a83d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-192-0x31cbfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31cbfa.txt`

<!-- procedure-contracts: 0x31cbfa -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x59c57 (FUN_00e39c57), 0x690a1 (FUN_00e490a1), 0x59c94 (FUN_00e39c94), 0x32f78a (FUN_0110f78a), 0x594d9 (FUN_00e394d9), 0x32f7af (FUN_0110f7af)
- Direct callers observed (2 total, sample): 0x31ece7 (FUN_010fea33), 0x32a40d (FUN_0110a37d)
- Mnemonic profile (top): push:17, mov:7, call:7, pop:6, lea:1, test:1, jne:1, ret:1, add:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x110dd81, 0xe39c57, 0x10fcc3b, 0xe490a1, 0xe39c94, 0x11fa958, 0x11fa924, 0x110f78a

## Supported behavioral claims
This body a 42-instruction lookup-and-insert helper. It resolves the argument [ebp+8] through 0x110dd81, calls 0xe39c57 on the container [esi+0x298]; on a hit it reports through 0x110f78a/0xe394d9/0x110f7af with line 0xc89, otherwise it converts the argument [ebp+0xc] through 0xe490a1 and inserts the result via 0xe39c94. The scout census records 42 decoded instructions and both branches.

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

## Disassembly excerpt (first 32 instructions of 42)
```asm
010fcbfa push ebp
010fcbfb mov ebp esp
010fcbfd push ebx
010fcbfe push esi
010fcbff push edi
010fcc00 push 0
010fcc02 push dword ptr [ebp + 8]
010fcc05 mov esi ecx
010fcc07 call 0x110dd81
010fcc0c pop ecx
010fcc0d pop ecx
010fcc0e mov edi eax
010fcc10 lea ebx [esi + 0x298]
010fcc16 push edi
010fcc17 mov ecx ebx
010fcc19 call 0xe39c57
010fcc1e test eax eax
010fcc20 jne 0x10fcc3b
010fcc22 mov ecx dword ptr [ebp + 0xc]
010fcc25 push eax
010fcc26 call 0xe490a1
010fcc2b push eax
010fcc2c push edi
010fcc2d mov ecx ebx
010fcc2f call 0xe39c94
010fcc34 pop edi
010fcc35 pop esi
010fcc36 pop ebx
010fcc37 pop ebp
010fcc38 ret 8
010fcc3b push 7
010fcc3d push 0x11fa958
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
