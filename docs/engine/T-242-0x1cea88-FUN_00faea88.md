# FUN_00faea88 (0x1cea88)

- Ticket: T-242
- RVA: `0x1cea88` / VA: `0xfaea88` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 374 bytes, decoded 374 bytes, 116 instructions
- Body SHA256: `068975d7120ae0ab19d53acfb55722311ce7df89c2a2c4ae8120824b51c31fb3`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-242-0x1cea88.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cea88.txt`

<!-- procedure-contracts: 0x1cea88 -->

## Observed static contract
- Branches: calls_direct:11, calls_indirect:3, jumps_conditional:12, jumps_direct:0, returns:1
- Direct callees observed: 0x24170 (FUN_00e04170), 0x6502c (FUN_00e4502c), 0x24170 (FUN_00e04170), 0x6502c (FUN_00e4502c), 0x6502c (FUN_00e4502c), 0x24170 (FUN_00e04170), 0x6502c (FUN_00e4502c), 0x10844 (FUN_00df0844)
- Direct callers observed (2 total, sample): 0x1c72f1 (FUN_00fa7005), 0x1c99c1 (FUN_00fa8c86)
- Mnemonic profile (top): push:23, mov:23, call:14, lea:10, pop:10, je:9, test:8, add:4, cmp:4, xor:3, sub:2, jne:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 21
- Image immediates referenced (sample): 0x123c034, 0x125703e, 0xe04170, 0x1133958, 0xfaeaf4, 0xfaeaf4, 0xe4502c, 0xfaebbe

## Supported behavioral claims
This body a 116-instruction routine with two callers and a 0x10c-byte frame. It calls 0xe04170, tests eax, calls through esi, compares a local byte to bl and calls 0xe4502c, with 14 call instructions. The scout census records 116 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced scope-framed dispatch/global-flag
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 116)
```asm
00faea88 push ebp
00faea89 mov ebp esp
00faea8b sub esp 0x10c
00faea91 mov eax dword ptr [0x123c034]
00faea96 xor eax ebp
00faea98 mov dword ptr [ebp - 4] eax
00faea9b mov ecx dword ptr [0x129b090]
00faeaa1 push ebx
00faeaa2 push esi
00faeaa3 xor ebx ebx
00faeaa5 mov byte ptr [0x125703e] 1
00faeaac push edi
00faeaad mov byte ptr [ebp - 0x108] bl
00faeab3 call 0xe04170
00faeab8 mov esi dword ptr [0x1133958]
00faeabe mov edi 0x100
00faeac3 test eax eax
00faeac5 je 0xfaeaf4
00faeac7 push -1
00faeac9 push eax
00faeaca lea eax [ebp - 0x108]
00faead0 push edi
00faead1 push eax
00faead2 call esi
00faead4 add esp 0x10
00faead7 cmp byte ptr [ebp - 0x108] bl
00faeadd je 0xfaeaf4
00faeadf lea eax [ebp - 0x108]
00faeae5 push eax
00faeae6 call 0xe4502c
00faeaeb pop ecx
00faeaec test al al
```

## Acceptance
The per-RVA result in [T-242 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t242.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t242.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
