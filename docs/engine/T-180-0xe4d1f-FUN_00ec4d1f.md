# FUN_00ec4d1f (0xe4d1f)

- Ticket: T-180
- RVA: `0xe4d1f` / VA: `0xec4d1f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 24 instructions
- Body SHA256: `5cc6d816278178f422077b361da54af9f83fcba7196abc91c9d2c6f258716290`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-180-0xe4d1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe4d1f.txt`

<!-- procedure-contracts: 0xe4d1f -->

## Observed static contract
- Branches: calls_direct:5, calls_indirect:0, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xe2b99 (FUN_00ec2b99), 0x739be (__EH_epilog3)
- Direct callers observed (4 total, sample): 0xdfe22 (unnamed), 0xe2064 (unnamed), 0xe4fc3 (FUN_00ec4f28), 0xe50b4 (FUN_00ec4f28)
- Mnemonic profile (top): mov:8, push:6, call:5, xor:1, test:1, je:1, add:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x111f299, 0xe539f5, 0x110c613, 0xec4d5e, 0xe5458d, 0xec2b99, 0xe539be

## Supported behavioral claims
This body a 24-instruction constructor wrapper parallel to 0xe4c8f. It logs token 0x111f299, allocates 0x158 bytes through 0x110c613 with class pointer 0x14b3ce8, zeroes the object via 0xe5458d and calls 0xec2b99 with the ecx argument. The scout census records 5 direct call sites and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed interface-action object and selection-mask family. Five small wrappers 0xe4c8f, 0xe4cd4, 0xe4d1f, 0xe5918 and 0xe595c allocate 0x158-byte objects through 0x110c613 with distinct class pointers, zero them via 0xe5458d and call their own constructors. Two initializers 0xe6ab8 and 0xe6bc0 share 0xe81910, 0xdf1409 and 0xec3ee5, with 0xe6bc0 adding field copies from [ebx + 0x478]. The dispatcher 0xe4f28 calls the in-set helpers 0xe595c, 0xe4d1f and 0xe5918 and performs virtual dispatch; 0xe50eb applies float bounds with comiss before virtual calls. The selection routines 0xe5d58, 0xe882e and 0xe9679 walk mask arrays at [object + 0xac] bounded by [object + 0xa8], resolving entries with 0xf14818 and 0xf146cb and reporting through virtuals. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 24)
```asm
00ec4d1f push 4
00ec4d21 mov eax 0x111f299
00ec4d26 call 0xe539f5
00ec4d2b mov edi ecx
00ec4d2d mov ebx 0x158
00ec4d32 mov ecx 0x14b3ce8
00ec4d37 push ebx
00ec4d38 call 0x110c613
00ec4d3d mov esi eax
00ec4d3f mov dword ptr [ebp - 0x10] esi
00ec4d42 xor eax eax
00ec4d44 mov dword ptr [ebp - 4] eax
00ec4d47 test esi esi
00ec4d49 je 0xec4d5e
00ec4d4b push ebx
00ec4d4c push eax
00ec4d4d push esi
00ec4d4e call 0xe5458d
00ec4d53 add esp 0xc
00ec4d56 mov ecx esi
00ec4d58 push edi
00ec4d59 call 0xec2b99
00ec4d5e call 0xe539be
00ec4d63 ret
```

## Acceptance
The per-RVA result in [T-180 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t180.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t180.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
