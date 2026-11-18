# FUN_00ed21fb (0xf21fb)

- Ticket: T-158
- RVA: `0xf21fb` / VA: `0xed21fb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 31 instructions
- Body SHA256: `10a88295b3353a6b44349db7cba004851009a26c04648f925405ffd4cfd485ef`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-158-0xf21fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf21fb.txt`

<!-- procedure-contracts: 0xf21fb -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:0, jumps_conditional:6, jumps_direct:1, returns:1
- Direct callees observed: 0x0xf3723 (FUN_00ed3723), 0x0xf307a (FUN_00ed307a)
- Direct callers observed (7 total, sample): 0x0xf2281 (FUN_00ed227e), 0x0x118b60 (FUN_00ef8a0c), 0x0x1199f4 (unnamed), 0x0x119acd (unnamed), 0x0x191dbd (FUN_00f71d81), 0x0x1937cc (FUN_00f72e26)
- Mnemonic profile (top): mov:7, push:3, test:3, pop:3, cmp:2, je:2, jne:2, call:2, sub:1, js:1, dec:1, jg:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xed2239, 0xed2232, 0xed222d, 0xed223d, 0xed223d, 0xed2213, 0xed3723, 0xed307a

## Supported behavioral claims
This body a guarded bulk-clear pass over the entity array: it checks a global guard byte at 0x126ac68 and, when set, walks the array at 0x126ac90 backwards from the count at 0x126ac74; for each entry it either clears all entries (argument bl false) or only those whose +0x80 field equals 9, calling 0xed3723 and 0xed307a on matches, and finally resets the guard byte at 0x635524d to 0.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Every quoted message and compiler file tag was read as a
NUL-terminated string at the raw offset of the referenced absolute VA in this exact capture;
no claim is made about behavior at runtime. The common callee `0xdf20ed`
is a shared report/dispose helper reached by several members; its own semantics are not claimed
here. The `.rdata` build stamps and compiler file tags are observed string bytes, not proof
of a particular source revision.

The family is one of spatial contact / entity-list control: the members share the entity
array rooted at the global count `0x126ac74` and pointer table `0x126ac90`, the guarded
latch `0x126ac68`, and the common teardown leaf `0xed307a`. Several members use SSE scalar
float math (subss/mulss/addss/comiss) over per-entity fields and the global float constants,
and the larger members build or clamp scalar component vectors through shared constructors.
The family-level interpretation rests on these directly observed call edges and operands;
the absolute data references in this family are float/constant data, not diagnostic strings,
so no quoted message is claimed. Nothing here is a claim about runtime game behavior.

## Unknowns
- The internal control-object layout and the exact argument types are not established from
  bytes alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 31)
```asm
00ed21fb push ecx
00ed21fc cmp dword ptr [0x126ac68] 0
00ed2203 push ebx
00ed2204 push esi
00ed2205 mov bl cl
00ed2207 je 0xed2239
00ed2209 mov eax dword ptr [0x126ac74]
00ed220e sub eax 1
00ed2211 js 0xed2232
00ed2213 mov esi dword ptr [eax*4 + 0x126ac90]
00ed221a mov ecx eax
00ed221c test esi esi
00ed221e je 0xed222d
00ed2220 test bl bl
00ed2222 jne 0xed223d
00ed2224 cmp dword ptr [esi + 0x80] 9
00ed222b jne 0xed223d
00ed222d dec eax
00ed222e test ecx ecx
00ed2230 jg 0xed2213
00ed2232 mov byte ptr [0x635524d] 0
00ed2239 pop esi
00ed223a pop ebx
00ed223b pop ecx
00ed223c ret
00ed223d xor dl dl
00ed223f mov ecx esi
00ed2241 call 0xed3723
00ed2246 mov ecx esi
00ed2248 call 0xed307a
00ed224d jmp 0xed2209
```

## Acceptance
The per-RVA result in [T-158 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t158.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t158.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
