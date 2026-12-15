# FUN_00deda9c (0xda9c)

- Ticket: T-160
- RVA: `0xda9c` / VA: `0xdeda9c` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `148c5959de955b4c2d7d391f5fc2e59525e8aa842b685bfb415e9036c06dba74`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-160-0xda9c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda9c.txt`

<!-- procedure-contracts: 0xda9c -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0xac2f (FUN_00deac2f)
- Direct callers observed (200 total, sample): 0x0x21cf3 (FUN_00e01c01), 0x0x21df4 (FUN_00e01c01), 0x0x3a1a8 (FUN_00e1a114), 0x0xaec4e (FUN_00e8ebc2), 0x0xaecbe (FUN_00e8ebc2), 0x0xb004c (FUN_00e8ffce)
- Mnemonic profile (top): push:7, mov:2, call:2, lea:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdeac2f, 0x11338bc

## Supported behavioral claims
This body a thin forwarding wrapper with 200 callers. It loads the first stack dword in eax, takes &[ebp+0x10] with `lea ecx`, and forwards four arguments to 0xdeac2f (arg1, [ebp+0xc], 0, &[ebp+0x10]). It then calls the import pointer at 0x11338bc with the two result dwords, cleans with `add esp 0x18` and returns.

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

## Disassembly excerpt (first 32 instructions of 15)
```asm
00deda9c push ebp
00deda9d mov ebp esp
00deda9f mov eax dword ptr [ebp + 8]
00dedaa2 lea ecx [ebp + 0x10]
00dedaa5 push ecx
00dedaa6 push 0
00dedaa8 push dword ptr [ebp + 0xc]
00dedaab push eax
00dedaac call 0xdeac2f
00dedab1 push dword ptr [eax + 4]
00dedab4 push dword ptr [eax]
00dedab6 call dword ptr [0x11338bc]
00dedabc add esp 0x18
00dedabf pop ebp
00dedac0 ret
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
