# FUN_00ecdb20 (0xedb20)

- Ticket: T-233
- RVA: `0xedb20` / VA: `0xecdb20` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 51 instructions
- Body SHA256: `650399c7aa9b71855845d3af67e12a62fb70d4e64beb8a0b5d1fc413a0fbf078`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xedb20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedb20.txt`

<!-- procedure-contracts: 0xedb20 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xf36c4 (FUN_00ed36c4), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total, sample): 0xed440 (FUN_00ecd41d), 0xed6e8 (FUN_00ecd6b8), 0xedc99 (FUN_00ecdc8a), 0x120ee9 (unnamed)
- Mnemonic profile (top): mov:14, push:9, call:6, xor:4, lea:4, test:2, add:2, and:1, sub:1, cmp:1, je:1, cmovne:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 9
- Image immediates referenced (sample): 0x123c034, 0xecdb64, 0xed36c4, 0xecdbbf, 0xe5458d, 0xdf0a16, 0xdf09ec, 0x1190cd8

## Supported behavioral claims
This body a 51-instruction 8-byte-aligned routine with four callers. It compares the global [0x629f57c] to zero, calls 0xed36c4, tests al and ecx, calls 0xe5458d and 0xdf0a16, and reaches 0x7458d and 0x109ec. The scout census records 51 decoded instructions and the six call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 51)
```asm
00ecdb20 push ebp
00ecdb21 mov ebp esp
00ecdb23 and esp 0xfffffff8
00ecdb26 sub esp 0xa0
00ecdb2c mov eax dword ptr [0x123c034]
00ecdb31 xor eax esp
00ecdb33 mov dword ptr [esp + 0x9c] eax
00ecdb3a cmp dword ptr [0x629f57c] 0
00ecdb41 je 0xecdb64
00ecdb43 mov ecx 0x629f57c
00ecdb48 call 0xed36c4
00ecdb4d mov ecx dword ptr [0x629f57c]
00ecdb53 xor edx edx
00ecdb55 test al al
00ecdb57 cmovne ecx edx
00ecdb5a mov dword ptr [0x629f57c] ecx
00ecdb60 test ecx ecx
00ecdb62 jne 0xecdbbf
00ecdb64 push 0x78
00ecdb66 lea eax [esp + 0x24]
00ecdb6a push 0
00ecdb6c push eax
00ecdb6d call 0xe5458d
00ecdb72 add esp 0xc
00ecdb75 lea ecx [esp + 0x20]
00ecdb79 push 8
00ecdb7b call 0xdf0a16
00ecdb80 xor edx edx
00ecdb82 lea ecx [esp + 4]
00ecdb86 inc edx
00ecdb87 or dword ptr [esp + 0x78] edx
00ecdb8b call 0xdf09ec
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
