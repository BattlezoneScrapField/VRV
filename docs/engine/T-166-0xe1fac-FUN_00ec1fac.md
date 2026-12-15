# FUN_00ec1fac (0xe1fac)

- Ticket: T-166
- RVA: `0xe1fac` / VA: `0xec1fac` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 25 instructions
- Body SHA256: `3d7549789e966ac4ff60abe574f1b342a78a10c0e94a3d279c4345af285b236c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-166-0xe1fac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe1fac.txt`

<!-- procedure-contracts: 0xe1fac -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0x0xe0866 (FUN_00ec0866), 0x0x156c38 (FUN_00f36c38)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:8, pop:4, push:3, call:3, test:1, je:1, xor:1, cmp:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xec1fe4, 0xec0866, 0xec1fdb, 0xf36c38

## Supported behavioral claims
This body a 25-instruction completion helper with two virtual calls. It saves esi=ecx and calls the virtual `call dword ptr [eax+0x18]` on [esi+0x38]; `test al al` / `je 0xec1fe4` branches. The true path pushes 0x19 and ecx, calls 0xec0866 with dl=0, checks `cmp dword ptr [ecx+0x440] 4` and calls 0xf36c38, then writes [esi+0x24]=3. The false path tail-jumps `jmp dword ptr [eax+0x1c]`. It returns via pop esi/ret.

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

## Disassembly excerpt (first 32 instructions of 25)
```asm
00ec1fac push esi
00ec1fad mov esi ecx
00ec1faf mov ecx dword ptr [esi + 0x38]
00ec1fb2 mov eax dword ptr [ecx]
00ec1fb4 call dword ptr [eax + 0x18]
00ec1fb7 test al al
00ec1fb9 je 0xec1fe4
00ec1fbb push ecx
00ec1fbc mov ecx dword ptr [esi + 0x34]
00ec1fbf xor dl dl
00ec1fc1 push 0x19
00ec1fc3 call 0xec0866
00ec1fc8 pop ecx
00ec1fc9 pop ecx
00ec1fca mov ecx dword ptr [esi + 0x34]
00ec1fcd cmp dword ptr [ecx + 0x440] 4
00ec1fd4 jne 0xec1fdb
00ec1fd6 call 0xf36c38
00ec1fdb mov dword ptr [esi + 0x24] 3
00ec1fe2 pop esi
00ec1fe3 ret
00ec1fe4 mov ecx dword ptr [esi + 0x38]
00ec1fe7 pop esi
00ec1fe8 mov eax dword ptr [ecx]
00ec1fea jmp dword ptr [eax + 0x1c]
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
