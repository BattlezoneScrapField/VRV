# FUN_00deddab (0xddab)

- Ticket: T-220
- RVA: `0xddab` / VA: `0xdeddab` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 37 instructions
- Body SHA256: `5da13a44b257f075a371dffdf1b89825cc35404c8ca7ad136786ebcb1a833850`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xddab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xddab.txt`

<!-- procedure-contracts: 0xddab -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0xe05b (FUN_00dee05b), 0xe038 (FUN_00dee038), 0xde96 (FUN_00dede96)
- Direct callers observed (10 total, sample): 0xb1863 (FUN_00e916c5), 0xb1bf8 (FUN_00e91b60), 0xb1f4d (unnamed), 0xb1fc3 (unnamed), 0xb207c (unnamed), 0xb281d (FUN_00e9267f)
- Mnemonic profile (top): mov:14, push:13, call:3, pop:3, lea:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0xdee05b, 0xdee038, 0xdede96

## Supported behavioral claims
This body a 37-instruction routine with ten callers. It calls 0xe05b, then 0xe038 and 0xde96, and returns ret 0xc. The scout census records 37 decoded instructions and the three call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The nine bodies form one directly evidenced search/dispatch/SSE-helper
family of BZCC 2.0.185. 0xbee3 is a high-fan-in search body with 34 callers;
0xc1fc is a recursive dispatcher reaching 0xc528 and 0xc58e which both use
0xc6f7; 0xdc6d, 0xdd79 and 0xddab share the helper 0xde96/0xe038; and 0xf5c3
is a five-subss float helper. All groupings rest on observed call edges,
operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 37)
```asm
00deddab push ebp
00deddac mov ebp esp
00deddae push ecx
00deddaf push ebx
00deddb0 mov eax ecx
00deddb2 push esi
00deddb3 push edi
00deddb4 push dword ptr [ebp + 0x10]
00deddb7 mov dword ptr [ebp - 4] eax
00deddba mov eax dword ptr [eax + 4]
00deddbd push dword ptr [ebp + 0xc]
00deddc0 mov ebx dword ptr [eax]
00deddc2 mov edi dword ptr [ebx + 4]
00deddc5 push edi
00deddc6 push ebx
00deddc7 call 0xdee05b
00deddcc push ecx
00deddcd mov ecx dword ptr [ebp - 4]
00deddd0 mov esi eax
00deddd2 lea ecx [ecx + 4]
00deddd5 call 0xdee038
00deddda mov ecx dword ptr [ebp - 4]
00dedddd mov dword ptr [ebx + 4] esi
00dedde0 mov dword ptr [edi] esi
00dedde2 mov eax dword ptr [ecx + 4]
00dedde5 mov eax dword ptr [eax]
00dedde7 push eax
00dedde8 add eax 8
00deddeb push eax
00deddec push dword ptr [ebp + 8]
00deddef call 0xdede96
00deddf4 mov eax dword ptr [ebp + 8]
```

## Acceptance
The per-RVA result in [T-220 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t220.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t220.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All nine pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
