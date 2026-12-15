# FUN_00ebdc5f (0xddc5f)

- Ticket: T-166
- RVA: `0xddc5f` / VA: `0xebdc5f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 512 bytes, decoded 512 bytes, 178 instructions
- Body SHA256: `6dd62bdc3ed6375bba3a3e2f1efbccdae88ad397ea4a6c6e8c9f11df78fd78be`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-166-0xddc5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xddc5f.txt`

<!-- procedure-contracts: 0xddc5f -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:1, jumps_conditional:25, jumps_direct:17, returns:1
- Direct callees observed: 0x0xe0866 (FUN_00ec0866), 0x0xb37d (FUN_00deb37d), 0x0xe0866 (FUN_00ec0866), 0x0xe0866 (FUN_00ec0866), 0x0xe0866 (FUN_00ec0866), 0x0x156c88 (FUN_00f36c88), 0x0xe0866 (FUN_00ec0866), 0x0xe0866 (FUN_00ec0866)
- Direct callers observed (1 total, sample): 0x0xde384 (FUN_00ebe357)
- Mnemonic profile (top): mov:36, push:28, pop:21, jmp:17, je:16, call:15, sub:11, cmp:9, xor:9, jne:5, dec:3, jg:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0xebddef, 0xebdde0, 0xebdd6d, 0xebddc6, 0xebdd2e, 0xebdd12, 0xebdcee, 0xebdcc0

## Supported behavioral claims
This body a 178-instruction argument-indexed state dispatcher. It reserves a frame with `push ebp` / `mov ebp esp`, saves edi=ecx and esi=[edi+0x24], then branches on the arg [ebp+8] with `cmp eax 0x24`, `cmp eax 8`, and a run of `sub eax 1` / `dec eax` comparisons. The small-index cases call 0xec0866 with esi and ids 0xa, 0xb, 0xc, 0xd, 0xe, 0x10, 0x12, 0x13 (xor dl,dl) and write states 1, 2, 3, 4, 6, 7, 8 to [edi+0x20]; case 5 calls 0xf36c88 on [esi+0x920] and 0xdeb37d on the result. The high cases compare 0x25, 0x2e, 0x31, 0x32 and call 0xf36c0e / 0xf9bda4 with [esi+0x468], an indirect `call dword ptr [eax+0x144]` with 0xc9742400 and an `or dword ptr [esi+0x2e8] 0x400`. It converges at 0xf36a15 and returns al=1 or 0.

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

## Disassembly excerpt (first 32 instructions of 178)
```asm
00ebdc5f push ebp
00ebdc60 mov ebp esp
00ebdc62 mov eax dword ptr [ebp + 8]
00ebdc65 push esi
00ebdc66 push edi
00ebdc67 mov edi ecx
00ebdc69 mov esi dword ptr [edi + 0x24]
00ebdc6c cmp eax 0x24
00ebdc6f jg 0xebddef
00ebdc75 je 0xebdde0
00ebdc7b cmp eax 8
00ebdc7e jg 0xebdd6d
00ebdc84 je 0xebddc6
00ebdc8a sub eax 1
00ebdc8d je 0xebdd2e
00ebdc93 sub eax 1
00ebdc96 je 0xebdd12
00ebdc98 sub eax 1
00ebdc9b je 0xebdcee
00ebdc9d dec eax
00ebdc9e sub eax 1
00ebdca1 je 0xebdcc0
00ebdca3 dec eax
00ebdca4 sub eax 1
00ebdca7 jne 0xebdd20
00ebdca9 push ecx
00ebdcaa push 0xa
00ebdcac xor dl dl
00ebdcae mov ecx esi
00ebdcb0 call 0xec0866
00ebdcb5 pop ecx
00ebdcb6 pop ecx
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
