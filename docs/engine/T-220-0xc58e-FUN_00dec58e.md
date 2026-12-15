# FUN_00dec58e (0xc58e)

- Ticket: T-220
- RVA: `0xc58e` / VA: `0xdec58e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 118 bytes, decoded 118 bytes, 51 instructions
- Body SHA256: `a30c9d7222c748732698302fb910a64a70a60750e870a3f19564747aa09da4dc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xc58e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc58e.txt`

<!-- procedure-contracts: 0xc58e -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xc6f7 (FUN_00dec6f7), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0xc29e (FUN_00dec1fc)
- Mnemonic profile (top): mov:18, push:7, sub:5, xor:3, sar:3, pop:3, cmp:2, lea:2, call:2, add:2, jl:1, jge:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 6
- Image immediates referenced (sample): 0x123c034, 0xdec5f6, 0xdec6f7, 0xdec5b5, 0xe52e4c

## Supported behavioral claims
This body a 51-instruction routine that compares eax to 2, calls 0xc6f7, repeats the comparison and ends through the stack-check 0xe52e4c. The scout census records 51 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 51)
```asm
00dec58e push ebp
00dec58f mov ebp esp
00dec591 sub esp 0xc
00dec594 mov eax dword ptr [0x123c034]
00dec599 xor eax ebp
00dec59b mov dword ptr [ebp - 4] eax
00dec59e push ebx
00dec59f mov ebx dword ptr [ebp + 8]
00dec5a2 mov eax edx
00dec5a4 push edi
00dec5a5 mov edi ecx
00dec5a7 sub eax edi
00dec5a9 sar eax 3
00dec5ac cmp eax 2
00dec5af jl 0xdec5f6
00dec5b1 push esi
00dec5b2 lea esi [edx - 8]
00dec5b5 mov eax dword ptr [esi]
00dec5b7 xor edx edx
00dec5b9 mov dword ptr [ebp - 0xc] eax
00dec5bc mov ecx edi
00dec5be mov eax dword ptr [esi + 4]
00dec5c1 mov dword ptr [ebp - 8] eax
00dec5c4 mov eax dword ptr [edi]
00dec5c6 mov dword ptr [esi] eax
00dec5c8 mov eax dword ptr [edi + 4]
00dec5cb mov dword ptr [esi + 4] eax
00dec5ce lea eax [ebp - 0xc]
00dec5d1 push ebx
00dec5d2 push eax
00dec5d3 mov eax esi
00dec5d5 sub eax edi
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
