# FUN_00ec0bf6 (0xe0bf6)

- Ticket: T-166
- RVA: `0xe0bf6` / VA: `0xec0bf6` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 10 instructions
- Body SHA256: `517ec8628bada66b675b577ed48a7d6e3d1a3d4ec99fd4959eda63d022fb77dc`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-166-0xe0bf6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0bf6.txt`

<!-- procedure-contracts: 0xe0bf6 -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0xb37d (FUN_00deb37d), 0x0xac2bf (FUN_00e8c2bf)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:5, call:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdeb37d, 0xe8c2bf

## Supported behavioral claims
This body a 10-instruction cached-derived-value setter. It saves esi=ecx, calls 0xdeb37d with ecx=[esi+0x3c], then 0xe8c2bf with ecx=[esi+0x34] and edx=the first result, storing the second result into [esi+0x38]. It returns via pop esi/ret.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies share a directly observed objective/task state-management spine.
Two large argument-indexed dispatchers (0xddc5f, 0xe17b4) route integer case values to
the shared gate helper 0xec0866 and write state fields at [esi+0x20]/[esi+0x24], with
virtual calls through offsets such as `[eax+0xcc]`, `[eax+0xe4]` and `[eax+0x144]`.
The gate itself (0xe0866) tests globals 0x123d730/0x123d740/0x126d8c8 and performs
comiss comparisons against float constants near 0x11fd1d4. Two completion helpers
(0xdff00, 0xe1fac) call virtual methods at [eax+0x18]/[eax+0x1c] and the gate,
then write [esi+0x24]=3. Cached-value setters (0xe0bf6, 0xe0c10, 0xe059d) call
0xdeb37d and 0xea0f87/0xe8c2bf/0xf14818; the builders and refreshers (0xde080,
0xe00e5, 0xe0984) allocate through 0x110c613/0xe5458d, use ucomiss/comiss/mulss and
dispatch through a 16-entry virtual table at 0xec0abc. No runtime game behavior is
claimed; all groupings rest on observed call edges, operands
and mnemonics, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 10)
```asm
00ec0bf6 push esi
00ec0bf7 mov esi ecx
00ec0bf9 mov ecx dword ptr [esi + 0x3c]
00ec0bfc call 0xdeb37d
00ec0c01 mov ecx dword ptr [esi + 0x34]
00ec0c04 mov edx eax
00ec0c06 call 0xe8c2bf
00ec0c0b mov dword ptr [esi + 0x38] eax
00ec0c0e pop esi
00ec0c0f ret
```

## Acceptance
The per-RVA result in [T-166 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t166.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t166.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
