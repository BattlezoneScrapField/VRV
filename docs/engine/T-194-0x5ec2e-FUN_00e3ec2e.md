# FUN_00e3ec2e (0x5ec2e)

- Ticket: T-194
- RVA: `0x5ec2e` / VA: `0xe3ec2e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 418 bytes, decoded 418 bytes, 150 instructions
- Body SHA256: `75353812ca9279e953b5ae14041b6836af610da31e477a6de0162cc84df175f8`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-194-0x5ec2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ec2e.txt`

<!-- procedure-contracts: 0x5ec2e -->

## Observed static contract
- Branches: calls_direct:12, calls_indirect:2, jumps_conditional:11, jumps_direct:3, returns:1
- Direct callees observed: 0x616b8 (FUN_00e416b8), 0x5dd64 (FUN_00e3dd64), 0x61700 (FUN_00e41700), 0x61a29 (FUN_00e41a29), 0x5d60c (FUN_00e3d60c), 0x61517 (FUN_00e41517), 0x61ac2 (FUN_00e41ac2), 0x61a80 (FUN_00e41a80)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:44, push:33, call:14, pop:11, lea:7, je:7, test:6, cmp:5, add:5, xor:4, jne:4, inc:3
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 25
- Image immediates referenced (sample): 0x123c034, 0xe3edbe, 0xe3ec7d, 0xe3ec85, 0xe3ec88, 0xe3ec8d, 0x1133924, 0xe3ed20

## Supported behavioral claims
This body a 150-instruction cookie-framed routine with an 8-byte-aligned stack. It reads the argument [ebp+0xc], sets edx=1 and edi=[ebp+8], and proceeds through a body with ebx/esi/edi saves and a cookie at [esp+0x18]. The scout census records 150 decoded instructions, the stack frame and the branch profile; no more specific semantic claim is made without a stronger witness.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced mode-dispatch family of BZCC
2.0.185. Every member opens with a stack cookie [0x123c034] (several with an
8-byte-aligned frame) and reads the object argument [ebp+0xc] to test the field
[object+0x24] as a mode. Individual members handle specific modes: 0x5edd0 mode
1, 0x5eec9 mode 2, 0x5f6c5 and 0x60865 mode 3, 0x5fba0 and 0x60132 mode 4,
0x5fd64 mode 5 and 0x5f8e1 mode 8; 0x5f789 requires mode >= 2 with a range check,
while 0x5ec2e, 0x5f022 and 0x5f116 are cookie-framed routines over several
stack arguments without a single mode gate in the first instructions. On their
matched branches they load the adjacent field [object+0x20] and make further
calls. All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 150)
```asm
00e3ec2e push ebp
00e3ec2f mov ebp esp
00e3ec31 and esp 0xfffffff8
00e3ec34 sub esp 0x1c
00e3ec37 mov eax dword ptr [0x123c034]
00e3ec3c xor eax esp
00e3ec3e mov dword ptr [esp + 0x18] eax
00e3ec42 mov ecx dword ptr [ebp + 0xc]
00e3ec45 xor edx edx
00e3ec47 push ebx
00e3ec48 push esi
00e3ec49 inc edx
00e3ec4a push edi
00e3ec4b mov edi dword ptr [ebp + 8]
00e3ec4e cmp dword ptr [ecx + 0x24] edx
00e3ec51 jne 0xe3edbe
00e3ec57 mov eax dword ptr [ecx + 0x20]
00e3ec5a mov esi dword ptr [ecx + 8]
00e3ec5d mov ebx dword ptr [eax]
00e3ec5f mov eax dword ptr [ecx + 0xc]
00e3ec62 mov dword ptr [esp + 0x14] eax
00e3ec66 mov eax dword ptr [ecx + 0x10]
00e3ec69 mov dword ptr [esp + 0x10] eax
00e3ec6d mov al byte ptr [esi]
00e3ec6f cmp al 0x40
00e3ec71 jne 0xe3ec7d
00e3ec73 mov dword ptr [esp + 0xc] 2
00e3ec7b jmp 0xe3ec85
00e3ec7d cmp al 0x2b
00e3ec7f jne 0xe3ec88
00e3ec81 mov dword ptr [esp + 0xc] edx
00e3ec85 inc esi
```

## Acceptance
The per-RVA result in [T-194 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t194.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t194.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
