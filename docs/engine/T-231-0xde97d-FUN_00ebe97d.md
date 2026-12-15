# FUN_00ebe97d (0xde97d)

- Ticket: T-231
- RVA: `0xde97d` / VA: `0xebe97d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 377 bytes, decoded 377 bytes, 99 instructions
- Body SHA256: `788975415dcb4389bdf3810712ae6075ad70ae2300702a8f83889531ce1f9bba`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-231-0xde97d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde97d.txt`

<!-- procedure-contracts: 0xde97d -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:0, jumps_conditional:11, jumps_direct:6, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xabb1 (FUN_00deabb1), 0xe8aff (FUN_00ec8aff), 0xdec16 (FUN_00ebec16), 0xe7c2b (FUN_00ec7c2b), 0xdec16 (FUN_00ebec16), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:22, call:9, push:8, jmp:6, movss:6, and:5, pop:5, sub:5, je:5, cmp:4, subss:4, mulss:4
- SSE/FPU mnemonics observed: addss, comiss, movss, mulss, subss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdeb37d, 0xe81bb7, 0xebe9c1, 0xebeaef, 0xebeadc, 0xebea72, 0xebea67, 0xebea34

## Supported behavioral claims
This body a 99-instruction 8-byte-aligned routine. It calls 0xb37d, 0xe81bb7 and the resolver 0xdeabb1, compares [ebx] to zero, loads [eax+0x30]/[eax+0x38] with movss and reaches the in-family 0xe8aff and 0xdec16. The scout census records 99 decoded instructions and the nine call sites.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE resolver/vtable family of
BZCC 2.0.185. Several bodies call the shared resolver 0xdeabb1 and load float
fields from resolved objects; others are vtable dispatchers or float helpers
(0xdeee3 squares a float from [edx]). All groupings rest on observed call
edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 99)
```asm
00ebe97d push ebp
00ebe97e mov ebp esp
00ebe980 and esp 0xfffffff8
00ebe983 push ecx
00ebe984 push ebx
00ebe985 push esi
00ebe986 push edi
00ebe987 mov edi ecx
00ebe989 lea esi [edi + 0x124]
00ebe98f mov ecx dword ptr [esi]
00ebe991 lea ebx [edi + 0xb4]
00ebe997 call 0xdeb37d
00ebe99c mov ecx dword ptr [edi + 0x14]
00ebe99f mov edx ebx
00ebe9a1 push esi
00ebe9a2 mov dword ptr [ebx] eax
00ebe9a4 call 0xe81bb7
00ebe9a9 cmp dword ptr [ebx] 0
00ebe9ac pop ecx
00ebe9ad jne 0xebe9c1
00ebe9af and dword ptr [esi] 0
00ebe9b2 mov dword ptr [edi + 0x12c] 0x13
00ebe9bc jmp 0xebeaef
00ebe9c1 mov eax dword ptr [edi + 0x11c]
00ebe9c7 sub eax 1
00ebe9ca je 0xebeadc
00ebe9d0 sub eax 1
00ebe9d3 je 0xebea72
00ebe9d9 sub eax 4
00ebe9dc je 0xebea67
00ebe9e2 dec eax
00ebe9e3 sub eax 1
```

## Acceptance
The per-RVA result in [T-231 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t231.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t231.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
