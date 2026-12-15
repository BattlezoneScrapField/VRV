# FUN_00dedb0a (0xdb0a)

- Ticket: T-248
- RVA: `0xdb0a` / VA: `0xdedb0a` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 26 instructions
- Body SHA256: `cd687ca3c8812801023fdbe4ca743d05151a0ba29014ae54b2b42de6243ef205`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xdb0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb0a.txt`

<!-- procedure-contracts: 0xdb0a -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0xb26e (FUN_00deb26e), 0xdd4d (FUN_00dedd4d), 0xb26e (FUN_00deb26e)
- Direct callers observed (15 total, sample): 0x2395f (FUN_00e03911), 0x23d06 (FUN_00e03cd4), 0x3572d (FUN_00e15719), 0x357f1 (FUN_00e157e6), 0x35a15 (FUN_00e15938), 0x35b32 (FUN_00e15b1b)
- Mnemonic profile (top): mov:6, push:5, pop:5, call:3, test:1, je:1, sub:1, and:1, xor:1, lea:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdedb30, 0xdeb26e, 0xdedd4d, 0xdeb26e

## Supported behavioral claims
This body a 26-instruction routine with 15 callers. It reads [esi+0xc], tests ecx, calls 0xb26e, 0xdd4d and 0xb26e again, and returns after restoring esi. The scout census records 26 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced pointer-list lookup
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

## Disassembly excerpt (first 32 instructions of 26)
```asm
00dedb0a push esi
00dedb0b mov esi ecx
00dedb0d mov ecx dword ptr [esi + 0xc]
00dedb10 test ecx ecx
00dedb12 je 0xdedb30
00dedb14 mov eax dword ptr [esi + 0x14]
00dedb17 sub eax ecx
00dedb19 and eax 0xfffffffc
00dedb1c push eax
00dedb1d push ecx
00dedb1e call 0xdeb26e
00dedb23 xor eax eax
00dedb25 mov dword ptr [esi + 0xc] eax
00dedb28 pop ecx
00dedb29 mov dword ptr [esi + 0x10] eax
00dedb2c pop ecx
00dedb2d mov dword ptr [esi + 0x14] eax
00dedb30 lea ecx [esi + 4]
00dedb33 call 0xdedd4d
00dedb38 push 0x10
00dedb3a push dword ptr [esi + 4]
00dedb3d call 0xdeb26e
00dedb42 pop ecx
00dedb43 pop ecx
00dedb44 pop esi
00dedb45 ret
```

## Acceptance
The per-RVA result in [T-248 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t248.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t248.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
