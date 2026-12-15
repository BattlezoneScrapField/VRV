# FUN_00dedd4d (0xdd4d)

- Ticket: T-248
- RVA: `0xdd4d` / VA: `0xdedd4d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 23 instructions
- Body SHA256: `cef6439368f2edb24a3cd31f3effb2945a54e8bd8711b4ba68a8e5a487ea2d29`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-248-0xdd4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd4d.txt`

<!-- procedure-contracts: 0xdd4d -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (25 total, sample): 0xdb33 (FUN_00dedb0a), 0xdb49 (FUN_00dedb46), 0x19694 (FUN_00df9661), 0x1d463 (FUN_00dfd412), 0x23ac3 (FUN_00e03a48), 0x364d4 (FUN_00e164b1)
- Mnemonic profile (top): mov:8, push:4, pop:4, cmp:2, and:1, je:1, call:1, jne:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdedd77, 0xdeb26e, 0xdedd64

## Supported behavioral claims
This body a 23-instruction routine with 25 callers. It reads [edi], compares ecx and esi to [edi] and calls 0xb26e, returning after restoring edi. The scout census records 23 decoded instructions and the one call edge.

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

## Disassembly excerpt (first 32 instructions of 23)
```asm
00dedd4d push edi
00dedd4e mov edi ecx
00dedd50 mov eax dword ptr [edi]
00dedd52 mov ecx dword ptr [eax]
00dedd54 mov dword ptr [eax] eax
00dedd56 mov eax dword ptr [edi]
00dedd58 mov dword ptr [eax + 4] eax
00dedd5b and dword ptr [edi + 4] 0
00dedd5f cmp ecx dword ptr [edi]
00dedd61 je 0xdedd77
00dedd63 push esi
00dedd64 mov esi dword ptr [ecx]
00dedd66 push 0x10
00dedd68 push ecx
00dedd69 call 0xdeb26e
00dedd6e pop ecx
00dedd6f pop ecx
00dedd70 mov ecx esi
00dedd72 cmp esi dword ptr [edi]
00dedd74 jne 0xdedd64
00dedd76 pop esi
00dedd77 pop edi
00dedd78 ret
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
