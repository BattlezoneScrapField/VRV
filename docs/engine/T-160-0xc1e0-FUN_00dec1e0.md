# FUN_00dec1e0 (0xc1e0)

- Ticket: T-160
- RVA: `0xc1e0` / VA: `0xdec1e0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 13 instructions
- Body SHA256: `23c67b34b24064ba94ddede80c5f4785fc0483f0c4b6507886b46e8961533867`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-160-0xc1e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1e0.txt`

<!-- procedure-contracts: 0xc1e0 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0xc819 (FUN_00dec819)
- Direct callers observed (298 total, sample): 0x0x208d2 (FUN_00e00843), 0x0x208e7 (FUN_00e00843), 0x0x39fad (FUN_00e19f7a), 0x0x3a03e (FUN_00e1a004), 0x0x43413 (FUN_00e23278), 0x0x45354 (FUN_00e251f6)
- Mnemonic profile (top): push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdec819

## Supported behavioral claims
This body a thin forwarding wrapper with 298 callers, the most referenced of this family. It takes two stack arguments, passes the first in eax, and forwards five arguments to 0xdec819: (arg1, constant 0x40, arg2, 0, &[ebp+0x10]) via `lea ecx [ebp+0x10]`. It cleans with `add esp 0x14` and returns the call result unchanged.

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

## Disassembly excerpt (first 32 instructions of 13)
```asm
00dec1e0 push ebp
00dec1e1 mov ebp esp
00dec1e3 mov eax dword ptr [ebp + 8]
00dec1e6 lea ecx [ebp + 0x10]
00dec1e9 push ecx
00dec1ea push 0
00dec1ec push dword ptr [ebp + 0xc]
00dec1ef push 0x40
00dec1f1 push eax
00dec1f2 call 0xdec819
00dec1f7 add esp 0x14
00dec1fa pop ebp
00dec1fb ret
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
