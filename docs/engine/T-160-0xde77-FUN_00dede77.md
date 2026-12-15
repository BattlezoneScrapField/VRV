# FUN_00dede77 (0xde77)

- Ticket: T-160
- RVA: `0xde77` / VA: `0xdede77` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 13 instructions
- Body SHA256: `b6260ece3c89b50fb7e0db4d6edad3b52a2314829b9a1d00f5fae935c167a539`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-160-0xde77.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde77.txt`

<!-- procedure-contracts: 0xde77 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x0xb038 (FUN_00deb038)
- Direct callers observed (63 total, sample): 0x0xb1dde (FUN_00e91d92), 0x0xb2d97 (FUN_00e92d4b), 0x0xc7066 (FUN_00ea6ffe), 0x0xc8ce8 (FUN_00ea8c97), 0x0xcd234 (FUN_00ead201), 0x0xcd267 (FUN_00ead201)
- Mnemonic profile (top): push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0xdeb038

## Supported behavioral claims
This body a thin forwarding wrapper with 63 callers. It forwards the five-argument shape (arg1, constant 0x100, [ebp+0xc], 0, &[ebp+0x10]) to 0xdeb038; it cleans with `add esp 0x14` and returns the result unchanged.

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
00dede77 push ebp
00dede78 mov ebp esp
00dede7a mov eax dword ptr [ebp + 8]
00dede7d lea ecx [ebp + 0x10]
00dede80 push ecx
00dede81 push 0
00dede83 push dword ptr [ebp + 0xc]
00dede86 push 0x100
00dede8b push eax
00dede8c call 0xdeb038
00dede91 add esp 0x14
00dede94 pop ebp
00dede95 ret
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
