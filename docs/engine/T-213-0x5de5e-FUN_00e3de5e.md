# FUN_00e3de5e (0x5de5e)

- Ticket: T-213
- RVA: `0x5de5e` / VA: `0xe3de5e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1162 bytes, decoded 1162 bytes, 395 instructions
- Body SHA256: `a4d9904c43c8f4c3aff174f4354def4d7f3958a0ca1ec0cb5e9047358a426a36`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-213-0x5de5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5de5e.txt`

<!-- procedure-contracts: 0x5de5e -->

## Observed static contract
- Branches: calls_direct:27, calls_indirect:0, jumps_conditional:51, jumps_direct:17, returns:1
- Direct callees observed: 0x623a3 (FUN_00e423a3), 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265), 0x5b265 (FUN_00e3b265), 0x623a3 (FUN_00e423a3), 0x5b265 (FUN_00e3b265), 0x623a3 (FUN_00e423a3)
- Direct callers observed (27 total, sample): 0x5e449 (FUN_00e3e2e8), 0x5ec0e (FUN_00e3eb73), 0x5f6b0 (FUN_00e3f5af), 0x5f73d (FUN_00e3f6c5), 0x5f7f4 (FUN_00e3f789), 0x5f8ad (FUN_00e3f844)
- Mnemonic profile (top): push:123, mov:85, cmp:51, call:27, jne:18, je:17, jmp:17, pop:13, add:9, xor:8, jle:8, inc:8
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 54
- Image immediates referenced (sample): 0xe3dee8, 0xe3dea3, 0xe423a3, 0xe3decc, 0xe3b265, 0xe3b265, 0xe3deac, 0xe3b265

## Supported behavioral claims
This body a 395-instruction large routine with 123 push operations and 51 cmp operations. It tests [esi] against zero, reads [esi+0x1c], and makes 27 calls including three to 0xe423a3 and many to the shared helper 0x5b265. The scout census records 395 decoded instructions and the full call census; no message text is quoted.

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

## Disassembly excerpt (first 32 instructions of 395)
```asm
00e3de5e push ebp
00e3de5f mov ebp esp
00e3de61 and esp 0xfffffff8
00e3de64 sub esp 0xc
00e3de67 push ebx
00e3de68 push esi
00e3de69 mov esi edx
00e3de6b mov ebx ecx
00e3de6d push edi
00e3de6e mov dword ptr [esp + 0x10] ebx
00e3de72 cmp dword ptr [esi] 0
00e3de75 jne 0xe3dee8
00e3de77 mov eax dword ptr [esi + 0x1c]
00e3de7a xor edi edi
00e3de7c mov dword ptr [esp + 0x14] eax
00e3de80 cmp dword ptr [esi + 0x14] edi
00e3de83 je 0xe3dea3
00e3de85 push 0x14
00e3de87 push edi
00e3de88 push dword ptr [esi + 0x20]
00e3de8b push dword ptr [esi + 0x18]
00e3de8e push dword ptr [ebp + 8]
00e3de91 push dword ptr [esi + 0x14]
00e3de94 push 0xe
00e3de96 pop edx
00e3de97 call 0xe423a3
00e3de9c mov eax dword ptr [esp + 0x2c]
00e3dea0 add esp 0x18
00e3dea3 cmp dword ptr [eax + 4] edi
00e3dea6 jle 0xe3decc
00e3dea8 mov ebx dword ptr [esp + 0x14]
00e3deac mov ecx dword ptr [ebx + 8]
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
