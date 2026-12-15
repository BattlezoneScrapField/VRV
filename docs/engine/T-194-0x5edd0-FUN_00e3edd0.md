# FUN_00e3edd0 (0x5edd0)

- Ticket: T-194
- RVA: `0x5edd0` / VA: `0xe3edd0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 249 bytes, decoded 249 bytes, 91 instructions
- Body SHA256: `0c436f3a00351176d8db30eb0f8aabf15873d4ad4663b50573659f7ec9486f11`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-194-0x5edd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5edd0.txt`

<!-- procedure-contracts: 0x5edd0 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:1, jumps_conditional:6, jumps_direct:1, returns:1
- Direct callees observed: 0x61b80 (FUN_00e41b80), 0x61a80 (FUN_00e41a80), 0x61890 (FUN_00e41890), 0x623a3 (FUN_00e423a3), 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:29, push:21, pop:9, call:7, je:5, and:3, cmp:3, lea:3, test:3, xor:2, add:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 17
- Image immediates referenced (sample): 0x123c034, 0xe3ee08, 0xe3ee10, 0x1185e00, 0x1133924, 0xe3eeb7, 0xe41b80, 0xe41a80

## Supported behavioral claims
This body a 91-instruction cookie-framed mode-1 handler. It reads the object [ebp+0xc], compares its field +0x24 against 1, and on that branch loads [object+0x20] and [object+8] before further work under an 8-byte-aligned stack with cookie [esp+0x20]. The scout census records 91 decoded instructions and the mode comparison; no meaning is assigned to the numeric mode beyond the observed dispatch.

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

## Disassembly excerpt (first 32 instructions of 91)
```asm
00e3edd0 push ebp
00e3edd1 mov ebp esp
00e3edd3 and esp 0xfffffff8
00e3edd6 sub esp 0x24
00e3edd9 mov eax dword ptr [0x123c034]
00e3edde xor eax esp
00e3ede0 mov dword ptr [esp + 0x20] eax
00e3ede4 mov eax dword ptr [ebp + 0xc]
00e3ede7 push ebx
00e3ede8 push esi
00e3ede9 push edi
00e3edea cmp dword ptr [eax + 0x24] 1
00e3edee mov ecx dword ptr [eax + 0x20]
00e3edf1 mov ebx dword ptr [eax + 8]
00e3edf4 mov edi dword ptr [ebp + 8]
00e3edf7 mov dword ptr [esp + 0x14] ebx
00e3edfb mov esi dword ptr [ecx]
00e3edfd jle 0xe3ee08
00e3edff mov eax dword ptr [ecx + 4]
00e3ee02 mov dword ptr [esp + 0x10] eax
00e3ee06 jmp 0xe3ee10
00e3ee08 mov dword ptr [esp + 0x10] 0x1185e00
00e3ee10 lea eax [edi + 0x36c]
00e3ee16 push eax
00e3ee17 push ebx
00e3ee18 call dword ptr [0x1133924]
00e3ee1e pop ecx
00e3ee1f pop ecx
00e3ee20 test eax eax
00e3ee22 je 0xe3eeb7
00e3ee28 push esi
00e3ee29 mov edx ebx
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
