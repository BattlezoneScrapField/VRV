# FUN_00deac35 (0xac35)

- Ticket: T-160
- RVA: `0xac35` / VA: `0xdeac35` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 19 instructions
- Body SHA256: `7dd6fc391827e6219823f92252396131c116653c1fe370f5b6522a4edb817952`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-160-0xac35.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac35.txt`

<!-- procedure-contracts: 0xac35 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0xac2f (FUN_00deac2f)
- Direct callers observed (7 total, sample): 0x0xac7a (FUN_00deac68), 0x0x226a2 (FUN_00e02691), 0x0x226bf (FUN_00e026ac), 0x0x5d631 (FUN_00e3d60c), 0x0x9d112 (FUN_00e7d0e6), 0x0x292765 (FUN_0107271a)
- Mnemonic profile (top): push:8, mov:2, call:2, or:2, add:1, test:1, cmovs:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xdeac2f, 0x113386c

## Supported behavioral claims
This body a core dispatch helper with seven callers. It pushes the five stack arguments [ebp+8..0x18] and calls the shared resolver 0xdeac2f. It reads a two-dword result at [eax]/[eax+4], sets bit 0 of the first with `or ecx 1`, pushes both dwords and calls the import pointer at 0x113386c. It then normalises the signed result with `or ecx 0xffffffff` and `cmovs eax ecx` on a negative test, cleans the stack with `add esp 0x1c` and returns.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The family splits into two directly observed subgroups. The core dispatch helpers
(0xac35, 0xb038, 0xc819, 0xda9c) resolve a handle through the shared 0xdeac2f helper and
call an imported function pointer held in a per-body slot (0x113386c, 0x11338a4, 0x11338b8
or 0x11338bc), normalising a negative result with `or ecx 0xffffffff` / `cmovs eax ecx`
and cleaning with `add esp 0x1c` or `0x18`. The thin forwarding wrappers (0xc1e0, 0xd95b,
0xde77, 0xe692, 0x10825, 0x10844, 0x10863, 0x117a5) add a fixed flag constant (0x40, 0x104,
0x100, 0x80, 0x400, 0x108, 0x200) and forward five stack arguments to either 0xdec819 or
0xdeb038, cleaning with `add esp 0x14`. These groupings rest on observed call edges and
operands; the import slots hold runtime-relocated pointers with no static name, so no
callee identity is claimed, and nothing here is a claim about runtime game behavior.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 19)
```asm
00deac35 push ebp
00deac36 mov ebp esp
00deac38 push dword ptr [ebp + 0x18]
00deac3b push dword ptr [ebp + 0x14]
00deac3e push dword ptr [ebp + 0x10]
00deac41 push dword ptr [ebp + 0xc]
00deac44 push dword ptr [ebp + 8]
00deac47 call 0xdeac2f
00deac4c mov ecx dword ptr [eax]
00deac4e push dword ptr [eax + 4]
00deac51 or ecx 1
00deac54 push ecx
00deac55 call dword ptr [0x113386c]
00deac5b or ecx 0xffffffff
00deac5e add esp 0x1c
00deac61 test eax eax
00deac63 cmovs eax ecx
00deac66 pop ebp
00deac67 ret
```

## Acceptance
The per-RVA result in [T-160 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t160.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t160.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
