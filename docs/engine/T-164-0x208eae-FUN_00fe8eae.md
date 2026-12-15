# FUN_00fe8eae (0x208eae)

- Ticket: T-164
- RVA: `0x208eae` / VA: `0xfe8eae` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 26 instructions
- Body SHA256: `588b80e94d9c7488fb06cbf27fa58cdfb7ccf2cd789ac7bbf6481695f6cec434`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-164-0x208eae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x208eae.txt`

<!-- procedure-contracts: 0x208eae -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:3, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x0x739f5 (__EH_prolog3), 0x0x739be (__EH_epilog3)
- Direct callers observed (1 total, sample): 0x0x2089ee (FUN_00fe89b6)
- Mnemonic profile (top): mov:14, call:5, push:3, xor:1, test:1, je:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x1126d5e, 0xe539f5, 0x11bbde0, 0x1133078, 0xfe8ee8, 0x11bbdf4, 0xe539be

## Supported behavioral claims
This body a 26-instruction single-slot constructor. It reserves via `push 4` / `mov eax 0x1126d5e` / `call 0xe539f5`, saves esi=ecx, zeroes [esi+4] and [ebp-4] and stamps vtable 0x11bbde0 at [esi]. It registers the object through dword ptr [0x1133078]: calls the slot, then `call dword ptr [edx+0x40]`, and on nonzero result `call dword ptr [edx+4]` with id 7 and esi as the second argument. It restamps [esi] with 0x11bbdf4, clears byte [esi+8] and dword [esi+0xc], then 0xe539be and ret.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies share a directly observed lazy-construction and catalog-building spine.
The guarded factories (0x207695, 0x2089b6, 0x20b477) test globals 0x12a2400, 0x12a2408
and 0x12a2410, probe 0xfe8a1a at byte [eax+4] and allocate either of two sizes through
0xe52e5d and 0xe5458d. The constructors (0x2075f5, 0x208eae) and catalog builders
(0x207f31, 0x208839, 0x208748) stamp vtables into sub-records and register through import
slots dword ptr [0x1133078], [0x1133d50] and [0x1133d5c], with virtual calls through
`call dword ptr [edx+0x40]` and `[edx+4]`; no callee is statically named for these slots.
The remaining members dispatch registration (0x207711), strip quote bytes 0x22/0x93/0x94
(0x209d61), serialize record lists through a 0x18-byte stride (0x209fbd) and index a
0x70-stride table through globals 0x16bb540/0x16bb53c (0x20af12). No float or SSE
instruction appears in this family; all groupings rest on observed call edges, operands
and mnemonics, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 26)
```asm
00fe8eae push 4
00fe8eb0 mov eax 0x1126d5e
00fe8eb5 call 0xe539f5
00fe8eba mov esi ecx
00fe8ebc mov dword ptr [ebp - 0x10] esi
00fe8ebf xor ebx ebx
00fe8ec1 mov dword ptr [ebp - 4] ebx
00fe8ec4 mov dword ptr [esi] 0x11bbde0
00fe8eca mov dword ptr [esi + 4] ebx
00fe8ecd call dword ptr [0x1133078]
00fe8ed3 mov ecx eax
00fe8ed5 mov edx dword ptr [eax]
00fe8ed7 call dword ptr [edx + 0x40]
00fe8eda test eax eax
00fe8edc je 0xfe8ee8
00fe8ede mov edx dword ptr [eax]
00fe8ee0 mov ecx eax
00fe8ee2 push esi
00fe8ee3 push 7
00fe8ee5 call dword ptr [edx + 4]
00fe8ee8 mov dword ptr [esi] 0x11bbdf4
00fe8eee mov eax esi
00fe8ef0 mov dword ptr [esi + 0xc] ebx
00fe8ef3 mov byte ptr [esi + 8] bl
00fe8ef6 call 0xe539be
00fe8efb ret
```

## Acceptance
The per-RVA result in [T-164 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t164.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t164.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
