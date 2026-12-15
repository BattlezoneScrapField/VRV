# FUN_00e3eec9 (0x5eec9)

- Ticket: T-194
- RVA: `0x5eec9` / VA: `0xe3eec9` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 345 bytes, decoded 345 bytes, 120 instructions
- Body SHA256: `c6fefa5f6efa82c0a912309cedd565f70f88398288d054dc84c2646a94d57376`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-194-0x5eec9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5eec9.txt`

<!-- procedure-contracts: 0x5eec9 -->

## Observed static contract
- Branches: calls_direct:8, calls_indirect:1, jumps_conditional:9, jumps_direct:2, returns:1
- Direct callees observed: 0x61b80 (FUN_00e41b80), 0x61890 (FUN_00e41890), 0x623a3 (FUN_00e423a3), 0x61813 (FUN_00e41813), 0x61a80 (FUN_00e41a80), 0x623a3 (FUN_00e423a3), 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:41, push:28, pop:10, call:9, cmp:6, je:6, lea:4, jne:3, test:3, add:3, xor:2, jmp:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 26
- Image immediates referenced (sample): 0x123c034, 0xe3eef6, 0xe3f010, 0xe3ef18, 0xe3ef20, 0x1185e00, 0xe41b80, 0xe41890

## Supported behavioral claims
This body a 120-instruction cookie-framed mode-2 handler. It reads the object [ebp+0xc], compares [eax+0x24] against 2, takes edi=[ebp+8] and branches at 0xe3eef6 on the mode match before continuing with further field reads. The scout census records 120 decoded instructions, the mode gate and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 120)
```asm
00e3eec9 push ebp
00e3eeca mov ebp esp
00e3eecc and esp 0xfffffff8
00e3eecf sub esp 0x24
00e3eed2 mov eax dword ptr [0x123c034]
00e3eed7 xor eax esp
00e3eed9 mov dword ptr [esp + 0x20] eax
00e3eedd mov eax dword ptr [ebp + 0xc]
00e3eee0 push ebx
00e3eee1 push esi
00e3eee2 push edi
00e3eee3 cmp dword ptr [eax + 0x24] 2
00e3eee7 mov edi dword ptr [ebp + 8]
00e3eeea je 0xe3eef6
00e3eeec cmp dword ptr [eax + 0x24] 3
00e3eef0 jne 0xe3f010
00e3eef6 cmp dword ptr [eax + 0x24] 3
00e3eefa mov ecx dword ptr [eax + 0x20]
00e3eefd mov edx dword ptr [eax + 8]
00e3ef00 mov dword ptr [esp + 0x14] edx
00e3ef04 mov edx dword ptr [ecx + 4]
00e3ef07 mov esi dword ptr [ecx]
00e3ef09 mov dword ptr [esp + 0x10] edx
00e3ef0d jne 0xe3ef18
00e3ef0f mov eax dword ptr [ecx + 8]
00e3ef12 mov dword ptr [esp + 0xc] eax
00e3ef16 jmp 0xe3ef20
00e3ef18 mov dword ptr [esp + 0xc] 0x1185e00
00e3ef20 push esi
00e3ef21 mov ecx edi
00e3ef23 call 0xe41b80
00e3ef28 pop ecx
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
