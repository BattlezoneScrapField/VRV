# FUN_00fd2e7f (0x1f2e7f)

- Ticket: T-211
- RVA: `0x1f2e7f` / VA: `0xfd2e7f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 689 bytes, decoded 689 bytes, 221 instructions
- Body SHA256: `e2105241e7c63f870c3a8c12173419b2db717325313a8ddc5d4b15a8e17e4cdc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-211-0x1f2e7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f2e7f.txt`

<!-- procedure-contracts: 0x1f2e7f -->

## Observed static contract
- Branches: calls_direct:24, calls_indirect:3, jumps_conditional:9, jumps_direct:1, returns:1
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0xdb5b (FUN_00dedb5b), 0xdb5b (FUN_00dedb5b), 0xb6fb (FUN_00deb6fb), 0xd32a (FUN_00ded32a), 0xd375 (FUN_00ded375), 0x1f2733 (FUN_00fd2733), 0xdb5b (FUN_00dedb5b)
- Direct callers observed (2 total, sample): 0x1572f7 (FUN_00f372eb), 0x1f2ccf (FUN_00fd2733)
- Mnemonic profile (top): mov:66, push:56, lea:31, call:27, je:8, xor:7, cmp:7, pop:6, and:4, add:3, test:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 49
- Image immediates referenced (sample): 0x123c034, 0x110dd81, 0xdedb5b, 0xfd2ed9, 0xfd311e, 0xdedb5b, 0xfd2f03, 0xdeb6fb

## Supported behavioral claims
This body a 221-instruction 8-byte-aligned cookie-framed routine with 27 call sites. It calls 0x110dd81, 0xdedb5b twice, then the paired helpers 0xdeb6fb/0xded32a/0xded375 twice, the in-family 0xfd2733, 0xdedb5b, 0xe0fa8f, 0xded656 and 0xded676. The scout census records 221 decoded instructions and the full call census.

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

## Disassembly excerpt (first 32 instructions of 221)
```asm
00fd2e7f push ebp
00fd2e80 mov ebp esp
00fd2e82 and esp 0xfffffff8
00fd2e85 sub esp 0x24
00fd2e88 mov eax dword ptr [0x123c034]
00fd2e8d xor eax esp
00fd2e8f mov dword ptr [esp + 0x20] eax
00fd2e93 push ebx
00fd2e94 push esi
00fd2e95 push edi
00fd2e96 mov eax edx
00fd2e98 mov ebx ecx
00fd2e9a push 0
00fd2e9c push eax
00fd2e9d mov dword ptr [esp + 0x20] eax
00fd2ea1 mov dword ptr [esp + 0x1c] ebx
00fd2ea5 call 0x110dd81
00fd2eaa mov esi dword ptr [0x12a23d0]
00fd2eb0 pop ecx
00fd2eb1 pop ecx
00fd2eb2 mov dword ptr [esp + 0x28] eax
00fd2eb6 mov ecx esi
00fd2eb8 lea eax [esp + 0x28]
00fd2ebc push eax
00fd2ebd lea eax [esp + 0x24]
00fd2ec1 push eax
00fd2ec2 call 0xdedb5b
00fd2ec7 mov eax dword ptr [eax]
00fd2ec9 cmp eax dword ptr [esi + 4]
00fd2ecc je 0xfd2ed9
00fd2ece mov eax dword ptr [eax + 0xc]
00fd2ed1 test eax eax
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
