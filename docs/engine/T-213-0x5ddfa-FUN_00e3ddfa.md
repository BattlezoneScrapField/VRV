# FUN_00e3ddfa (0x5ddfa)

- Ticket: T-213
- RVA: `0x5ddfa` / VA: `0xe3ddfa` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 36 instructions
- Body SHA256: `d35855770e82230ab5a0186c95188206b6db79a20f0a8246d606ff7da9482b0c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-213-0x5ddfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ddfa.txt`

<!-- procedure-contracts: 0x5ddfa -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:5, jumps_direct:2, returns:1
- Direct callees observed: 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265)
- Direct callers observed (2 total, sample): 0x5e2dc (FUN_00e3de5e), 0x5e40e (FUN_00e3e2e8)
- Mnemonic profile (top): mov:13, pop:4, cmp:3, jne:3, call:3, push:2, jmp:2, je:2, test:2, xor:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xe3de11, 0xe3de18, 0xe3de08, 0xe3de25, 0xe3de33, 0xe3de3d, 0xe3b265, 0xe3b265

## Supported behavioral claims
This body a 36-instruction linked-list walker. It loads the head [ecx+0x814] into esi, follows [esi+0x24] until null or until esi equals edx, and calls the shared helper 0x5b265 three times. The scout census records 36 decoded instructions, the list loop and the three call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object/container lifecycle
family of BZCC 2.0.185. The 6-instruction seed 0xe3b265 null-checks ecx and calls
through [0x12593a4]; it is called by every other member, up to eleven times in
0xe3d37f. 0xe3cbab tail-jumps to it, 0xe3d22c is a 0x350-byte constructor, and
0xe3ddfa walks a linked list at [object+0x814] following [node+0x24]. 0xe3c8b6
is a global teardown routine, and 0xe3d87b, 0xe3db33 and 0xe3de5e are large
state machines. All groupings rest on observed call edges, operands and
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

## Disassembly excerpt (first 32 instructions of 36)
```asm
00e3ddfa mov eax dword ptr [ecx + 0x814]
00e3de00 push esi
00e3de01 push edi
00e3de02 xor edi edi
00e3de04 mov esi eax
00e3de06 jmp 0xe3de11
00e3de08 cmp esi edx
00e3de0a je 0xe3de18
00e3de0c mov edi esi
00e3de0e mov esi dword ptr [esi + 0x24]
00e3de11 test esi esi
00e3de13 jne 0xe3de08
00e3de15 pop edi
00e3de16 pop esi
00e3de17 ret
00e3de18 cmp eax esi
00e3de1a jne 0xe3de25
00e3de1c mov eax dword ptr [esi + 0x24]
00e3de1f mov dword ptr [ecx + 0x814] eax
00e3de25 cmp dword ptr [ecx + 0x818] esi
00e3de2b jne 0xe3de33
00e3de2d mov dword ptr [ecx + 0x818] edi
00e3de33 test edi edi
00e3de35 je 0xe3de3d
00e3de37 mov eax dword ptr [esi + 0x24]
00e3de3a mov dword ptr [edi + 0x24] eax
00e3de3d mov ecx dword ptr [esi + 0x1c]
00e3de40 call 0xe3b265
00e3de45 mov ecx dword ptr [esi + 8]
00e3de48 call 0xe3b265
00e3de4d mov ecx dword ptr [esi + 0xc]
00e3de50 call 0xe3b265
```

## Acceptance
The per-RVA result in [T-213 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t213.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t213.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
